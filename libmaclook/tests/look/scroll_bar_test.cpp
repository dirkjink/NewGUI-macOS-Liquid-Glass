// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The scroll bar in macOS's legacy style: has_scroll_bar_arrows(),
// scroll_bar_width(), draw_scroll_bar_background(), draw_scroll_bar_thumb(),
// draw_scroll_bar_border() and draw_scroll_view_frame(), as recorded drawing
// commands, rendered by Skia against the reference images of mac-reference/
// (docs/mac-look-measurements.md), and as widgets::ScrollBar draws them in a
// window in the macOS look.

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>
#include <support/scheme_half.hpp>

#include <gtest/gtest.h>
#include <libngui/gfx/canvas.hpp>
#include <libngui/gfx/color.hpp>
#include <libngui/gfx/display_list.hpp>
#include <libngui/gfx/dump.hpp>
#include <libngui/gfx/extension/backend.hpp>
#include <libngui/gfx/rect.hpp>
#include <libngui/gfx/skia_backend.hpp>
#include <libngui/interface_defs.hpp>
#include <libngui/look/control_look.hpp>
#include <libngui/look/look_registry.hpp>
#include <libngui/look/palette.hpp>
#include <libngui/test/gtest.hpp>
#include <libngui/test/image.hpp>
#include <libngui/test/image_compare.hpp>
#include <libngui/test/render.hpp>
#include <libngui/text/text_system.hpp>
#include <libngui/view.hpp>
#include <libngui/widgets/scroll_bar.hpp>
#include <libngui/window.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

