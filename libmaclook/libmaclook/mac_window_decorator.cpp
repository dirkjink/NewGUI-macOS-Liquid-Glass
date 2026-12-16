// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

#include <libmaclook/private/mac_window_decorator.hpp>

#include <libmaclook/private/mac_colors.hpp>

#include <libngui/gfx/canvas.hpp>
#include <libngui/gfx/color.hpp>
#include <libngui/gfx/point.hpp>
#include <libngui/gfx/rect.hpp>
#include <libngui/gfx/rrect.hpp>
#include <libngui/gfx/size.hpp>
#include <libngui/look/control_look.hpp>
#include <libngui/look/palette.hpp>
#include <libngui/text/text_system.hpp>
#include <libngui/window.hpp>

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
// The other edges and corners resize too (resize_areas()), as macOS's
// windows do: the outline and 4 pt out into the shadow; the left bottom
// corner over its rounding as the right one, the top corners 8 pt along
// the edges, which keeps the close button (from 9 pt) free (not measured)
constexpr float edge_outside = 4;
constexpr float top_corner = 8;

bool is_button(look::WindowDecorator::Region region) {
  return region == look::WindowDecorator::Region::close_button ||
         region == look::WindowDecorator::Region::minimize_button ||
         region == look::WindowDecorator::Region::zoom_button;
}

}  // namespace

MacWindowDecorator::MacWindowDecorator(const text::TextSystem& text)
    : look::WindowDecorator(text) {}

gfx::Rect MacWindowDecorator::bounds() const {
  // the frame and its shadow (NewGUI specification 18.16)
  const gfx::Rect frame = frame_bounds();
  if (!has_border()) {
    return frame;
  }
  return {frame.x0 - shadow_side, frame.y0 - shadow_top, frame.x1 + shadow_side,
          frame.y1 + shadow_bottom};
}

gfx::Rect MacWindowDecorator::frame_bounds() const {
  const gfx::Size size = content_size();
  if (!has_border()) {
    return {0, 0, size.w, size.h};
  }
  if (!has_title_bar()) {
    return {-border, -border, size.w + border, size.h + border};
  }
  return {-border, -title_bar_height - border, bar_width() + border,
          size.h + border};
}

gfx::Rect MacWindowDecorator::body_frame() const {
  // the frame, but on the right no wider than the content and its outline
  const gfx::Rect frame = frame_bounds();
  return {frame.x0, frame.y0, std::min(frame.x1, content_size().w + border),
          frame.y1};
}

std::vector<look::WindowDecorator::ResizeArea>
MacWindowDecorator::resize_areas() const {
  if (!has_border() || !is_resizable()) {
    return {};
  }
  // strips along the outline, out into the shadow, and squares at the
  // corners, at the bottom over the rounding, at the top smaller; the
  // right bottom one is resize_rect(); a small window keeps its middle
  const gfx::Rect frame = frame_bounds();
  // below the title bar the frame is as wide as the content, also where
  // the title bar reaches beyond it (a window narrower than its buttons)
  const gfx::Rect body = body_frame();
  const float out = edge_outside;
  const float top =
      std::min(top_corner, std::min(frame.width(), frame.height()) / 3);
  const float bottom =
      std::min(corner_radius, std::min(body.width(), body.height()) / 3);
  const float right_top = body.x1 < frame.x1 ? 0 : frame.y0 + top;
  return {
      {.rect = {frame.x0 - out, frame.y0 + top, frame.x0 + border,
                frame.y1 - bottom},
       .region = Region::left_border},
      {.rect = {body.x1 - border, right_top, body.x1 + out, body.y1 - bottom},
       .region = Region::right_border},
      {.rect = {frame.x0 + top, frame.y0 - out, frame.x1 - top,
                frame.y0 + border},
       .region = Region::top_border},
      {.rect = {body.x0 + bottom, body.y1 - border, body.x1 - bottom,
                body.y1 + out},
       .region = Region::bottom_border},
      {.rect = {frame.x0 - out, frame.y0 - out, frame.x0 + top, frame.y0 + top},
       .region = Region::left_top_corner},
      {.rect = {frame.x1 - top, frame.y0 - out, frame.x1 + out, frame.y0 + top},
       .region = Region::right_top_corner},
      {.rect = {frame.x0 - out, frame.y1 - bottom, frame.x0 + bottom,
                frame.y1 + out},
       .region = Region::left_bottom_corner}};
}

