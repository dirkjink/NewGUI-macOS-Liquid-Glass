// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The slider and the progress bar in the macOS style: DrawSliderBar(),
// DrawSliderThumb(), SliderBarColor() and DrawStatusBar(), rendered by Skia
// against the reference images of mac-reference/
// (docs/mac-look-measurements.md).

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>

#include <gtest/gtest.h>
#include <libngui/ControlLook.hpp>
#include <libngui/Error.hpp>
#include <libngui/InterfaceDefs.hpp>
#include <libngui/Palette.hpp>
#include <libngui/TextSystem.hpp>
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
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <limits>
#include <string>
#include <utility>

namespace {

using namespace ngui;
using namespace maclook_test;

// What \a draw draws on a canvas of \a width x \a height points with the
// macOS palette, rendered by Skia at scale 2 on \a clear.
template <typename Draw>
std::expected<test::Image, Error> rendered(Draw draw, float width, float height,
                                           const Palette& palette,
                                           const gfx::Color& clear) {
  const auto look = maclook::create_mac_look();
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = width, .y1 = height});
  const gfx::Caps caps;
  DrawContext context{.canvas = canvas,
                      .caps = caps,
                      .palette = palette,
                      .text = TextSystem::Default(),
                      .scale = 2};
  draw(*look, context);
  gfx::SkiaBackend backend;
  return test::RenderToImage(backend, *canvas.Finish(), 2, clear);
}

TEST(SliderTest, TheBarIsFilledInTheAccentBeforeTheThumb) {
  // What is tested: SliderBarColor() light and dark; the drawing commands of
  //   DrawSliderBar() at 0.5, rendered by Skia, when BSlider asks for no
  //   fill (left and right color the same, its default) and when it asks
  //   for a red one (UseFillColor()).
  // Success criteria: The bar's color is macOS's track gray (#E6E6E6 /
  //   #343434). Without a fill of its own the part before the thumb is the
  //   palette's accent (ControlMark, #0077F9); with one, red.
  // Why it matters: BSlider fills the bar only on request, macOS always
  //   does, in the accent; a fill color the application chose must still
  //   win.
  const auto look = maclook::create_mac_look();
  const Palette light = maclook::mac_palette(false);
  const gfx::Color track = look->SliderBarColor(light, {});
  const gfx::Color red{.r = 1, .g = 0, .b = 0, .a = 1};
  // the bar from 0 to 100 at 0.5: a pixel before the middle and one after
  const auto bar = [&](const gfx::Color& left) {
    const auto image = rendered(
        [&](const ControlLook& slider, DrawContext& context) {
          slider.DrawSliderBar(context, {.x0 = 0, .y0 = 7, .x1 = 100, .y1 = 13},
                               {}, left, track, 0.5F, {},
                               BOrientation::Horizontal);
        },
        100, 20, light, {.r = 1, .g = 1, .b = 1, .a = 1});
    if (!image.has_value()) {
      return std::pair<test::Rgba8, test::Rgba8>{};
    }
    return std::pair{image->At(40, 20), image->At(160, 20)};
  };
  const auto rgb = [](const gfx::Color& color) {
    const auto byte = [](float value) {
      return static_cast<std::uint8_t>(std::lround(value * 255));
    };
    return test::Rgba8{
        .r = byte(color.r), .g = byte(color.g), .b = byte(color.b), .a = 255};
  };

  const auto [plainBefore, plainAfter] = bar(track);
  const auto [filledBefore, filledAfter] = bar(red);

  EXPECT_EQ(track, gfx::Color::FromRgba8(0xE6, 0xE6, 0xE6, 255));
  EXPECT_EQ(look->SliderBarColor(maclook::mac_palette(true), {}),
            gfx::Color::FromRgba8(0x34, 0x34, 0x34, 255));
  EXPECT_EQ(plainBefore, rgb(light.Get(BColorWhich::ControlMark)));
  EXPECT_EQ(plainAfter, rgb(track));
  EXPECT_EQ(filledBefore, rgb(red));
  EXPECT_EQ(filledAfter, rgb(track));
}

