// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The popup button (BMenuField) in the macOS style: DrawMenuFieldFrame() and
// DrawMenuFieldBackground(), as recorded drawing commands and rendered by
// Skia against the reference images of mac-reference/
// (docs/mac-look-measurements.md).

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>

#include <gtest/gtest.h>
#include <libngui/ControlLook.hpp>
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
#include <cstddef>
#include <cstdint>
#include <string>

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

TEST(PopUpTest, TheFrameHoldsTheFocusAndTheBackgroundTheArrow) {
  // What is tested: DrawMenuFieldFrame() normal and focused, and the
  //   rectangle it leaves; DrawMenuFieldBackground() with and without the
  //   popup marker, and the overload for a menu bar's fields (borders,
  //   no marker).
  // Success criteria: The frame draws nothing without the focus and a ring
  //   with it, and shrinks the rectangle by 3 on each side as the push
  //   button's; the background fills one rounded rectangle and, with the
  //   marker, strokes the two chevrons of the double arrow, without it none.
  // Why it matters: BMenuField draws the frame around its menu bar and the
  //   bar its background; the double arrow says that a click opens a list
  //   to choose from, which a bar without marker must not claim.
  const auto look = maclook::create_mac_look();
  const Palette palette = maclook::mac_palette(false);
  const gfx::Color base = palette.Get(BColorWhich::ControlBackground);
  const auto recorded = [&](auto draw) {
    gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 120, .y1 = 40});
    const gfx::Caps caps;
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 1};
    draw(context);
    return gfx::DumpText(*canvas.Finish());
  };

  gfx::Rect framed{.x0 = 0, .y0 = 0, .x1 = 100, .y1 = 28};
  const std::string plain_frame = recorded([&](DrawContext& context) {
    look->DrawMenuFieldFrame(context, framed, base, base, {});
  });
  const std::string focused_frame = recorded([&](DrawContext& context) {
    gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 100, .y1 = 28};
    look->DrawMenuFieldFrame(context, rect, base, base, ControlState::Focused);
  });
  const std::string marked = recorded([&](DrawContext& context) {
    gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 94, .y1 = 24};
    look->DrawMenuFieldBackground(context, rect, base, true, {});
  });
  const std::string unmarked = recorded([&](DrawContext& context) {
    gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 94, .y1 = 24};
    look->DrawMenuFieldBackground(context, rect, base, false, {});
  });
  const std::string bar_field = recorded([&](DrawContext& context) {
    gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 94, .y1 = 24};
    look->DrawMenuFieldBackground(context, rect, base, {}, kAllBorders);
  });

  EXPECT_EQ(count(plain_frame, "Fill"), 0) << plain_frame;
  EXPECT_EQ(count(focused_frame, "FillRing"), 1) << focused_frame;
  EXPECT_EQ(framed, (gfx::Rect{3, 3, 97, 25}));
  EXPECT_EQ(count(marked, "FillRRect"), 1) << marked;
  EXPECT_EQ(count(marked, "StrokePolyline"), 2) << marked;
  EXPECT_EQ(count(unmarked, "StrokePolyline"), 0) << unmarked;
  EXPECT_EQ(count(bar_field, "StrokePolyline"), 0) << bar_field;
}

TEST(PopUpTest, APullDownButtonHasOneChevron) {
  // What is tested: The three overloads of DrawButtonWithPopUpBackground()
  //   (a BButton with a menu), normal, as the default button and disabled;
  //   the overload with a radius per corner with two of them 0.
  // Success criteria: Each fills the push button's bezel (one rounded
  //   rectangle, 6 at the corners) and strokes one chevron pointing down,
  //   in the control text's color, white on the default button and at 30 %
  //   disabled (popup-disabled.*.2x.png); corners the caller makes square stay
  //   square.
  // Why it matters: macOS's pull-down button is a push button with one
  //   chevron; the double arrow belongs to the popup button, which shows
  //   its choice.
  const auto look = maclook::create_mac_look();
  const Palette palette = maclook::mac_palette(false);
  const gfx::Color base = palette.Get(BColorWhich::ControlBackground);
  const auto recorded = [&](auto draw) {
    gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 120, .y1 = 40});
    const gfx::Caps caps;
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 1};
    draw(context);
    return gfx::DumpText(*canvas.Finish());
  };
  const auto pull_down = [&](ControlStateFlags flags) {
    return recorded([&](DrawContext& context) {
      gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 94, .y1 = 24};
      look->DrawButtonWithPopUpBackground(
          context, rect, base, flags, kAllBorders, BOrientation::Horizontal);
    });
  };
  const std::string normal = pull_down({});
  const std::string default_button = pull_down(ControlState::DefaultButton);
  const std::string disabled = pull_down(ControlState::Disabled);
  const std::string radius = recorded([&](DrawContext& context) {
    gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 94, .y1 = 24};
    look->DrawButtonWithPopUpBackground(context, rect, 4, base, {}, kAllBorders,
                                        BOrientation::Horizontal);
  });
  const std::string corners = recorded([&](DrawContext& context) {
    gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 94, .y1 = 24};
    look->DrawButtonWithPopUpBackground(context, rect, 4, 0, 4, 0, base, {},
                                        kAllBorders, BOrientation::Horizontal);
  });

  EXPECT_EQ(count(normal, "FillRRect rrect=[0 0 94 24] radii=(6 6 6 6)"), 1)
      << normal;
  EXPECT_EQ(count(normal, "StrokePolyline"), 1) << normal;
  EXPECT_EQ(count(default_button, "closed=0 color=(1 1 1 1)"), 1)
      << default_button;
  EXPECT_EQ(count(disabled, " 0.3)"), 1) << disabled;
  EXPECT_EQ(count(radius, "radii=(6 6 6 6)"), 1) << radius;
  EXPECT_EQ(count(corners, "radii=(6 0 0 6)"), 1) << corners;
}