gfx::RRect MacWindowDecorator::content_shape() const {
  if (!has_border()) {
    return {.rect = {0, 0, 0, 0}, .radii = gfx::Radii::uniform(0)};
  }
  const gfx::Size size = content_size();
  const float inner = corner_radius - border;
  const float top = has_title_bar() ? 0 : inner;
  return {.rect = {0, 0, size.w, size.h},
          .radii = {.tl = top, .tr = top, .br = inner, .bl = inner}};
}

std::vector<gfx::Rect> MacWindowDecorator::footprint() const {
  if (!has_border()) {
    return {};
  }
  const gfx::Rect bounds = frame_bounds();
  const gfx::Size size = content_size();
  std::vector<gfx::Rect> footprint;
  if (has_title_bar()) {
    footprint.push_back(title_bar_rect());
  } else {
    footprint.emplace_back(-border, -border, size.w + border, 0.0F);
  }
  footprint.emplace_back(-border, 0.0F, 0.0F, size.h);
  footprint.emplace_back(size.w, 0.0F, size.w + border, size.h);
  footprint.emplace_back(-border, size.h, size.w + border, bounds.y1);
  // the corner that resizes reaches into the shadow, the other edges and
  // corners too: the window takes the mouse there
  if (const gfx::Rect corner = resize_rect(); corner.x1 > corner.x0) {
    footprint.push_back(corner);
  }
  for (const ResizeArea& area : resize_areas()) {
    footprint.push_back(area.rect);
  }
  return footprint;
}

look::WindowDecorator::Region MacWindowDecorator::region_at(
    gfx::Point where) const {
  if (!has_border()) {
    return Region::none;
  }
  for (const Region button :
       {Region::close_button, Region::minimize_button, Region::zoom_button}) {
    if (button_rect(button).contains(where)) {
      return button;
    }
  }
  if (const gfx::Rect corner = resize_rect(); corner.contains(where)) {
    return Region::right_bottom_corner;
  }
  if (title_bar_rect().contains(where)) {
    return Region::title_bar;
  }

  const gfx::Rect bounds = frame_bounds();
  const gfx::Size size = content_size();
  if (!gfx::Rect{bounds.x0, bounds.y0, size.w + border, bounds.y1}.contains(
          where)) {
    return Region::none;
  }
  const bool left = where.x < 0;
  const bool right = where.x >= size.w;
  const bool top = where.y < 0;
  const bool bottom = where.y >= size.h;
  if (bottom && left) {
    return Region::left_bottom_corner;
  }
  if (bottom && right) {
    return Region::right_bottom_corner;
  }
  if (top && left) {
    return Region::left_top_corner;
  }
  if (top && right) {
    return Region::right_top_corner;
  }
  if (left) {
    return Region::left_border;
  }
  if (right) {
    return Region::right_border;
  }
  if (top) {
    return Region::top_border;
  }
  if (bottom) {
    return Region::bottom_border;
  }
  return Region::none;
}

gfx::Rect MacWindowDecorator::button_rect(Region button) const {
  if (!is_enabled(button)) {
    return {0, 0, 0, 0};
  }
  return button_circle(button);
}

gfx::Rect MacWindowDecorator::title_bar_rect() const {
  if (!has_title_bar()) {
    return {0, 0, 0, 0};
  }
  return {-border, -title_bar_height - border, bar_width() + border, 0};
}

gfx::Rect MacWindowDecorator::resize_rect() const {
  if (!has_border() || !is_resizable()) {
    return {0, 0, 0, 0};
  }
  const gfx::Size size = content_size();
  // at most a third of a small content, which keeps its middle
  const float inside_x = std::min(resize_inside, size.w / 3);
  const float inside_y = std::min(resize_inside, size.h / 3);
  return {size.w - inside_x, size.h - inside_y,
          size.w + border + resize_outside, size.h + border + resize_outside};
}