TEST(SliderTest, MatchesTheReferenceImages) {
  // What is tested: The slider (track, fill and thumb) and the progress bar
  //   of the macOS look, light and dark, rendered by Skia at scale 2 in the
  //   size and place of the reference images of macOS 26
  //   (mac-reference/{slider,progress}.{light,dark}.2x.png): the slider's
  //   frame 160 x 24 at (12, 12) with the thumb 20 x 16 where macOS has
  //   it; the progress bar's frame 160 x 12 at (12, 12), filled to x = 107.
  // Success criteria: In the control and 2 points around it, at least 97 %
  //   of the pixels are within 6 of the reference in every component.
  //   Measured: progress bar 99.3 % light and dark; slider 98.7 % light and
  //   98.4 % dark. The rest are the thumb's corners, which macOS rounds as a
  //   continuous curve and the look as a circle, its shadow, which macOS
  //   blurs, and the ends of the capsules.
  // Why it matters: The reference images are what the look imitates; this
  //   ties the thickness of track and bar, their colors and the thumb to
  //   them.
  for (const bool dark : {false, true}) {
    const Palette palette = maclook::mac_palette(dark);
    const std::string scheme = dark ? ".dark" : ".light";
    {
      SCOPED_TRACE("progress" + scheme);
      const auto expected = read_reference("progress" + scheme + ".2x.png");
      ASSERT_TRUE(expected.has_value()) << expected.error().message;
      const auto image = rendered(
          [](const ControlLook& look, DrawContext& context) {
            gfx::Rect rect{.x0 = 12, .y0 = 12, .x1 = 172, .y1 = 24};
            look.DrawStatusBar(context, rect, {},
                               context.palette.Get(BColorWhich::StatusBar),
                               107);
          },
          to_points(expected->Width()), to_points(expected->Height()), palette,
          background_of(*expected));
      ASSERT_TRUE(image.has_value()) << image.error().message;
      // the bar and 2 points around it
      const Agreement agreement =
          compare(*image, *expected, 6, [](std::int32_t x, std::int32_t y) {
            return x >= 20 && x < 348 && y >= 24 && y < 48;
          });
      EXPECT_TRUE(agreement.at_least(97))
          << agreement.matching << " of " << agreement.compared;
    }
    {
      SCOPED_TRACE("slider" + scheme);
      const auto expected = read_reference("slider" + scheme + ".2x.png");
      ASSERT_TRUE(expected.has_value()) << expected.error().message;
      const auto image = rendered(
          [](const ControlLook& look, DrawContext& context) {
            const gfx::Color track = look.SliderBarColor(context.palette, {});
            look.DrawSliderBar(
                context, {.x0 = 12, .y0 = 21, .x1 = 172, .y1 = 27}, {}, track,
                track, (77.0F - 12) / 160, {}, BOrientation::Horizontal);
            gfx::Rect thumb{.x0 = 67, .y0 = 16, .x1 = 87, .y1 = 32};
            look.DrawSliderThumb(context, thumb, {}, {},
                                 BOrientation::Horizontal);
          },
          to_points(expected->Width()), to_points(expected->Height()), palette,
          background_of(*expected));
      ASSERT_TRUE(image.has_value()) << image.error().message;
      // the slider and 2 points around it
      const Agreement agreement =
          compare(*image, *expected, 6, [](std::int32_t x, std::int32_t y) {
            return x >= 20 && x < 348 && y >= 22 && y < 70;
          });
      EXPECT_TRUE(agreement.at_least(97))
          << agreement.matching << " of " << agreement.compared;
    }
  }
}

TEST(SliderTest, TheTickMarksAreDotsAndTheTriangleIsTheThumb) {
  // What is tested: DrawSliderHashMarks() of a horizontal bar from x = 20
  //   to 163 with 6 points on either side (BSlider's HashMarksFrame()), 10
  //   marks below, above and on both sides, and 1 mark; DrawSliderTriangle()
  //   against DrawSliderThumb() in the same frame.
  // Success criteria: Below and above 10 dots 2 across each, barely
  //   rounded, both sides 20, 1 mark still 2 (the ends, as in Haiku); at
  //   most as many as fit a dot's width apart on the 140 between the first
  //   and the last: 71, also for 72 marks and for the largest count on
  //   both sides (142); the triangle is drawn as the thumb.
  // Why it matters: macOS marks a slider's stops with dots, not lines, and
  //   has one kind of thumb; Haiku's triangle thumb must not fall back to
  //   the flat look's. The count comes unbounded from the application:
  //   10 million marks took 2.7 s and 5.5 GB per redraw, the largest count
  //   ended in std::bad_alloc (docs/assessment, finding 1).
  const auto look = maclook::create_mac_look();
  const Palette light = maclook::mac_palette(false);
  const auto recorded = [&](auto draw) {
    gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 200, .y1 = 60});
    const gfx::Caps caps;
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = light,
                        .text = TextSystem::Default(),
                        .scale = 1};
    draw(context);
    return gfx::DumpText(*canvas.Finish());
  };
  const auto marks = [&](std::int32_t count, BHashMarkLocation location) {
    return recorded([&](DrawContext& context) {
      gfx::Rect rect{.x0 = 20, .y0 = 19, .x1 = 163, .y1 = 37};
      look->DrawSliderHashMarks(context, rect, {}, count, location, {},
                                BOrientation::Horizontal);
    });
  };
  const auto count = [](const std::string& text) {
    int found = 0;
    for (std::size_t at = text.find("FillRRect"); at != std::string::npos;
         at = text.find("FillRRect", at + 1)) {
      found++;
    }
    return found;
  };
  const std::string triangle = recorded([&](DrawContext& context) {
    gfx::Rect rect{.x0 = 40, .y0 = 20, .x1 = 60, .y1 = 36};
    look->DrawSliderTriangle(context, rect, {}, {}, BOrientation::Horizontal);
  });
  const std::string thumb = recorded([&](DrawContext& context) {
    gfx::Rect rect{.x0 = 40, .y0 = 20, .x1 = 60, .y1 = 36};
    look->DrawSliderThumb(context, rect, {}, {}, BOrientation::Horizontal);
  });

  EXPECT_EQ(count(marks(10, BHashMarkLocation::BottomOrRight)), 10);
  EXPECT_EQ(count(marks(10, BHashMarkLocation::TopOrLeft)), 10);
  EXPECT_EQ(count(marks(10, BHashMarkLocation::Both)), 20);
  EXPECT_EQ(count(marks(1, BHashMarkLocation::BottomOrRight)), 2);
  EXPECT_EQ(count(marks(71, BHashMarkLocation::BottomOrRight)), 71);
  EXPECT_EQ(count(marks(72, BHashMarkLocation::BottomOrRight)), 71);
  EXPECT_EQ(count(marks(std::numeric_limits<std::int32_t>::max(),
                        BHashMarkLocation::Both)),
            142);
  EXPECT_NE(marks(10, BHashMarkLocation::BottomOrRight)
                .find("FillRRect rrect=[21 34 23 36] radii=(0.5 0.5 0.5 0.5)"),
            std::string::npos)
      << marks(10, BHashMarkLocation::BottomOrRight);
  EXPECT_EQ(triangle, thumb);
}

