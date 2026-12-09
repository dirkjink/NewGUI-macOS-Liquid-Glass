// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The scroll bar in macOS's legacy style: HasScrollBarArrows(),
// ScrollBarWidth(), DrawScrollBarBackground(), DrawScrollBarThumb(),
// DrawScrollBarBorder() and DrawScrollViewFrame(), as recorded drawing
// commands, rendered by Skia against the reference images of mac-reference/
// (docs/mac-look-measurements.md), and as BScrollBar draws them in a window in
// the macOS look.

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>

#include <gtest/gtest.h>
#include <libngui/ControlLook.hpp>
#include <libngui/InterfaceDefs.hpp>
#include <libngui/LookRegistry.hpp>
#include <libngui/Palette.hpp>
#include <libngui/ScrollBar.hpp>
#include <libngui/TextSystem.hpp>
#include <libngui/View.hpp>
#include <libngui/Window.hpp>
#include <libngui/gfx/Backend.hpp>
#include <libngui/gfx/Canvas.hpp>
#include <libngui/gfx/Color.hpp>
#include <libngui/gfx/DisplayList.hpp>
#include <libngui/gfx/Dump.hpp>
#include <libngui/gfx/Rect.hpp>
#include <libngui/gfx/SkiaBackend.hpp>
#include <libngui/test/GTest.hpp>
#include <libngui/test/Image.hpp>
#include <libngui/test/ImageCompare.hpp>
#include <libngui/test/Render.hpp>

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
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 200, .y1 = 200});
  const gfx::Caps caps;
  const Palette palette = maclook::mac_palette(false);
  DrawContext context{.canvas = canvas,
                      .caps = caps,
                      .palette = palette,
                      .text = TextSystem::Default(),
                      .scale = 1};
  draw(context);
  return gfx::DumpText(*canvas.Finish());
}