void MacWindowDecorator::draw(look::DrawContext& context) {
  if (!has_border()) {
    return;
  }
  const look::Palette& palette = context.palette;
  gfx::Canvas& canvas = context.canvas;
  const gfx::Rect bounds = frame_bounds();
  const float radius = corner_radius;

  draw_shadow(context);

  // the outline around the whole window, a ring rounded at every corner;
  // the content lies inside, cut to its rounded bottom corners
  // (content_shape())
  const gfx::Paint outline{.color = outline_shade.for_palette(palette)};
  const gfx::Rect body = body_frame();
  if (body.x1 >= bounds.x1) {
    canvas.fill_ring({.rect = bounds, .radii = gfx::Radii::uniform(radius)},
                     {.rect = bounds.inset_by_copy(border, border),
                      .radii = gfx::Radii::uniform(radius - border)},
                     outline);
  } else {
    // A window narrower than its buttons: the title bar reaches beyond
    // the content, the outline goes around both. The title bar's, its
    // bottom only beyond the content; the content's below it, from 1 pt
    // down, so that no point of the translucent line is drawn twice.
    const float inner = radius - border;
    canvas.fill_ring({.rect = {bounds.x0, bounds.y0, bounds.x1, border},
                      .radii = {.tl = radius, .tr = radius, .br = 0, .bl = 0}},
                     {.rect = {bounds.x0 + border, bounds.y0 + border,
                               bounds.x1 - border, border},
                      .radii = {.tl = inner, .tr = inner, .br = 0, .bl = 0}},
                     outline);
    canvas.fill_rect({body.x1 - border, 0, bounds.x1 - border, border},
                     outline);
    const gfx::Rect inside{body.x0 + border, border, body.x1 - border,
                           body.y1 - border};
    const gfx::RRect outer{
        .rect = {body.x0, border, body.x1, body.y1},
        .radii = {.tl = 0, .tr = 0, .br = radius, .bl = radius}};
    if (!inside.is_empty()) {
      canvas.fill_ring(outer,
                       {.rect = inside,
                        .radii = {.tl = 0, .tr = 0, .br = inner, .bl = inner}},
                       outline);
    } else if (border < body.y1) {
      canvas.fill_rrect(outer, outline);
    }
  }
  if (!has_title_bar()) {
    return;
  }

  // the title bar inside the outline, the separator its last point
  const gfx::Rect bar{0, bounds.y0 + border, bar_width(), 0};
  const float inner = std::max(0.0F, radius - border);
  if (palette.is_dark()) {
    canvas.fill_rrect(
        {.rect = bar, .radii = {.tl = inner, .tr = inner, .br = 0, .bl = 0}},
        {.color = dark_top_edge});
    canvas.fill_rrect({.rect = {bar.x0, bar.y0 + 0.5F, bar.x1, bar.y1},
                       .radii = {.tl = inner, .tr = inner, .br = 0, .bl = 0}},
                      {.color = dark_top_edge_inner});
    canvas.fill_rrect({.rect = {bar.x0, bar.y0 + 1, bar.x1, bar.y1},
                       .radii = {.tl = inner, .tr = inner, .br = 0, .bl = 0}},
                      {.color = title_bar.for_palette(palette)});
  } else {
    canvas.fill_rrect(
        {.rect = bar, .radii = {.tl = inner, .tr = inner, .br = 0, .bl = 0}},
        {.color = title_bar.for_palette(palette)});
  }
  canvas.fill_rect({0, -1, bar_width(), 0},
                   {.color = separator_shade.for_palette(palette)});

  for (const Region button :
       {Region::close_button, Region::minimize_button, Region::zoom_button}) {
    draw_button(context, button);
  }
  draw_title(context);
}

// The shadow around the frame: rings from the frame outwards, each wider by
// a sixteenth of the shadow's reach on every side and a little less opaque.
void MacWindowDecorator::draw_shadow(look::DrawContext& context) const {
  // around the content's frame; a title bar reaching beyond it lies on
  // the shadow, not over a strip of it
  const gfx::Rect frame = body_frame();
  const float opacity =
      context.palette.is_dark() ? dark_shadow_opacity : shadow_opacity;
  const auto level = [&frame](float u) {
    return gfx::RRect{
        .rect = {frame.x0 - (shadow_side * u), frame.y0 - (shadow_top * u),
                 frame.x1 + (shadow_side * u), frame.y1 + (shadow_bottom * u)},
        .radii = gfx::Radii::uniform(corner_radius + (shadow_side * u))};
  };
  for (int ring = 0; ring < shadow_rings; ring++) {
    const float inner = static_cast<float>(ring) / shadow_rings;
    const float outer = static_cast<float>(ring + 1) / shadow_rings;
    const float alpha = opacity * (1 - (inner + outer) / 2);
    context.canvas.fill_ring(level(outer), level(inner),
                             {.color = {0, 0, 0, alpha}});
  }
}

void MacWindowDecorator::state_changed(Change /*change*/) {
  // The geometry follows from the state as it is asked for; nothing is
  // kept.
}

bool MacWindowDecorator::has_title_bar() const {
  const WindowLook look = window_look();
  return look == WindowLook::titled || look == WindowLook::document ||
         look == WindowLook::floating;
}

float MacWindowDecorator::bar_width() const {
  return std::max(content_size().w, min_title_bar_width);
}

bool MacWindowDecorator::has_border() const {
  return window_look() != WindowLook::no_border;
}