TEST(SliderTest, TheTickMarksMatchTheReferenceImages) {
  // What is tested: The tick marks of macOS 26's slider with eleven of
  //   them, light and dark, rendered by Skia at scale 2 in the place of the
  //   reference images (mac-reference/slider-ticks.*.2x.png: the dots
  //   2 across at y = 35, from x = 22 to 162, 14 apart), as BSlider asks
  //   for them (the bar with 6 on either side, from x = 20 to 163),
  //   compared in the row of the dots except under the thumb and its
  //   shadow, which hide the fifth.
  // Success criteria: At least 97 % of the compared pixels are within 6 of
  //   the reference in every component. Measured: 98.1 % light and dark;
  //   the rest are the dots' corners.
  // Why it matters: The reference images are what the look imitates; this
  //   ties the dots' size, color and place to them.
  const auto look = maclook::create_mac_look();
  for (const bool dark : {false, true}) {
    const Palette palette = maclook::mac_palette(dark);
    const std::string file =
        std::string("slider-ticks") + (dark ? ".dark" : ".light") + ".2x.png";
    SCOPED_TRACE(file);
    const auto expected = read_reference(file);
    ASSERT_TRUE(expected.has_value()) << expected.error().message;
    const auto image = rendered(
        [](const ControlLook& slider, DrawContext& context) {
          gfx::Rect rect{.x0 = 20, .y0 = 19, .x1 = 163, .y1 = 37};
          slider.DrawSliderHashMarks(context, rect, {}, 11,
                                     BHashMarkLocation::BottomOrRight, {},
                                     BOrientation::Horizontal);
        },
        to_points(expected->Width()), to_points(expected->Height()), palette,
        background_of(*expected));
    ASSERT_TRUE(image.has_value()) << image.error().message;
    // the row of the dots, without the thumb
    const Agreement agreement =
        compare(*image, *expected, 6, [](std::int32_t x, std::int32_t y) {
          const bool thumb = x >= 134 && x < 178;
          return x >= 30 && x < 340 && y >= 66 && y < 74 && !thumb;
        });
    EXPECT_TRUE(agreement.at_least(97))
        << agreement.matching << " of " << agreement.compared;
  }
}