TEST(ScrollBarTest, TheBarHasASlotAndAThumbButNoArrows) {
  // What is tested: HasScrollBarArrows() and ScrollBarWidth(); for a
  //   horizontal bar of 135 x 17 (inside BScrollBar's border of 1:
  //   1 .. 134 x 1 .. 16) the slot beside a thumb from 1 to 42, the thumb,
  //   the thumb with nothing to scroll (disabled) and the border; the frame
  //   of a scroll view with every border.
  // Success criteria: No arrows; the width is 16, Haiku's measure of 17
  //   pixels. The slot is three bands, its edges and its inside, from x = 3
  //   to 132 and y = 3 to 14; the thumb one capsule from x = 4 to 39 and
  //   y = 4 to 12; disabled no thumb; the border nothing. The scroll view's
  //   frame is a line on each side, the rectangle 1 smaller all round.
  // Why it matters: macOS's scroll bars have no arrows and no border, a
  //   thin slot and a thumb of gray; BScrollBar leaves the arrows out when
  //   the look has none (NewGUI specification 18.13).
  const auto look = maclook::create_mac_look();
  const gfx::Color base =
      maclook::mac_palette(false).Get(BColorWhich::PanelBackground);
  const std::string slot = recorded([&](DrawContext& context) {
    gfx::Rect before{.x0 = 1, .y0 = 1, .x1 = 1, .y1 = 16};
    gfx::Rect after{.x0 = 42, .y0 = 1, .x1 = 134, .y1 = 16};
    look->DrawScrollBarBackground(context, before, after, base, {},
                                  BOrientation::Horizontal);
  });
  const std::string thumb = recorded([&](DrawContext& context) {
    gfx::Rect rect{.x0 = 1, .y0 = 1, .x1 = 42, .y1 = 16};
    look->DrawScrollBarThumb(context, rect, base, {}, BOrientation::Horizontal,
                             KnobStyle::None);
  });
  const std::string disabled = recorded([&](DrawContext& context) {
    gfx::Rect rect{.x0 = 1, .y0 = 1, .x1 = 42, .y1 = 16};
    look->DrawScrollBarThumb(context, rect, base, ControlState::Disabled,
                             BOrientation::Horizontal, KnobStyle::None);
  });
  const std::string border = recorded([&](DrawContext& context) {
    look->DrawScrollBarBorder(context, {.x0 = 0, .y0 = 0, .x1 = 135, .y1 = 17},
                              base, {}, BOrientation::Horizontal);
  });
  gfx::Rect view_rect{.x0 = 0, .y0 = 0, .x1 = 100, .y1 = 100};
  const std::string view = recorded([&](DrawContext& context) {
    look->DrawScrollViewFrame(context, view_rect, {}, {}, base,
                              BBorderStyle::Fancy, {}, kAllBorders);
  });

  EXPECT_FALSE(look->HasScrollBarArrows());
  EXPECT_EQ(look->ScrollBarWidth(TextSystem::Default(), BOrientation::Vertical),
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
  //   to 69 along the bar), as BScrollBar asks for them: the slot beside the
  //   thumb and the thumb, inside the bar's border of 1.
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
      const Palette palette = maclook::mac_palette(dark);
      const auto length = static_cast<float>(horizontal ? expected->Width()
                                                        : expected->Height());
      const BOrientation orientation =
          horizontal ? BOrientation::Horizontal : BOrientation::Vertical;
      const auto along = [horizontal](float from, float to) {
        return horizontal ? gfx::Rect{.x0 = from, .y0 = 1, .x1 = to, .y1 = 16}
                          : gfx::Rect{.x0 = 1, .y0 = from, .x1 = 16, .y1 = to};
      };
      gfx::Canvas canvas({.x0 = 0,
                          .y0 = 0,
                          .x1 = static_cast<float>(expected->Width()),
                          .y1 = static_cast<float>(expected->Height())});
      const gfx::Caps caps;
      DrawContext context{.canvas = canvas,
                          .caps = caps,
                          .palette = palette,
                          .text = TextSystem::Default(),
                          .scale = 1};
      const gfx::Color base = palette.Get(BColorWhich::PanelBackground);
      gfx::Rect before = along(1, 1);
      // the thumb where macOS has it: from 4 to 39 and from 32 to 69
      const float thumb_start = horizontal ? 1.0F : 29.0F;
      const float thumb_end = horizontal ? 42.0F : 72.0F;
      gfx::Rect after = along(thumb_end, length - 1);
      look->DrawScrollBarBackground(context, before, after, base, {},
                                    orientation);
      gfx::Rect thumb = along(thumb_start, thumb_end);
      look->DrawScrollBarThumb(context, thumb, base, {}, orientation,
                               KnobStyle::None);
      gfx::SkiaBackend backend;
      const auto image = test::RenderToImage(backend, *canvas.Finish(), 1,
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
void use_mac_look(BWindow& window) {
  static const bool registered =
      maclook::register_mac_look(LookRegistry::Default());
  (void)registered;
  ASSERT_TRUE(window.SetControlLook(maclook::mac_look_id).has_value());
}

// The application's scroll bar style for the scroll bars made while it lives
// (BScrollBarInfo::style).
class ScopedStyle {
 public:
  explicit ScopedStyle(BScrollBarStyle style) : saved_(GetScrollBarInfo()) {
    BScrollBarInfo info = saved_;
    info.style = style;
    EXPECT_TRUE(SetScrollBarInfo(info).has_value());
  }
  ScopedStyle(const ScopedStyle&) = delete;
  ScopedStyle(ScopedStyle&&) = delete;
  ~ScopedStyle() { EXPECT_TRUE(SetScrollBarInfo(saved_).has_value()); }

  ScopedStyle& operator=(const ScopedStyle&) = delete;
  ScopedStyle& operator=(ScopedStyle&&) = delete;

 private:
  BScrollBarInfo saved_;
};

TEST(ScrollBarTest, MatchesItsSnapshot) {
  // What is tested: A horizontal scroll bar of 150 x 17 and a vertical one
  //   of 17 x 100, from 0 to 100 with a proportion of 0.3, at 40, and one
  //   with nothing to scroll, in a window in the macOS look, light and dark
  //   side by side, in the legacy style the application chose
  //   (BScrollBarInfo::style), rendered by Skia at scale 1 and 2 against
  //   ScrollBarTest_ScrollBars.mac-liquid-glass.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference images show the parts as macOS draws
  //   them by hand; the snapshot pins BScrollBar in the macOS look: no
  //   arrows, the thumb in its place along the whole bar, an empty slot
  //   when there is nothing to scroll.
  const ScopedStyle legacy(BScrollBarStyle::Legacy);
  BWindow window({.x0 = 0, .y0 = 0, .x1 = 400, .y1 = 130}, "bars");
  use_mac_look(window);
  const gfx::Caps caps;
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 400, .y1 = 130});
  for (int scheme = 0; scheme < 2; scheme++) {
    const Palette palette = maclook::mac_palette(scheme != 0);
    const float left = static_cast<float>(scheme) * 200.0F;
    canvas.FillRect({.x0 = left, .y0 = 0, .x1 = left + 200, .y1 = 130},
                    {.color = palette.Get(BColorWhich::PanelBackground)});
    const auto add = [&](gfx::Rect frame, BOrientation orientation,
                         bool scrolls) {
      auto* bar = dynamic_cast<BScrollBar*>(
          window.AddChild(std::make_unique<BScrollBar>(
              gfx::Rect{.x0 = left + frame.x0,
                        .y0 = frame.y0,
                        .x1 = left + frame.x1,
                        .y1 = frame.y1},
              "bar", nullptr, 0.0F, scrolls ? 100.0F : 0.0F, orientation)));
      bar->SetProportion(scrolls ? 0.3F : 1.0F);
      bar->SetValue(scrolls ? 40.0F : 0.0F);
      canvas.DrawList(bar->RecordTree({.caps = caps,
                                       .palette = palette,
                                       .text = TextSystem::Default(),
                                       .scale = 1}),
                      {.x = bar->Frame().x0, .y = bar->Frame().y0});
    };
    add({.x0 = 10, .y0 = 10, .x1 = 160, .y1 = 27}, BOrientation::Horizontal,
        true);
    add({.x0 = 10, .y0 = 40, .x1 = 160, .y1 = 57}, BOrientation::Horizontal,
        false);
    add({.x0 = 170, .y0 = 10, .x1 = 187, .y1 = 110}, BOrientation::Vertical,
        true);
  }
  const gfx::DisplayListRef list = canvas.Finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::RenderToImage(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    EXPECT_IMAGE_SNAPSHOT(*image, "ScrollBars",
                          {.look = "mac-liquid-glass",
                           .backend = "skia",
                           .scale = scale,
                           .tolerance = test::Tolerance::AntiAliased()});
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
      part.Set(column, row, image.At(x + column, y + row));
    }
  }
  return part;
}

