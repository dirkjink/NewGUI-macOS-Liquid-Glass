// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

#include <libmaclook/private/mac_window_decorator.hpp>

#include <libmaclook/private/mac_colors.hpp>

#include <libngui/ControlLook.hpp>
#include <libngui/Palette.hpp>
#include <libngui/TextSystem.hpp>
#include <libngui/Window.hpp>
#include <libngui/gfx/Canvas.hpp>
#include <libngui/gfx/Color.hpp>
#include <libngui/gfx/Point.hpp>
#include <libngui/gfx/RRect.hpp>
#include <libngui/gfx/Rect.hpp>
#include <libngui/gfx/Size.hpp>

#include <algorithm>
#include <array>
#include <string>
#include <vector>

using namespace ngui;

namespace maclook::details {

namespace {

// The title bar (docs/mac-look-measurements.md, section 4, measured on
// mac-reference/window-plain-*.2x.png): 32 pt over the content, its last
// point the separator; the window's background, unified with the content.
constexpr float title_bar_height = 32;
constexpr Shade title_bar{.light = hex(0xFFFFFF), .dark = hex(0x1E1E1E)};
constexpr Shade separator_shade{.light = hex(0xE6E6E6), .dark = hex(0x232323)};
// In dark mode a lighter edge along the top: 0.5 pt each
constexpr gfx::Color dark_top_edge = hex(0x4B4B4B);
constexpr gfx::Color dark_top_edge_inner = hex(0x353535);

// The outline around the window (screenshots/window-*.png): 1 pt, in light
// mode black at 20 %, in dark mode a gray line
constexpr float border = 1;
constexpr Shade outline_shade{.light = hex(0x000000, 0.2F),
                              .dark = hex(0x525554)};

// The corners, top and bottom alike (handmade screenshot, 2x): about 18 pt
// (a circle fits 17 to the continuous curve)
constexpr float corner_radius = 18;

// The shadow (screenshots/window-*.png): black, falling off linearly from
// the frame over 22 pt above it, 31 beside it and 50 below it (macOS throws
// it downwards); at the frame 19 % in light mode, 33 % in dark mode (beside
// it; macOS's is stronger below, weaker above). Drawn as rings of falling
// opacity, since NewGUI has no blur.
constexpr float shadow_top = 22;
constexpr float shadow_side = 31;
constexpr float shadow_bottom = 50;
constexpr float shadow_opacity = 0.19F;
constexpr float dark_shadow_opacity = 0.33F;
constexpr int shadow_rings = 16;

// The buttons: 14 pt across, centered at x = 16, 39 and 62, y = 16 of the
// title bar; a ring of 0.5 pt in a darker shade around the color
constexpr float button_size = 14;
// The title bar keeps room for the three buttons in a window narrower than
// they are: the zoom button's right edge (69) and the margin left of the
// close button (9)
constexpr float min_title_bar_width = 78;
constexpr float button_ring = 0.5F;
constexpr float close_center_x = 16;
constexpr float minimize_center_x = 39;
constexpr float zoom_center_x = 62;
constexpr float button_center_y = 16;
struct ButtonColors {
  Shade fill;
  Shade ring;
};
constexpr ButtonColors close_colors{
    .fill = {.light = hex(0xFF5C5F), .dark = hex(0xFF5C5F)},
    .ring = {.light = hex(0xFF2025), .dark = hex(0xEF1015)}};
constexpr ButtonColors minimize_colors{
    .fill = {.light = hex(0xFAC800), .dark = hex(0xFAC800)},
    .ring = {.light = hex(0xF8B300), .dark = hex(0xE8A400)}};
constexpr ButtonColors zoom_colors{
    .fill = {.light = hex(0x34C759), .dark = hex(0x34C759)},
    .ring = {.light = hex(0x00B21C), .dark = hex(0x00A30C)}};
// An inactive window's buttons, and a button the window does without
constexpr ButtonColors gray_colors{
    .fill = {.light = hex(0xDCDCDC), .dark = hex(0x414141)},
    .ring = {.light = hex(0xCFCFCF), .dark = hex(0x4D4D4D)}};
// The symbols under the mouse (mac-reference/screenshots/desktop-ampel-
// nativ.*.png, desktop-ampel4.*.png, 2x): the button's color darkened by
// half, evenly where the strokes cross (light and dark alike), strokes 2 pt
// wide with round ends; the × 7 pt across, the − 8 pt long. macOS's green
// button shows its full screen symbol; NewGUI's zooms, so the look draws a +,
// as long as the −. A pressed button (desktop-ampel4-gedrueckt.*.png) is
// 17 % darker, its symbol half of that. The measured colors:
// docs/mac-look-measurements.md section 4.
constexpr float symbol_darken = 0.5F;
constexpr float symbol_width = 2;
constexpr float cross_half = 2.5F;
constexpr float bar_half = 3;
constexpr float pressed_darken = 0.17F;
constexpr gfx::Color pressed_shade = hex(0x000000, pressed_darken);

// The title: bold, starting at x = 84.5, its baseline 16 + 0.42 of the font
// size below the title bar's top (21.5 at 13 pt, as measured)
constexpr float title_x = 84.5F;
constexpr float title_right_margin = 8;
constexpr float title_baseline = 0.42F;
constexpr Shade title_shade{.light = hex(0x1F1F1F), .dark = hex(0x9A9A9A)};
constexpr Shade title_inactive{.light = hex(0x858585), .dark = hex(0x5F5F5F)};

// Where the window resizes: its right bottom corner over the whole rounding
// (the corner's radius into the content: one takes the visible curve
// anywhere, as on macOS 26; with 8 pt the curve's inner part did nothing,
// docs/desktop-test-macos.md) and 5 pt out into the shadow, where macOS
// also lets one take a window (not measured)
constexpr float resize_inside = corner_radius;
constexpr float resize_outside = 5;
// The other edges and corners resize too (ResizeAreas()), as macOS's
// windows do: the outline and 4 pt out into the shadow; the left bottom
// corner over its rounding as the right one, the top corners 8 pt along
// the edges, which keeps the close button (from 9 pt) free (not measured)
constexpr float edge_outside = 4;
constexpr float top_corner = 8;

bool is_button(WindowDecorator::Region region) {
  return region == WindowDecorator::Region::CloseButton ||
         region == WindowDecorator::Region::MinimizeButton ||
         region == WindowDecorator::Region::ZoomButton;
}

}  // namespace

MacWindowDecorator::MacWindowDecorator(const TextSystem& text)
    : WindowDecorator(text) {}

gfx::Rect MacWindowDecorator::Bounds() const {
  // the frame and its shadow (NewGUI specification 18.16)
  const gfx::Rect frame = frame_bounds();
  if (!has_border()) {
    return frame;
  }
  return {.x0 = frame.x0 - shadow_side,
          .y0 = frame.y0 - shadow_top,
          .x1 = frame.x1 + shadow_side,
          .y1 = frame.y1 + shadow_bottom};
}

gfx::Rect MacWindowDecorator::frame_bounds() const {
  const gfx::Size size = ContentSize();
  if (!has_border()) {
    return {.x0 = 0, .y0 = 0, .x1 = size.w, .y1 = size.h};
  }
  if (!has_title_bar()) {
    return {.x0 = -border,
            .y0 = -border,
            .x1 = size.w + border,
            .y1 = size.h + border};
  }
  return {.x0 = -border,
          .y0 = -title_bar_height - border,
          .x1 = bar_width() + border,
          .y1 = size.h + border};
}

gfx::Rect MacWindowDecorator::body_frame() const {
  // the frame, but on the right no wider than the content and its outline
  const gfx::Rect frame = frame_bounds();
  return {.x0 = frame.x0,
          .y0 = frame.y0,
          .x1 = std::min(frame.x1, ContentSize().w + border),
          .y1 = frame.y1};
}

std::vector<WindowDecorator::ResizeArea> MacWindowDecorator::ResizeAreas()
    const {
  if (!has_border() || !IsResizable()) {
    return {};
  }
  // strips along the outline, out into the shadow, and squares at the
  // corners, at the bottom over the rounding, at the top smaller; the
  // right bottom one is ResizeRect(); a small window keeps its middle
  const gfx::Rect frame = frame_bounds();
  // below the title bar the frame is as wide as the content, also where
  // the title bar reaches beyond it (a window narrower than its buttons)
  const gfx::Rect body = body_frame();
  const float out = edge_outside;
  const float top =
      std::min(top_corner, std::min(frame.Width(), frame.Height()) / 3);
  const float bottom =
      std::min(corner_radius, std::min(body.Width(), body.Height()) / 3);
  const float right_top = body.x1 < frame.x1 ? 0 : frame.y0 + top;
  return {{.rect = {.x0 = frame.x0 - out,
                    .y0 = frame.y0 + top,
                    .x1 = frame.x0 + border,
                    .y1 = frame.y1 - bottom},
           .region = Region::LeftBorder},
          {.rect = {.x0 = body.x1 - border,
                    .y0 = right_top,
                    .x1 = body.x1 + out,
                    .y1 = body.y1 - bottom},
           .region = Region::RightBorder},
          {.rect = {.x0 = frame.x0 + top,
                    .y0 = frame.y0 - out,
                    .x1 = frame.x1 - top,
                    .y1 = frame.y0 + border},
           .region = Region::TopBorder},
          {.rect = {.x0 = body.x0 + bottom,
                    .y0 = body.y1 - border,
                    .x1 = body.x1 - bottom,
                    .y1 = body.y1 + out},
           .region = Region::BottomBorder},
          {.rect = {.x0 = frame.x0 - out,
                    .y0 = frame.y0 - out,
                    .x1 = frame.x0 + top,
                    .y1 = frame.y0 + top},
           .region = Region::LeftTopCorner},
          {.rect = {.x0 = frame.x1 - top,
                    .y0 = frame.y0 - out,
                    .x1 = frame.x1 + out,
                    .y1 = frame.y0 + top},
           .region = Region::RightTopCorner},
          {.rect = {.x0 = frame.x0 - out,
                    .y0 = frame.y1 - bottom,
                    .x1 = frame.x0 + bottom,
                    .y1 = frame.y1 + out},
           .region = Region::LeftBottomCorner}};
}

gfx::RRect MacWindowDecorator::ContentShape() const {
  if (!has_border()) {
    return {.rect = {.x0 = 0, .y0 = 0, .x1 = 0, .y1 = 0},
            .radii = gfx::Radii::Uniform(0)};
  }
  const gfx::Size size = ContentSize();
  const float inner = corner_radius - border;
  const float top = has_title_bar() ? 0 : inner;
  return {.rect = {.x0 = 0, .y0 = 0, .x1 = size.w, .y1 = size.h},
          .radii = {.tl = top, .tr = top, .br = inner, .bl = inner}};
}

std::vector<gfx::Rect> MacWindowDecorator::Footprint() const {
  if (!has_border()) {
    return {};
  }
  const gfx::Rect bounds = frame_bounds();
  const gfx::Size size = ContentSize();
  std::vector<gfx::Rect> footprint;
  if (has_title_bar()) {
    footprint.push_back(TitleBarRect());
  } else {
    footprint.push_back({-border, -border, size.w + border, 0});
  }
  footprint.push_back({-border, 0, 0, size.h});
  footprint.push_back({size.w, 0, size.w + border, size.h});
  footprint.push_back({-border, size.h, size.w + border, bounds.y1});
  // the corner that resizes reaches into the shadow, the other edges and
  // corners too: the window takes the mouse there
  if (const gfx::Rect corner = ResizeRect(); corner.x1 > corner.x0) {
    footprint.push_back(corner);
  }
  for (const ResizeArea& area : ResizeAreas()) {
    footprint.push_back(area.rect);
  }
  return footprint;
}

WindowDecorator::Region MacWindowDecorator::RegionAt(gfx::Point where) const {
  if (!has_border()) {
    return Region::None;
  }
  for (const Region button :
       {Region::CloseButton, Region::MinimizeButton, Region::ZoomButton}) {
    if (ButtonRect(button).Contains(where)) {
      return button;
    }
  }
  if (const gfx::Rect corner = ResizeRect(); corner.Contains(where)) {
    return Region::RightBottomCorner;
  }
  if (TitleBarRect().Contains(where)) {
    return Region::TitleBar;
  }

  const gfx::Rect bounds = frame_bounds();
  const gfx::Size size = ContentSize();
  if (!gfx::Rect{.x0 = bounds.x0,
                 .y0 = bounds.y0,
                 .x1 = size.w + border,
                 .y1 = bounds.y1}
           .Contains(where)) {
    return Region::None;
  }
  const bool left = where.x < 0;
  const bool right = where.x >= size.w;
  const bool top = where.y < 0;
  const bool bottom = where.y >= size.h;
  if (bottom && left) {
    return Region::LeftBottomCorner;
  }
  if (bottom && right) {
    return Region::RightBottomCorner;
  }
  if (top && left) {
    return Region::LeftTopCorner;
  }
  if (top && right) {
    return Region::RightTopCorner;
  }
  if (left) {
    return Region::LeftBorder;
  }
  if (right) {
    return Region::RightBorder;
  }
  if (top) {
    return Region::TopBorder;
  }
  if (bottom) {
    return Region::BottomBorder;
  }
  return Region::None;
}

gfx::Rect MacWindowDecorator::ButtonRect(Region button) const {
  if (!is_enabled(button)) {
    return {.x0 = 0, .y0 = 0, .x1 = 0, .y1 = 0};
  }
  return button_circle(button);
}

gfx::Rect MacWindowDecorator::TitleBarRect() const {
  if (!has_title_bar()) {
    return {.x0 = 0, .y0 = 0, .x1 = 0, .y1 = 0};
  }
  return {.x0 = -border,
          .y0 = -title_bar_height - border,
          .x1 = bar_width() + border,
          .y1 = 0};
}

gfx::Rect MacWindowDecorator::ResizeRect() const {
  if (!has_border() || !IsResizable()) {
    return {.x0 = 0, .y0 = 0, .x1 = 0, .y1 = 0};
  }
  const gfx::Size size = ContentSize();
  // at most a third of a small content, which keeps its middle
  const float inside_x = std::min(resize_inside, size.w / 3);
  const float inside_y = std::min(resize_inside, size.h / 3);
  return {.x0 = size.w - inside_x,
          .y0 = size.h - inside_y,
          .x1 = size.w + border + resize_outside,
          .y1 = size.h + border + resize_outside};
}

void MacWindowDecorator::Draw(DrawContext& context) {
  if (!has_border()) {
    return;
  }
  const Palette& palette = context.palette;
  gfx::Canvas& canvas = context.canvas;
  const gfx::Rect bounds = frame_bounds();
  const float radius = corner_radius;

  draw_shadow(context);

  // the outline around the whole window, a ring rounded at every corner;
  // the content lies inside, cut to its rounded bottom corners
  // (ContentShape())
  const gfx::Paint outline{.color = outline_shade.for_palette(palette)};
  const gfx::Rect body = body_frame();
  if (body.x1 >= bounds.x1) {
    canvas.FillRing({.rect = bounds, .radii = gfx::Radii::Uniform(radius)},
                    {.rect = bounds.InsetByCopy(border, border),
                     .radii = gfx::Radii::Uniform(radius - border)},
                    outline);
  } else {
    // A window narrower than its buttons: the title bar reaches beyond
    // the content, the outline goes around both. The title bar's, its
    // bottom only beyond the content; the content's below it, from 1 pt
    // down, so that no point of the translucent line is drawn twice.
    const float inner = radius - border;
    canvas.FillRing({.rect = {.x0 = bounds.x0,
                              .y0 = bounds.y0,
                              .x1 = bounds.x1,
                              .y1 = border},
                     .radii = {.tl = radius, .tr = radius, .br = 0, .bl = 0}},
                    {.rect = {.x0 = bounds.x0 + border,
                              .y0 = bounds.y0 + border,
                              .x1 = bounds.x1 - border,
                              .y1 = border},
                     .radii = {.tl = inner, .tr = inner, .br = 0, .bl = 0}},
                    outline);
    canvas.FillRect({.x0 = body.x1 - border,
                     .y0 = 0,
                     .x1 = bounds.x1 - border,
                     .y1 = border},
                    outline);
    const gfx::Rect inside{.x0 = body.x0 + border,
                           .y0 = border,
                           .x1 = body.x1 - border,
                           .y1 = body.y1 - border};
    const gfx::RRect outer{
        .rect = {.x0 = body.x0, .y0 = border, .x1 = body.x1, .y1 = body.y1},
        .radii = {.tl = 0, .tr = 0, .br = radius, .bl = radius}};
    if (!inside.IsEmpty()) {
      canvas.FillRing(outer,
                      {.rect = inside,
                       .radii = {.tl = 0, .tr = 0, .br = inner, .bl = inner}},
                      outline);
    } else if (border < body.y1) {
      canvas.FillRRect(outer, outline);
    }
  }
  if (!has_title_bar()) {
    return;
  }

  // the title bar inside the outline, the separator its last point
  const gfx::Rect bar{
      .x0 = 0, .y0 = bounds.y0 + border, .x1 = bar_width(), .y1 = 0};
  const float inner = std::max(0.0F, radius - border);
  if (palette.IsDark()) {
    canvas.FillRRect(
        {.rect = bar, .radii = {.tl = inner, .tr = inner, .br = 0, .bl = 0}},
        {.color = dark_top_edge});
    canvas.FillRRect({.rect = {.x0 = bar.x0,
                               .y0 = bar.y0 + 0.5F,
                               .x1 = bar.x1,
                               .y1 = bar.y1},
                      .radii = {.tl = inner, .tr = inner, .br = 0, .bl = 0}},
                     {.color = dark_top_edge_inner});
    canvas.FillRRect(
        {.rect = {.x0 = bar.x0, .y0 = bar.y0 + 1, .x1 = bar.x1, .y1 = bar.y1},
         .radii = {.tl = inner, .tr = inner, .br = 0, .bl = 0}},
        {.color = title_bar.for_palette(palette)});
  } else {
    canvas.FillRRect(
        {.rect = bar, .radii = {.tl = inner, .tr = inner, .br = 0, .bl = 0}},
        {.color = title_bar.for_palette(palette)});
  }
  canvas.FillRect({.x0 = 0, .y0 = -1, .x1 = bar_width(), .y1 = 0},
                  {.color = separator_shade.for_palette(palette)});

  for (const Region button :
       {Region::CloseButton, Region::MinimizeButton, Region::ZoomButton}) {
    draw_button(context, button);
  }
  draw_title(context);
}

// The shadow around the frame: rings from the frame outwards, each wider by
// a sixteenth of the shadow's reach on every side and a little less opaque.
void MacWindowDecorator::draw_shadow(DrawContext& context) const {
  // around the content's frame; a title bar reaching beyond it lies on
  // the shadow, not over a strip of it
  const gfx::Rect frame = body_frame();
  const float opacity =
      context.palette.IsDark() ? dark_shadow_opacity : shadow_opacity;
  const auto level = [&frame](float u) {
    return gfx::RRect{
        .rect = {.x0 = frame.x0 - (shadow_side * u),
                 .y0 = frame.y0 - (shadow_top * u),
                 .x1 = frame.x1 + (shadow_side * u),
                 .y1 = frame.y1 + (shadow_bottom * u)},
        .radii = gfx::Radii::Uniform(corner_radius + (shadow_side * u))};
  };
  for (int ring = 0; ring < shadow_rings; ring++) {
    const float inner = static_cast<float>(ring) / shadow_rings;
    const float outer = static_cast<float>(ring + 1) / shadow_rings;
    const float alpha = opacity * (1 - (inner + outer) / 2);
    context.canvas.FillRing(level(outer), level(inner),
                            {.color = {.r = 0, .g = 0, .b = 0, .a = alpha}});
  }
}

void MacWindowDecorator::StateChanged(Change /*change*/) {
  // The geometry follows from the state as it is asked for; nothing is
  // kept.
}

bool MacWindowDecorator::has_title_bar() const {
  const BWindowLook look = WindowLook();
  return look == BWindowLook::Titled || look == BWindowLook::Document ||
         look == BWindowLook::Floating;
}

float MacWindowDecorator::bar_width() const {
  return std::max(ContentSize().w, min_title_bar_width);
}

bool MacWindowDecorator::has_border() const {
  return WindowLook() != BWindowLook::NoBorder;
}

bool MacWindowDecorator::is_enabled(Region button) const {
  if (!has_title_bar()) {
    return false;
  }
  switch (button) {
    case Region::CloseButton:
      return IsClosable();
    case Region::MinimizeButton:
      return IsMinimizable();
    case Region::ZoomButton:
      return IsZoomable();
    default:
      return false;
  }
}

gfx::Rect MacWindowDecorator::button_circle(Region button) {
  float center_x = 0;
  switch (button) {
    case Region::CloseButton:
      center_x = close_center_x;
      break;
    case Region::MinimizeButton:
      center_x = minimize_center_x;
      break;
    case Region::ZoomButton:
      center_x = zoom_center_x;
      break;
    default:
      return {.x0 = 0, .y0 = 0, .x1 = 0, .y1 = 0};
  }
  const float center_y = -title_bar_height + button_center_y;
  const float half = button_size / 2;
  return {.x0 = center_x - half,
          .y0 = center_y - half,
          .x1 = center_x + half,
          .y1 = center_y + half};
}

void MacWindowDecorator::draw_button(DrawContext& context,
                                     Region button) const {
  const gfx::Rect circle = button_circle(button);
  if (circle.IsEmpty()) {
    return;
  }
  // colored in the active window, or in any while the mouse is over the
  // buttons; gray otherwise, and where the window does without the button
  const bool hover = is_button(Hover());
  const bool enabled = is_enabled(button);
  ButtonColors colors = gray_colors;
  if (enabled && (IsFocus() || hover)) {
    if (button == Region::CloseButton) {
      colors = close_colors;
    } else if (button == Region::MinimizeButton) {
      colors = minimize_colors;
    } else {
      colors = zoom_colors;
    }
  }
  const Palette& palette = context.palette;
  gfx::Canvas& canvas = context.canvas;
  const float half = button_size / 2;
  const gfx::Rect fill = circle.InsetByCopy(button_ring, button_ring);
  canvas.FillRing(
      {.rect = circle, .radii = gfx::Radii::Uniform(half)},
      {.rect = fill, .radii = gfx::Radii::Uniform(half - button_ring)},
      {.color = colors.ring.for_palette(palette)});
  canvas.FillEllipse(fill, {.color = colors.fill.for_palette(palette)});
  if (IsPressed(button)) {
    canvas.FillEllipse(circle, {.color = pressed_shade});
  }

  if (!enabled || !hover) {
    return;
  }
  const float x = (circle.x0 + circle.x1) / 2;
  const float y = (circle.y0 + circle.y1) / 2;
  // opaque, so that the crossing strokes are no darker than the rest
  const gfx::Color color = colors.fill.for_palette(palette);
  const float keep =
      (1 - symbol_darken) * (IsPressed(button) ? 1 - pressed_darken : 1);
  const gfx::Paint symbol{.color = {.r = color.r * keep,
                                    .g = color.g * keep,
                                    .b = color.b * keep,
                                    .a = color.a},
                          .strokeWidth = symbol_width,
                          .cap = gfx::Paint::Cap::Round};
  const float bar = bar_half;
  const float diagonal = cross_half;
  switch (button) {
    case Region::CloseButton: {
      const auto first =
          std::to_array<gfx::Point>({{.x = x - diagonal, .y = y - diagonal},
                                     {.x = x + diagonal, .y = y + diagonal}});
      const auto second =
          std::to_array<gfx::Point>({{.x = x - diagonal, .y = y + diagonal},
                                     {.x = x + diagonal, .y = y - diagonal}});
      canvas.StrokePolyline(first, false, symbol);
      canvas.StrokePolyline(second, false, symbol);
      break;
    }
    case Region::MinimizeButton: {
      const auto line = std::to_array<gfx::Point>(
          {{.x = x - bar, .y = y}, {.x = x + bar, .y = y}});
      canvas.StrokePolyline(line, false, symbol);
      break;
    }
    default: {
      const auto across = std::to_array<gfx::Point>(
          {{.x = x - bar, .y = y}, {.x = x + bar, .y = y}});
      const auto down = std::to_array<gfx::Point>(
          {{.x = x, .y = y - bar}, {.x = x, .y = y + bar}});
      canvas.StrokePolyline(across, false, symbol);
      canvas.StrokePolyline(down, false, symbol);
      break;
    }
  }
}

void MacWindowDecorator::draw_title(DrawContext& context) const {
  if (Title().empty()) {
    return;
  }
  const TextSystem& text = context.text;
  const float width = bar_width() + border - title_right_margin - title_x;
  if (width <= 0) {
    return;
  }
  const std::string title =
      text.StringWidth(Title(), FontRole::Bold) <= width
          ? Title()
          : text.Truncate(Title(), width, TruncationMode::End, FontRole::Bold);
  const float baseline = -title_bar_height + button_center_y +
                         (title_baseline * text.FontSize(FontRole::Bold));
  const Shade& color = IsFocus() ? title_shade : title_inactive;
  text.Shape(title, FontRole::Bold)
      .Draw(context.canvas, {.x = title_x, .y = baseline},
            {.color = color.for_palette(context.palette)});
}

}  // namespace maclook::details