bool MacWindowDecorator::is_enabled(Region button) const {
  if (!has_title_bar()) {
    return false;
  }
  switch (button) {
    case Region::close_button:
      return is_closable();
    case Region::minimize_button:
      return is_minimizable();
    case Region::zoom_button:
      return is_zoomable();
    default:
      return false;
  }
}

gfx::Rect MacWindowDecorator::button_circle(Region button) {
  float center_x = 0;
  switch (button) {
    case Region::close_button:
      center_x = close_center_x;
      break;
    case Region::minimize_button:
      center_x = minimize_center_x;
      break;
    case Region::zoom_button:
      center_x = zoom_center_x;
      break;
    default:
      return {0, 0, 0, 0};
  }
  const float center_y = -title_bar_height + button_center_y;
  const float half = button_size / 2;
  return {center_x - half, center_y - half, center_x + half, center_y + half};
}

void MacWindowDecorator::draw_button(look::DrawContext& context,
                                     Region button) const {
  const gfx::Rect circle = button_circle(button);
  if (circle.is_empty()) {
    return;
  }
  // colored in the active window, or in any while the mouse is over the
  // buttons; gray otherwise, and where the window does without the button
  const bool hovered = is_button(hover());
  const bool enabled = is_enabled(button);
  ButtonColors colors = gray_colors;
  if (enabled && (is_focus() || hovered)) {
    if (button == Region::close_button) {
      colors = close_colors;
    } else if (button == Region::minimize_button) {
      colors = minimize_colors;
    } else {
      colors = zoom_colors;
    }
  }
  const look::Palette& palette = context.palette;
  gfx::Canvas& canvas = context.canvas;
  const float half = button_size / 2;
  const gfx::Rect fill = circle.inset_by_copy(button_ring, button_ring);
  canvas.fill_ring(
      {.rect = circle, .radii = gfx::Radii::uniform(half)},
      {.rect = fill, .radii = gfx::Radii::uniform(half - button_ring)},
      {.color = colors.ring.for_palette(palette)});
  canvas.fill_ellipse(fill, {.color = colors.fill.for_palette(palette)});
  if (is_pressed(button)) {
    canvas.fill_ellipse(circle, {.color = pressed_shade});
  }

  if (!enabled || !hovered) {
    return;
  }
  const float x = (circle.x0 + circle.x1) / 2;
  const float y = (circle.y0 + circle.y1) / 2;
  // opaque, so that the crossing strokes are no darker than the rest
  const gfx::Color color = colors.fill.for_palette(palette);
  const float keep =
      (1 - symbol_darken) * (is_pressed(button) ? 1 - pressed_darken : 1);
  const gfx::Paint symbol{
      .color = {color.r * keep, color.g * keep, color.b * keep, color.a},
      .stroke_width = symbol_width,
      .cap = gfx::Paint::Cap::round};
  const float bar = bar_half;
  const float diagonal = cross_half;
  switch (button) {
    case Region::close_button: {
      const auto first = std::to_array<gfx::Point>(
          {{x - diagonal, y - diagonal}, {x + diagonal, y + diagonal}});
      const auto second = std::to_array<gfx::Point>(
          {{x - diagonal, y + diagonal}, {x + diagonal, y - diagonal}});
      canvas.stroke_polyline(first, false, symbol);
      canvas.stroke_polyline(second, false, symbol);
      break;
    }
    case Region::minimize_button: {
      const auto line = std::to_array<gfx::Point>({{x - bar, y}, {x + bar, y}});
      canvas.stroke_polyline(line, false, symbol);
      break;
    }
    default: {
      const auto across =
          std::to_array<gfx::Point>({{x - bar, y}, {x + bar, y}});
      const auto down = std::to_array<gfx::Point>({{x, y - bar}, {x, y + bar}});
      canvas.stroke_polyline(across, false, symbol);
      canvas.stroke_polyline(down, false, symbol);
      break;
    }
  }
}

void MacWindowDecorator::draw_title(look::DrawContext& context) const {
  if (title().empty()) {
    return;
  }
  const text::TextSystem& text = context.text;
  const float width = bar_width() + border - title_right_margin - title_x;
  if (width <= 0) {
    return;
  }
  const std::string shown_title =
      text.string_width(title(), text::FontRole::bold) <= width
          ? title()
          : text.truncate(title(), width, text::TruncationMode::end,
                          text::FontRole::bold);
  const float baseline =
      -title_bar_height + button_center_y +
      (title_baseline * text.font_size(text::FontRole::bold));
  const Shade& color = is_focus() ? title_shade : title_inactive;
  text.shape(shown_title, text::FontRole::bold)
      .draw(context.canvas, {title_x, baseline},
            {.color = color.for_palette(context.palette)});
}

}  // namespace maclook::details