TEST(ScrollBarTest, OverOtherContentOnlyTheThumbShows) {
  // What is tested: ScrollBarsOverlay(); the vertical scroll bar of macOS 26
  //   over the content in real windows, light and dark: without the mouse
  //   (mac-reference/screenshots/overlay-scroller-idle.*.png) and under it
  //   (menu.light.png, menu-dark.png), 2x; each the bar's 17 points at the
  //   right edge of the scroll view, along the thumb's end. Rendered by
  //   Skia at scale 2 as BScrollBar asks for it (DrawOverlayScrollBar(),
  //   opacity 1, ControlState::Hover under the mouse), the bar longer than
  //   the part, the thumb where macOS shows it; and at opacity 0.5 and 0.
  // Success criteria: The look lays its scroll bars over the content. At
  //   least 97 % of the pixels are within 6 of the screenshot in every
  //   component. Measured: without the mouse 98.8 % light and dark, under
  //   it 98.5 % light and 98.6 % dark; the rest is the thumb's rounded end. At
  //   half opacity the thumb's color has half its alpha; at 0 nothing is drawn.
  // Why it matters: macOS's default scroll bars are a thin thumb over the
  //   content, which widens with its track under the mouse and fades out;
  //   NewGUI shows and fades it (specification 18.15), the look draws it.
  const auto look = maclook::create_mac_look();
  EXPECT_TRUE(look->ScrollBarsOverlay());
  // the scroll views' right edges at x = 855 (idle light), 833 (idle
  // dark), 1095 (under the mouse), the window's edge 800 pixels to the left
  const auto shots = std::to_array<OverlayShot>({
      {.file = "overlay-scroller-idle.light.png",
       .x = 821,
       .y = 506,
       .width = 34,
       .height = 84,
       .hover = false,
       .thumb = {.x0 = 0, .y0 = 5, .x1 = 17, .y1 = 37}},
      {.file = "overlay-scroller-idle.dark.png",
       .x = 799,
       .y = 516,
       .width = 34,
       .height = 84,
       .hover = false,
       .thumb = {.x0 = 0, .y0 = 5, .x1 = 17, .y1 = 37}},
      {.file = "menu.light.png",
       .x = 1061,
       .y = 740,
       .width = 34,
       .height = 60,
       .hover = true,
       .thumb = {.x0 = 0, .y0 = 11.5F, .x1 = 17, .y1 = 60}},
      {.file = "menu-dark.png",
       .x = 1061,
       .y = 740,
       .width = 34,
       .height = 60,
       .hover = true,
       .thumb = {.x0 = 0, .y0 = 11.5F, .x1 = 17, .y1 = 60}},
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
    const Palette palette = maclook::mac_palette(dark);
    const float width = to_points(shot.width);
    const float height = to_points(shot.height);
    gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = width, .y1 = height});
    const gfx::Caps caps;
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 2};
    look->DrawOverlayScrollBar(
        context, {.x0 = 0, .y0 = -40, .x1 = width, .y1 = height + 40},
        shot.thumb, {},
        shot.hover ? ControlStateFlags(ControlState::Hover)
                   : ControlStateFlags{},
        BOrientation::Vertical, 1);
    gfx::SkiaBackend backend;
    const auto image = test::RenderToImage(backend, *canvas.Finish(), 2,
                                           background_of(expected));
    ASSERT_TRUE(image.has_value()) << image.error().message;
    const Agreement agreement = compare(
        *image, expected, 6, [](std::int32_t, std::int32_t) { return true; });
    EXPECT_TRUE(agreement.at_least(97))
        << agreement.matching << " of " << agreement.compared;
  }
  const auto recorded = [&](float opacity) {
    gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 17, .y1 = 152});
    const gfx::Caps caps;
    const Palette palette = maclook::mac_palette(false);
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 1};
    look->DrawOverlayScrollBar(context, {.x0 = 0, .y0 = 0, .x1 = 17, .y1 = 152},
                               {.x0 = 1, .y0 = 32, .x1 = 16, .y1 = 80}, {}, {},
                               BOrientation::Vertical, opacity);
    return gfx::DumpText(*canvas.Finish());
  };
  EXPECT_NE(recorded(0.5F).find(" 0.5)"), std::string::npos) << recorded(0.5F);
  EXPECT_EQ(recorded(0).find("Fill"), std::string::npos);
}