namespace {

using namespace ngui;
using namespace maclook_test;

// How often \a what occurs in \a text.
int count(const std::string& text, const std::string& what) {
  int count = 0;
  for (std::size_t at = text.find(what); at != std::string::npos;
       at = text.find(what, at + 1)) {
    count++;
  }
  return count;
}

// What \a draw records on a canvas of 200 x 200 with the light macOS palette.
template <typename Draw>
std::string recorded(Draw draw) {
  gfx::Canvas canvas({0, 0, 200, 200});
  const gfx::extension::Caps caps;
  const look::Palette palette = maclook::mac_palette(false);
  look::DrawContext context{.canvas = canvas,
                            .caps = caps,
                            .palette = palette,
                            .text = text::TextSystem::get_default(),
                            .scale = 1};
  draw(context);
  return gfx::dump_text(*canvas.finish());
}

TEST(ScrollBarTest, TheBarHasASlotAndAThumbButNoArrows) {
  // What is tested: has_scroll_bar_arrows() and scroll_bar_width(); for a
  //   horizontal bar of 135 x 17 (inside widgets::ScrollBar's border of 1:
  //   1 .. 134 x 1 .. 16) the slot beside a thumb from 1 to 42, the thumb,
  //   the thumb with nothing to scroll (disabled) and the border; the frame
  //   of a scroll view with every border.
  // Success criteria: No arrows; the width is 16, Haiku's measure of 17
  //   pixels. The slot is three bands, its edges and its inside, from x = 3
  //   to 132 and y = 3 to 14; the thumb one capsule from x = 4 to 39 and
  //   y = 4 to 12; disabled no thumb; the border nothing. The scroll view's
  //   frame is a line on each side, the rectangle 1 smaller all round.
  // Why it matters: macOS's scroll bars have no arrows and no border, a
  //   thin slot and a thumb of gray; widgets::ScrollBar leaves the arrows out
  //   when the look has none (NewGUI specification 18.13).
  const auto look = maclook::create_mac_look();
  const gfx::Color base =
      maclook::mac_palette(false).get(look::ColorRole::panel_background);
  const std::string slot = recorded([&](look::DrawContext& context) {
    gfx::Rect before{1, 1, 1, 16};
    gfx::Rect after{42, 1, 134, 16};
    look->draw_scroll_bar_background(context, before, after, base, {},
                                     layout::Orientation::horizontal);
  });
  const std::string thumb = recorded([&](look::DrawContext& context) {
    gfx::Rect rect{1, 1, 42, 16};
    look->draw_scroll_bar_thumb(context, rect, base, {},
                                layout::Orientation::horizontal,
                                look::KnobStyle::none);
  });
  const std::string disabled = recorded([&](look::DrawContext& context) {
    gfx::Rect rect{1, 1, 42, 16};
    look->draw_scroll_bar_thumb(
        context, rect, base, look::ControlState::disabled,
        layout::Orientation::horizontal, look::KnobStyle::none);
  });
  const std::string border = recorded([&](look::DrawContext& context) {
    look->draw_scroll_bar_border(context, {0, 0, 135, 17}, base, {},
                                 layout::Orientation::horizontal);
  });
  gfx::Rect view_rect{0, 0, 100, 100};
  const std::string view = recorded([&](look::DrawContext& context) {
    look->draw_scroll_view_frame(context, view_rect, {}, {}, base,
                                 BorderStyle::fancy, {}, look::all_borders);
  });

  EXPECT_FALSE(look->has_scroll_bar_arrows());
  EXPECT_EQ(look->scroll_bar_width(text::TextSystem::get_default(),
                                   layout::Orientation::vertical),
            16);
  EXPECT_EQ(count(slot, "FillRect rect=[3 "), 3) << slot;
  EXPECT_EQ(count(slot, " 132 "), 3) << slot;
  EXPECT_EQ(count(thumb, "FillRRect rrect=[4 4 39 12]"), 1) << thumb;
  EXPECT_EQ(count(disabled, "Fill"), 0) << disabled;
  EXPECT_EQ(count(border, "Fill"), 0) << border;
  EXPECT_EQ(count(view, "FillRect"), 4) << view;
  EXPECT_EQ(view_rect, (gfx::Rect{1, 1, 99, 99}));
}

TEST(ScrollBarTest, MatchesTheReferenceImages) {
  // What is tested: The horizontal and vertical scroll bar of macOS 26 in
  //   the legacy style, light and dark, rendered by Skia at scale 1 in the
  //   size of the reference images (mac-reference/scroller-{h,v}-legacy.*
  //   .1x.png: 135 x 17 and 17 x 143, the thumb from 4 to 39 and from 32
  //   to 69 along the bar), as widgets::ScrollBar asks for them: the slot
  //   beside the thumb and the thumb, inside the bar's border of 1.
  // Success criteria: At least 95 % of the pixels are within 6 of the
  //   reference in every component. Measured: light 99.04 % horizontal and
  //   99.18 % vertical, dark 98.65 % and 99.18 %; the rest are the thumb's
  //   ends, the darker rim macOS draws around the thumb in dark mode and
  //   the shading of its dark slot, which the look leaves out.
  // Why it matters: The reference images are what the look imitates; this
  //   ties the slot's and the thumb's place, thickness and colors to them.
  //   The images are drawn by hand at 1x (macOS does not capture a
  //   scroller's layer), so the measure is coarse.
  const auto look = maclook::create_mac_look();
  for (const bool dark : {false, true}) {
    for (const bool horizontal : {true, false}) {
      const std::string file = std::string("scroller-") +
                               (horizontal ? "h" : "v") + "-legacy" +
                               (dark ? ".dark" : ".light") + ".1x.png";
      SCOPED_TRACE(file);
      const auto expected = read_reference(file);
      ASSERT_TRUE(expected.has_value()) << expected.error().message;
      const look::Palette palette = maclook::mac_palette(dark);
      const auto length = static_cast<float>(horizontal ? expected->width()
                                                        : expected->height());
      const layout::Orientation orientation =
          horizontal ? layout::Orientation::horizontal
                     : layout::Orientation::vertical;
      const auto along = [horizontal](float from, float to) {
        return horizontal ? gfx::Rect{from, 1, to, 16}
                          : gfx::Rect{1, from, 16, to};
      };
      gfx::Canvas canvas({0, 0, static_cast<float>(expected->width()),
                          static_cast<float>(expected->height())});
      const gfx::extension::Caps caps;
      look::DrawContext context{.canvas = canvas,
                                .caps = caps,
                                .palette = palette,
                                .text = text::TextSystem::get_default(),
                                .scale = 1};
      const gfx::Color base = palette.get(look::ColorRole::panel_background);
      gfx::Rect before = along(1, 1);
      // the thumb where macOS has it: from 4 to 39 and from 32 to 69
      const float thumb_start = horizontal ? 1.0F : 29.0F;
      const float thumb_end = horizontal ? 42.0F : 72.0F;
      gfx::Rect after = along(thumb_end, length - 1);
      look->draw_scroll_bar_background(context, before, after, base, {},
                                       orientation);
      gfx::Rect thumb = along(thumb_start, thumb_end);
      look->draw_scroll_bar_thumb(context, thumb, base, {}, orientation,
                                  look::KnobStyle::none);
      gfx::SkiaBackend backend;
      const auto image = test::render_to_image(backend, *canvas.finish(), 1,
                                               background_of(*expected));
      ASSERT_TRUE(image.has_value()) << image.error().message;

      const Agreement agreement =
          compare(*image, *expected, 6,
                  [](std::int32_t, std::int32_t) { return true; });
      EXPECT_TRUE(agreement.at_least(95))
          << agreement.matching << " of " << agreement.compared;
    }
  }
}

// The macOS look for \a window.
void use_mac_look(Window& window) {
  static const bool registered =
      maclook::register_mac_look(look::LookRegistry::get_default()).has_value();
  (void)registered;
  ASSERT_TRUE(window.set_control_look(maclook::mac_look_id).has_value());
}

// The application's scroll bar style for the scroll bars made while it lives
// (widgets::ScrollBarInfo::style).
class ScopedStyle {
 public:
  explicit ScopedStyle(widgets::ScrollBarStyle style)
      : saved_(widgets::get_scroll_bar_info()) {
    widgets::ScrollBarInfo info = saved_;
    info.style = style;
    EXPECT_TRUE(widgets::set_scroll_bar_info(info).has_value());
  }
  ScopedStyle(const ScopedStyle&) = delete;
  ScopedStyle(ScopedStyle&&) = delete;
  ~ScopedStyle() {
    EXPECT_TRUE(widgets::set_scroll_bar_info(saved_).has_value());
  }