TEST(PopUpTest, MatchesTheReferenceImages) {
  // What is tested: The popup button's bezel with the double arrow,
  //   enabled and disabled, light and dark, rendered by Skia at scale 2 in
  //   the size and place of the reference images of macOS 26
  //   (mac-reference/popup{,-disabled}.{light,dark}.2x.png: 94 x 24 at
  //   (12, 12)), compared pixel by pixel around the bezel except the label
  //   ("First", drawn by the menu field's item, not the look).
  // Success criteria: At least 97 % of the compared pixels are within 6 of
  //   the reference in every component. Measured: 98.4 % light and dark,
  //   disabled 98.7 %;
  //   the rest are the anti-aliased edges of the chevrons, which macOS draws
  //   as a glyph, and of the corners.
  // Why it matters: The reference images are what the look imitates; this
  //   ties the bezel's color and radius and the arrow's place, size and
  //   color to them.
  const auto look = maclook::create_mac_look();
  for (const bool disabled : {false, true}) {
    for (const bool dark : {false, true}) {
      const std::string file =
          std::string(disabled ? "popup-disabled" : "popup") +
          (dark ? ".dark" : ".light") + ".2x.png";
      SCOPED_TRACE(file);
      const auto expected = read_reference(file);
      ASSERT_TRUE(expected.has_value()) << expected.error().message;
      const Palette palette = maclook::mac_palette(dark);
      gfx::Canvas canvas({.x0 = 0,
                          .y0 = 0,
                          .x1 = to_points(expected->Width()),
                          .y1 = to_points(expected->Height())});
      const gfx::Caps caps;
      DrawContext context{.canvas = canvas,
                          .caps = caps,
                          .palette = palette,
                          .text = TextSystem::Default(),
                          .scale = 2};
      gfx::Rect rect{.x0 = 12, .y0 = 12, .x1 = 106, .y1 = 36};
      look->DrawMenuFieldBackground(
          context, rect, palette.Get(BColorWhich::ControlBackground), true,
          disabled ? ControlStateFlags{ControlState::Disabled}
                   : ControlStateFlags{});
      gfx::SkiaBackend backend;
      const auto image = test::RenderToImage(backend, *canvas.Finish(), 2,
                                             background_of(*expected));
      ASSERT_TRUE(image.has_value()) << image.error().message;

      // the bezel and 2 points around it, without the label
      const Agreement agreement =
          compare(*image, *expected, 6, [](std::int32_t x, std::int32_t y) {
            const bool label = x >= 40 && x < 112;
            return x >= 20 && x < 216 && y >= 20 && y < 76 && !label;
          });
      EXPECT_TRUE(agreement.at_least(97))
          << agreement.matching << " of " << agreement.compared;
    }
  }
}

TEST(PopUpTest, MatchesItsSnapshot) {
  // What is tested: Popup buttons - normal, focused, disabled, and a menu
  //   field without marker - light and dark, frame and background as
  //   BMenuField draws them, rendered by Skia at scale 1 and 2 against
  //   PopUpTest_PopUps.mac-liquid-glass.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference images show one popup button; the
  //   snapshot pins the focus ring, the disabled arrow and the field
  //   without marker.
  const auto look = maclook::create_mac_look();
  struct PopUpRow {
    ControlStateFlags flags;
    bool marker = false;
  };
  const auto states = std::to_array<PopUpRow>(
      {{.flags = {}, .marker = true},
       {.flags = ControlState::Focused, .marker = true},
       {.flags = ControlState::Disabled, .marker = true},
       {.flags = {}, .marker = false}});
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 2 * 130, .y1 = 4 * 36});
  const gfx::Caps caps;
  for (int scheme = 0; scheme < 2; scheme++) {
    const Palette palette = maclook::mac_palette(scheme != 0);
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 1};
    const float left = static_cast<float>(scheme) * 130.0F;
    const gfx::Color base = palette.Get(BColorWhich::ControlBackground);
    canvas.FillRect({.x0 = left, .y0 = 0, .x1 = left + 130, .y1 = 4 * 36},
                    {.color = palette.Get(BColorWhich::PanelBackground)});
    for (int row = 0; row < 4; row++) {
      const float top = static_cast<float>(row) * 36.0F;
      gfx::Rect rect{
          .x0 = left + 16, .y0 = top + 4, .x1 = left + 114, .y1 = top + 32};
      look->DrawMenuFieldFrame(context, rect, base, base,
                               states.at(static_cast<std::size_t>(row)).flags);
      look->DrawMenuFieldBackground(
          context, rect, base, states.at(static_cast<std::size_t>(row)).marker,
          states.at(static_cast<std::size_t>(row)).flags);
    }
  }
  const gfx::DisplayListRef list = canvas.Finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::RenderToImage(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    EXPECT_IMAGE_SNAPSHOT(*image, "PopUps",
                          {.look = "mac-liquid-glass",
                           .backend = "skia",
                           .scale = scale,
                           .tolerance = test::Tolerance::AntiAliased()});
  }
}

}  // namespace