TEST(ScrollBarTest, OverlayMatchesItsSnapshot) {
  // What is tested: Scroll bars over the content (the macOS look's style)
  //   in a window, light and dark side by side: one that scrolled (shown),
  //   one under the mouse (shown with its track) and one that did neither
  //   (not shown), rendered by Skia at scale 1 and 2 against
  //   ScrollBarTest_OverlayScrollBars.mac-liquid-glass.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The snapshot pins the overlay scroll bars as
  //   BScrollBar shows them in the macOS look.
  const ScopedStyle from_look(BScrollBarStyle::FromLook);
  BWindow window({.x0 = 0, .y0 = 0, .x1 = 400, .y1 = 130}, "overlay");
  use_mac_look(window);
  const gfx::Caps caps;
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 400, .y1 = 130});
  for (int scheme = 0; scheme < 2; scheme++) {
    const Palette palette = maclook::mac_palette(scheme != 0);
    const float left = static_cast<float>(scheme) * 200.0F;
    canvas.FillRect({.x0 = left, .y0 = 0, .x1 = left + 200, .y1 = 130},
                    {.color = palette.Get(BColorWhich::PanelBackground)});
    const auto add = [&](gfx::Rect frame, int how) {
      auto* bar = dynamic_cast<BScrollBar*>(
          window.AddChild(std::make_unique<BScrollBar>(
              gfx::Rect{.x0 = left + frame.x0,
                        .y0 = frame.y0,
                        .x1 = left + frame.x1,
                        .y1 = frame.y1},
              "bar", nullptr, 0.0F, 100.0F, BOrientation::Horizontal)));
      bar->SetProportion(0.3F);
      if (how == 0) {
        bar->SetValue(40.0F);
      } else if (how == 1) {
        bar->MouseMoved({.x = 50, .y = 8}, BMouseTransit::Entered, nullptr);
      }
      canvas.DrawList(bar->RecordTree({.caps = caps,
                                       .palette = palette,
                                       .text = TextSystem::Default(),
                                       .scale = 1}),
                      {.x = bar->Frame().x0, .y = bar->Frame().y0});
    };
    add({.x0 = 10, .y0 = 10, .x1 = 190, .y1 = 27}, 0);
    add({.x0 = 10, .y0 = 40, .x1 = 190, .y1 = 57}, 1);
    add({.x0 = 10, .y0 = 70, .x1 = 190, .y1 = 87}, 2);
  }
  const gfx::DisplayListRef list = canvas.Finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::RenderToImage(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    EXPECT_IMAGE_SNAPSHOT(*image, "OverlayScrollBars",
                          {.look = "mac-liquid-glass",
                           .backend = "skia",
                           .scale = scale,
                           .tolerance = test::Tolerance::AntiAliased()});
  }
}

}  // namespace