  ScopedStyle& operator=(const ScopedStyle&) = delete;
  ScopedStyle& operator=(ScopedStyle&&) = delete;

 private:
  widgets::ScrollBarInfo saved_;
};

TEST(ScrollBarTest, MatchesItsSnapshot) {
  // What is tested: A horizontal scroll bar of 150 x 17 and a vertical one
  //   of 17 x 100, from 0 to 100 with a proportion of 0.3, at 40, and one
  //   with nothing to scroll, in a window in the macOS look, light and dark
  //   side by side, in the legacy style the application chose
  //   (widgets::ScrollBarInfo::style), rendered by Skia at scale 1 and 2
  //   against
  //   ScrollBarTest_ScrollBars.mac-liquid-glass.{light,dark}.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference images show the parts as macOS draws
  //   them by hand; the snapshot pins widgets::ScrollBar in the macOS look: no
  //   arrows, the thumb in its place along the whole bar, an empty slot
  //   when there is nothing to scroll.
  const ScopedStyle legacy(widgets::ScrollBarStyle::legacy);
  Window window({0, 0, 400, 130}, "bars");
  use_mac_look(window);
  const gfx::extension::Caps caps;
  gfx::Canvas canvas({0, 0, 400, 130});
  for (int scheme = 0; scheme < 2; scheme++) {
    const look::Palette palette = maclook::mac_palette(scheme != 0);
    const float left = static_cast<float>(scheme) * 200.0F;
    canvas.fill_rect({left, 0, left + 200, 130},
                     {.color = palette.get(look::ColorRole::panel_background)});
    const auto add = [&](gfx::Rect frame, layout::Orientation orientation,
                         bool scrolls) {
      auto* bar = dynamic_cast<widgets::ScrollBar*>(
          window.add_child(std::make_unique<widgets::ScrollBar>(
              gfx::Rect{left + frame.x0, frame.y0, left + frame.x1, frame.y1},
              "bar", nullptr, 0.0F, scrolls ? 100.0F : 0.0F, orientation)));
      bar->set_proportion(scrolls ? 0.3F : 1.0F);
      bar->set_value(scrolls ? 40.0F : 0.0F);
      canvas.draw_list(
          bar->record_tree({.caps = caps,
                            .palette = palette,
                            .text = text::TextSystem::get_default(),
                            .scale = 1}),
          {bar->frame().x0, bar->frame().y0});
    };
    add({10, 10, 160, 27}, layout::Orientation::horizontal, true);
    add({10, 40, 160, 57}, layout::Orientation::horizontal, false);
    add({170, 10, 187, 110}, layout::Orientation::vertical, true);
  }
  const gfx::DisplayListRef list = canvas.finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::render_to_image(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    for (const bool dark_half : {false, true}) {
      LIBNGUI_EXPECT_IMAGE_SNAPSHOT(
          maclook_test::scheme_half(
              *image, maclook_test::SchemeSplit::left_right, dark_half),
          "ScrollBars",
          {.look = "mac-liquid-glass",
           .scheme = dark_half ? "dark" : "light",
           .backend = "skia",
           .scale = scale,
           .tolerance = test::Tolerance::anti_aliased()});
    }
  }
}

// A part of a screenshot of mac-reference/screenshots/ around a scroll bar
// over the content: the file, the left top pixel of the part, its size in
// pixels (2x), and the thumb as the look gets it, in points within the part.
struct OverlayShot {
  const char* file;
  std::int32_t x;
  std::int32_t y;
  std::int32_t width;
  std::int32_t height;
  bool hover;
  gfx::Rect thumb;
};

// The pixels of \a image from (\a x, \a y), \a width x \a height.
test::Image cropped(const test::Image& image, std::int32_t x, std::int32_t y,
                    std::int32_t width, std::int32_t height) {
  test::Image part(width, height);
  for (std::int32_t row = 0; row < height; row++) {
    for (std::int32_t column = 0; column < width; column++) {
      part.set(column, row, image.at(x + column, y + row));
    }
  }
  return part;
}

TEST(ScrollBarTest, OverOtherContentOnlyTheThumbShows) {
  // What is tested: scroll_bars_overlay(); the vertical scroll bar of macOS 26
  //   over the content in real windows, light and dark: without the mouse
  //   (mac-reference/screenshots/overlay-scroller-idle.*.png) and under it
  //   (menu.light.png, menu-dark.png), 2x; each the bar's 17 points at the
  //   right edge of the scroll view, along the thumb's end. Rendered by
  //   Skia at scale 2 as widgets::ScrollBar asks for it
  //   (draw_overlay_scroll_bar(), opacity 1, look::ControlState::hover under
  //   the mouse), the bar longer than the part, the thumb where macOS shows it;
  //   and at opacity 0.5 and 0.
  // Success criteria: The look lays its scroll bars over the content. At
  //   least 97 % of the pixels are within 6 of the screenshot in every
  //   component. Measured: without the mouse 98.8 % light and dark, under
  //   it 98.5 % light and 98.6 % dark; the rest is the thumb's rounded end. At
  //   half opacity the thumb's color has half its alpha; at 0 nothing is drawn.
  // Why it matters: macOS's default scroll bars are a thin thumb over the
  //   content, which widens with its track under the mouse and fades out;
  //   NewGUI shows and fades it (specification 18.15), the look draws it.
  const auto look = maclook::create_mac_look();
  EXPECT_TRUE(look->scroll_bars_overlay());
  // the scroll views' right edges at x = 855 (idle light), 833 (idle
  // dark), 1095 (under the mouse), the window's edge 800 pixels to the left
  const auto shots = std::to_array<OverlayShot>({
      {.file = "overlay-scroller-idle.light.png",
       .x = 821,
       .y = 506,
       .width = 34,
       .height = 84,
       .hover = false,
       .thumb = {0, 5, 17, 37}},
      {.file = "overlay-scroller-idle.dark.png",
       .x = 799,
       .y = 516,
       .width = 34,
       .height = 84,
       .hover = false,
       .thumb = {0, 5, 17, 37}},
      {.file = "menu.light.png",
       .x = 1061,
       .y = 740,
       .width = 34,
       .height = 60,
       .hover = true,
       .thumb = {0, 11.5F, 17, 60}},
      {.file = "menu-dark.png",
       .x = 1061,
       .y = 740,
       .width = 34,
       .height = 60,
       .hover = true,
       .thumb = {0, 11.5F, 17, 60}},
  });
  for (const OverlayShot& shot : shots) {
    SCOPED_TRACE(shot.file);
    const auto screenshot =
        read_reference(std::string("screenshots/") + shot.file);
    ASSERT_TRUE(screenshot.has_value()) << screenshot.error().message;
    const test::Image expected =
        cropped(*screenshot, shot.x, shot.y, shot.width, shot.height);
    const bool dark =
        std::string_view(shot.file).find("dark") != std::string_view::npos;
    const look::Palette palette = maclook::mac_palette(dark);
    const float width = to_points(shot.width);
    const float height = to_points(shot.height);
    gfx::Canvas canvas({0, 0, width, height});
    const gfx::extension::Caps caps;
    look::DrawContext context{.canvas = canvas,
                              .caps = caps,
                              .palette = palette,
                              .text = text::TextSystem::get_default(),
                              .scale = 2};
    look->draw_overlay_scroll_bar(
        context, {0, -40, width, height + 40}, shot.thumb, {},
        shot.hover ? look::ControlStateFlags(look::ControlState::hover)
                   : look::ControlStateFlags{},
        layout::Orientation::vertical, 1);
    gfx::SkiaBackend backend;
    const auto image = test::render_to_image(backend, *canvas.finish(), 2,
                                             background_of(expected));
    ASSERT_TRUE(image.has_value()) << image.error().message;
    const Agreement agreement = compare(
        *image, expected, 6, [](std::int32_t, std::int32_t) { return true; });
    EXPECT_TRUE(agreement.at_least(97))
        << agreement.matching << " of " << agreement.compared;
  }
  const auto recorded = [&](float opacity) {
    gfx::Canvas canvas({0, 0, 17, 152});
    const gfx::extension::Caps caps;
    const look::Palette palette = maclook::mac_palette(false);
    look::DrawContext context{.canvas = canvas,
                              .caps = caps,
                              .palette = palette,
                              .text = text::TextSystem::get_default(),
                              .scale = 1};
    look->draw_overlay_scroll_bar(context, {0, 0, 17, 152}, {1, 32, 16, 80}, {},
                                  {}, layout::Orientation::vertical, opacity);
    return gfx::dump_text(*canvas.finish());
  };
  EXPECT_NE(recorded(0.5F).find(" 0.5)"), std::string::npos) << recorded(0.5F);
  EXPECT_EQ(recorded(0).find("Fill"), std::string::npos);
}

TEST(ScrollBarTest, OverlayMatchesItsSnapshot) {
  // What is tested: Scroll bars over the content (the macOS look's style)
  //   in a window, light and dark side by side: one that scrolled (shown),
  //   one under the mouse (shown with its track) and one that did neither
  //   (not shown), rendered by Skia at scale 1 and 2 against
  //   ScrollBarTest_OverlayScrollBars.mac-liquid-glass.{light,dark}.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The snapshot pins the overlay scroll bars as
  //   widgets::ScrollBar shows them in the macOS look.
  const ScopedStyle from_look(widgets::ScrollBarStyle::from_look);
  Window window({0, 0, 400, 130}, "overlay");
  use_mac_look(window);
  const gfx::extension::Caps caps;
  gfx::Canvas canvas({0, 0, 400, 130});
  for (int scheme = 0; scheme < 2; scheme++) {
    const look::Palette palette = maclook::mac_palette(scheme != 0);
    const float left = static_cast<float>(scheme) * 200.0F;
    canvas.fill_rect({left, 0, left + 200, 130},
                     {.color = palette.get(look::ColorRole::panel_background)});
    const auto add = [&](gfx::Rect frame, int how) {
      auto* bar = dynamic_cast<widgets::ScrollBar*>(
          window.add_child(std::make_unique<widgets::ScrollBar>(
              gfx::Rect{left + frame.x0, frame.y0, left + frame.x1, frame.y1},
              "bar", nullptr, 0.0F, 100.0F, layout::Orientation::horizontal)));
      bar->set_proportion(0.3F);
      if (how == 0) {
        bar->set_value(40.0F);
      } else if (how == 1) {
        bar->mouse_moved({50, 8}, MouseTransit::entered, nullptr);
      }
      canvas.draw_list(
          bar->record_tree({.caps = caps,
                            .palette = palette,
                            .text = text::TextSystem::get_default(),
                            .scale = 1}),
          {bar->frame().x0, bar->frame().y0});
    };
    add({10, 10, 190, 27}, 0);
    add({10, 40, 190, 57}, 1);
    add({10, 70, 190, 87}, 2);
  }
  const gfx::DisplayListRef list = canvas.finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::render_to_image(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    for (const bool dark_half : {false, true}) {
      LIBNGUI_EXPECT_IMAGE_SNAPSHOT(
          maclook_test::scheme_half(
              *image, maclook_test::SchemeSplit::left_right, dark_half),
          "OverlayScrollBars",
          {.look = "mac-liquid-glass",
           .scheme = dark_half ? "dark" : "light",
           .backend = "skia",
           .scale = scale,
           .tolerance = test::Tolerance::anti_aliased()});
    }
  }
}

}  // namespace