TEST(SliderTest, TheFocusRingLiesAroundTheThumb) {
  // What is tested: DrawSliderThumb() of a thumb of 18 x 14, focused,
  //   focused but disabled, and without the focus.
  // Success criteria: Focused, after the thumb (a capsule, rounded 7) a
  //   ring 3.5 wide around it in the focus color at half opacity, rounded
  //   10.5 outside; nothing of it disabled or without the focus.
  // Why it matters: macOS's focus ring lies 3.5 outside the slider's knob
  //   (desktop-fokus3-slider.*.png); a ring over the knob's edge made it
  //   look smaller.
  const auto look = maclook::create_mac_look();
  const auto recorded = [&look](ControlStateFlags flags) {
    gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 60, .y1 = 40});
    const gfx::Caps caps;
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = maclook::mac_palette(false),
                        .text = TextSystem::Default(),
                        .scale = 1};
    gfx::Rect thumb{.x0 = 20, .y0 = 13, .x1 = 38, .y1 = 27};
    look->DrawSliderThumb(context, thumb, {}, flags, BOrientation::Horizontal);
    return gfx::DumpText(*canvas.Finish());
  };
  const std::string focused = recorded(ControlState::Focused);

  EXPECT_NE(
      focused.find(
          "FillRing outer=[16.5 9.5 41.5 30.5] radii=(10.5 10.5 10.5 10.5) "
          "inner=[20 13 38 27] radii=(7 7 7 7)"),
      std::string::npos)
      << focused;
  EXPECT_NE(focused.find(" 0.5)"), std::string::npos) << focused;
  const std::string ring = "FillRing outer=[16.5 9.5 41.5 30.5]";
  EXPECT_EQ(recorded(ControlState::Focused | ControlState::Disabled).find(ring),
            std::string::npos);
  EXPECT_EQ(recorded({}).find(ring), std::string::npos);
}

TEST(SliderTest, MatchesItsSnapshot) {
  // What is tested: Horizontal sliders at 0, 0.5 and 1, one focused, one
  //   disabled, a vertical one, and progress bars at 0, a sliver, half and
  //   full, light and dark, rendered by Skia at scale 1 and 2 against
  //   SliderTest_Sliders.mac-liquid-glass.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference images show one slider and one progress
  //   bar; the snapshot pins the ends, the focus, the disabled and vertical
  //   slider and a fill narrower than the bar is high.
  const auto look = maclook::create_mac_look();
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 2 * 200, .y1 = 220});
  const gfx::Caps caps;
  for (int scheme = 0; scheme < 2; scheme++) {
    const Palette palette = maclook::mac_palette(scheme != 0);
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 1};
    const float left = static_cast<float>(scheme) * 200.0F;
    canvas.FillRect({.x0 = left, .y0 = 0, .x1 = left + 200, .y1 = 220},
                    {.color = palette.Get(BColorWhich::PanelBackground)});
    const gfx::Color track = look->SliderBarColor(palette, {});
    struct SliderRow {
      float value = 0;
      ControlStateFlags flags;
    };
    const auto sliders = std::to_array<SliderRow>(
        {{.value = 0, .flags = {}},
         {.value = 0.5F, .flags = {}},
         {.value = 1, .flags = {}},
         {.value = 0.3F, .flags = ControlState::Focused},
         {.value = 0.7F, .flags = ControlState::Disabled}});
    for (int row = 0; row < 5; row++) {
      const float y = 10 + (static_cast<float>(row) * 24.0F);
      const gfx::Rect bar{
          .x0 = left + 20, .y0 = y + 9, .x1 = left + 150, .y1 = y + 15};
      look->DrawSliderBar(context, bar, {}, track, track,
                          sliders.at(static_cast<std::size_t>(row)).value,
                          sliders.at(static_cast<std::size_t>(row)).flags,
                          BOrientation::Horizontal);
      const float x =
          bar.x0 +
          ((bar.x1 - bar.x0) * sliders.at(static_cast<std::size_t>(row)).value);
      gfx::Rect thumb{.x0 = x - 9, .y0 = y + 5, .x1 = x + 9, .y1 = y + 19};
      look->DrawSliderThumb(context, thumb, {},
                            sliders.at(static_cast<std::size_t>(row)).flags,
                            BOrientation::Horizontal);
    }
    look->DrawSliderBar(
        context, {.x0 = left + 172, .y0 = 20, .x1 = left + 178, .y1 = 120}, {},
        track, track, 0.25F, {}, BOrientation::Vertical);
    gfx::Rect vertical{.x0 = left + 168, .y0 = 86, .x1 = left + 182, .y1 = 104};
    look->DrawSliderThumb(context, vertical, {}, {}, BOrientation::Vertical);
    const auto positions = std::to_array<float>({0, 3, 0.5F, 1});
    for (int row = 0; row < 4; row++) {
      const float y = 136 + (static_cast<float>(row) * 20.0F);
      gfx::Rect rect{.x0 = left + 20, .y0 = y, .x1 = left + 180, .y1 = y + 12};
      const float end =
          row == 1 ? rect.x0 + positions.at(static_cast<std::size_t>(row))
                   : rect.x0 + ((rect.x1 - rect.x0) *
                                positions.at(static_cast<std::size_t>(row)));
      look->DrawStatusBar(context, rect, {},
                          palette.Get(BColorWhich::StatusBar), end);
    }
  }
  const gfx::DisplayListRef list = canvas.Finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::RenderToImage(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    EXPECT_IMAGE_SNAPSHOT(*image, "Sliders",
                          {.look = "mac-liquid-glass",
                           .backend = "skia",
                           .scale = scale,
                           .tolerance = test::Tolerance::AntiAliased()});
  }
}

}  // namespace
