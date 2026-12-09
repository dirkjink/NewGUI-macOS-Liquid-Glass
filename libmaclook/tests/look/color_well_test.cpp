// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The color well (NewGUI specification 18.19): ColorWellSize() and
// DrawColorWell() in macOS's three styles, rendered by Skia against the
// reference images of mac-reference/ (docs/mac-look-measurements.md section 6),
// and BColorWell in a window in the macOS look.

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>

#include <gtest/gtest.h>
#include <libngui/ColorWell.hpp>
#include <libngui/ControlLook.hpp>
#include <libngui/Error.hpp>
#include <libngui/LookRegistry.hpp>
#include <libngui/Palette.hpp>
#include <libngui/TextSystem.hpp>
#include <libngui/View.hpp>
#include <libngui/Window.hpp>
#include <libngui/gfx/Backend.hpp>
#include <libngui/gfx/Canvas.hpp>
#include <libngui/gfx/Color.hpp>
#include <libngui/gfx/DisplayList.hpp>
#include <libngui/gfx/Dump.hpp>
#include <libngui/gfx/Size.hpp>
#include <libngui/gfx/SkiaBackend.hpp>
#include <libngui/test/GTest.hpp>
#include <libngui/test/Image.hpp>
#include <libngui/test/ImageCompare.hpp>
#include <libngui/test/Render.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <memory>
#include <string>
#include <utility>

namespace {

using namespace ngui;
using namespace maclook_test;

// What DrawColorWell() draws of a red well in \a style at (12, 12) with the
// look's size, on \a background, with the macOS palette (\a dark or not),
// rendered by Skia at scale 2 on a canvas of \a width x 48 points.
std::expected<test::Image, Error> rendered_well(ColorWellStyle style, bool dark,
                                                float width,
                                                const gfx::Color& background,
                                                ControlStateFlags flags = {}) {
  const auto look = maclook::create_mac_look();
  const Palette palette = maclook::mac_palette(dark);
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = width, .y1 = 48});
  const gfx::Caps caps;
  DrawContext context{.canvas = canvas,
                      .caps = caps,
                      .palette = palette,
                      .text = TextSystem::Default(),
                      .scale = 2};
  const gfx::Size size = look->ColorWellSize(TextSystem::Default(), style);
  look->DrawColorWell(
      context, {.x0 = 12, .y0 = 12, .x1 = 12 + size.w, .y1 = 12 + size.h},
      background, {.r = 1, .g = 0, .b = 0, .a = 1}, style, flags);
  gfx::SkiaBackend backend;
  return test::RenderToImage(backend, *canvas.Finish(), 2, background);
}

// What DrawColorWell() records of a red well in \a style with \a flags, light.
std::string recorded_well(ColorWellStyle style, ControlStateFlags flags) {
  const auto look = maclook::create_mac_look();
  const Palette palette = maclook::mac_palette(false);
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 100, .y1 = 40});
  const gfx::Caps caps;
  DrawContext context{.canvas = canvas,
                      .caps = caps,
                      .palette = palette,
                      .text = TextSystem::Default(),
                      .scale = 1};
  const gfx::Size size = look->ColorWellSize(TextSystem::Default(), style);
  look->DrawColorWell(context, {.x0 = 0, .y0 = 0, .x1 = size.w, .y1 = size.h},
                      {.r = 1, .g = 1, .b = 1, .a = 1},
                      {.r = 1, .g = 0, .b = 0, .a = 1}, style, flags);
  return gfx::DumpText(*canvas.Finish());
}

// How a display list dump writes the opaque color \a rgb ("color=(...)").
std::string dumped_color(std::uint32_t rgb) {
  const gfx::Color color = gfx::Color::FromRgba8(
      static_cast<std::uint8_t>(rgb >> 16), static_cast<std::uint8_t>(rgb >> 8),
      static_cast<std::uint8_t>(rgb), 255);
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 1, .y1 = 1});
  canvas.FillRect({.x0 = 0, .y0 = 0, .x1 = 1, .y1 = 1}, {.color = color});
  const std::string dump = gfx::DumpText(*canvas.Finish());
  const std::size_t at = dump.find("color=");
  return dump.substr(at, dump.find(')', at) + 1 - at);
}

TEST(ColorWellTest, TheStylesMatchTheReferenceImages) {
  // What is tested: A red color well in each style (Default, Minimal,
  //   Expanded), light and dark, at (12, 12) with the look's size,
  //   rendered by Skia at scale 2, against
  //   mac-reference/colorwell-<style>.<scheme>.2x.png (NSColorWell, sRGB,
  //   cacheDisplay); the expanded style's color wheel compared on its own.
  // Success criteria: Default and Minimal are 48 x 24, Expanded 72 x 24.
  //   Outside the wheel at least 97 % of the pixels are within 8 of the
  //   reference in every component; in the wheel's square at least 85 %
  //   within 48. Measured: outside the wheel 99.0 / 99.1 % (Default),
  //   97.6 / 97.7 % (Minimal, the rest at the capsule's edge), 98.9 / 99.0 %
  //   (Expanded), light / dark; the wheel 93.3 / 90.8 %, with the hue
  //   spread evenly over the angle only 73 / 71 % (macOS gives yellow and
  //   green less of the circle).
  // Why it matters: macOS's three styles differ in shape (a capsule with a
  //   ring, a bare capsule, a rounded swatch with a button and a color
  //   wheel); the reference images are the only source of their sizes,
  //   colors and the wheel (docs/mac-look-measurements.md section 6).
  struct Case {
    ColorWellStyle style{};
    const char* file = nullptr;
    float width = 0;
  };
  const auto look = maclook::create_mac_look();
  EXPECT_EQ(look->ColorWellSize(TextSystem::Default(), ColorWellStyle::Default),
            (gfx::Size{48, 24}));
  EXPECT_EQ(look->ColorWellSize(TextSystem::Default(), ColorWellStyle::Minimal),
            (gfx::Size{48, 24}));
  EXPECT_EQ(
      look->ColorWellSize(TextSystem::Default(), ColorWellStyle::Expanded),
      (gfx::Size{72, 24}));
  for (const Case& example : {Case{.style = ColorWellStyle::Default,
                                   .file = "colorwell-default",
                                   .width = 72},
                              Case{.style = ColorWellStyle::Minimal,
                                   .file = "colorwell-minimal",
                                   .width = 72},
                              Case{.style = ColorWellStyle::Expanded,
                                   .file = "colorwell-expanded",
                                   .width = 96}}) {
    for (const bool dark : {false, true}) {
      const std::string file =
          std::string(example.file) + (dark ? ".dark" : ".light") + ".2x.png";
      SCOPED_TRACE(file);
      const auto expected = read_reference(file);
      ASSERT_TRUE(expected.has_value()) << expected.error().message;
      const auto image = rendered_well(example.style, dark, example.width,
                                       background_of(*expected));
      ASSERT_TRUE(image.has_value()) << image.error().message;
      // the wheel: 8 points around (72, 24)
      const auto in_wheel = [](std::int32_t x, std::int32_t y) {
        return x >= 128 && x < 160 && y >= 32 && y < 64;
      };
      const bool expanded = example.style == ColorWellStyle::Expanded;
      const Agreement outside =
          compare(*image, *expected, 8, [&](std::int32_t x, std::int32_t y) {
            return !expanded || !in_wheel(x, y);
          });
      EXPECT_TRUE(outside.at_least(97))
          << outside.matching << " of " << outside.compared;
      if (expanded) {
        const Agreement wheel = compare(*image, *expected, 48, in_wheel);
        EXPECT_TRUE(wheel.at_least(85))
            << wheel.matching << " of " << wheel.compared;
      }
    }
  }
}

TEST(ColorWellTest, TheStatesMatchTheReferenceImages) {
  // What is tested: A red color well in each style, disabled and with its
  //   picker open (Activated), light and dark, at (12, 12) with the look's
  //   size, rendered by Skia at scale 2, against
  //   mac-reference/colorwell-<style>-<disabled|active>.<scheme>.2x.png
  //   (NSColorWell disabled, and activated with activate(true)); the
  //   expanded style's color wheel compared on its own.
  // Success criteria: As the released wells: outside the wheel at least
  //   97 % of the pixels within 8 of the reference, in the wheel's square at
  //   least 85 % within 48. Measured, light / dark: disabled 99.4 / 99.6 %
  //   (Default), 98.1 / 99.2 % (Minimal), 99.4 / 99.4 % (Expanded, the wheel
  //   96.4 / 98.4 %); open 97.9 / 97.9 %, 97.6 / 97.7 %, 98.7 / 98.8 % (the
  //   wheel 93.2 / 91.0 %). The open default ring is the check box's accent
  //   #0077F9 (recorded, light), not the default button's #007AFF, which
  //   is within the tolerance.
  // Why it matters: macOS dims a disabled well to half opacity, rings an
  //   open default well in the check box's accent, darkens (light) or
  //   lightens (dark) an open expanded well's button and leaves an open
  //   minimal well as it is; the look drew these by estimate before.
  struct Case {
    ColorWellStyle style{};
    const char* file = nullptr;
    float width = 0;
    ControlStateFlags flags;
  };
  for (const Case& example : {Case{.style = ColorWellStyle::Default,
                                   .file = "colorwell-default-disabled",
                                   .width = 72,
                                   .flags = ControlState::Disabled},
                              Case{.style = ColorWellStyle::Minimal,
                                   .file = "colorwell-minimal-disabled",
                                   .width = 72,
                                   .flags = ControlState::Disabled},
                              Case{.style = ColorWellStyle::Expanded,
                                   .file = "colorwell-expanded-disabled",
                                   .width = 96,
                                   .flags = ControlState::Disabled},
                              Case{.style = ColorWellStyle::Default,
                                   .file = "colorwell-default-active",
                                   .width = 72,
                                   .flags = ControlState::Activated},
                              Case{.style = ColorWellStyle::Minimal,
                                   .file = "colorwell-minimal-active",
                                   .width = 72,
                                   .flags = ControlState::Activated},
                              Case{.style = ColorWellStyle::Expanded,
                                   .file = "colorwell-expanded-active",
                                   .width = 96,
                                   .flags = ControlState::Activated}}) {
    for (const bool dark : {false, true}) {
      const std::string file =
          std::string(example.file) + (dark ? ".dark" : ".light") + ".2x.png";
      SCOPED_TRACE(file);
      const auto expected = read_reference(file);
      ASSERT_TRUE(expected.has_value()) << expected.error().message;
      const auto image = rendered_well(example.style, dark, example.width,
                                       background_of(*expected), example.flags);
      ASSERT_TRUE(image.has_value()) << image.error().message;
      const auto in_wheel = [](std::int32_t x, std::int32_t y) {
        return x >= 128 && x < 160 && y >= 32 && y < 64;
      };
      const bool expanded = example.style == ColorWellStyle::Expanded;
      const Agreement outside =
          compare(*image, *expected, 8, [&](std::int32_t x, std::int32_t y) {
            return !expanded || !in_wheel(x, y);
          });
      EXPECT_TRUE(outside.at_least(97))
          << outside.matching << " of " << outside.compared;
      if (expanded) {
        const Agreement wheel = compare(*image, *expected, 48, in_wheel);
        EXPECT_TRUE(wheel.at_least(85))
            << wheel.matching << " of " << wheel.compared;
      }
    }
  }
  const std::string open =
      recorded_well(ColorWellStyle::Default, ControlState::Activated);
  EXPECT_NE(open.find(dumped_color(0x0077F9)), std::string::npos) << open;
}

TEST(ColorWellTest, PressedAndFocusedChangeTheRingAndTheButton) {
  // What is tested: DrawColorWell() of a red well, light, in the default
  //   style released, pressed (Clicked) and focused; in the expanded style
  //   released and pressed; in the minimal style focused.
  // Success criteria: The default style's ring is #E6E6E6 released, the
  //   pressed button's #D4D4D4 pressed, the check box's accent #0077F9
  //   focused (as macOS's on the desktop, desktop-fokus3-farbfeld.*.png).
  //   The expanded style's button is #EBEBEB, pressed #D4D4D4. The minimal
  //   style focused differs from released.
  // Why it matters: The well shows that it is pressed and that it has the
  //   focus; macOS's reference images have neither (a press holds the
  //   mouse, cacheDisplay draws no focus ring), so the look takes the
  //   pressed button's color and, focused, the ring macOS shows on the
  //   desktop.
  const auto has = [](const std::string& dump, const char* color) {
    return dump.find(color) != std::string::npos;
  };
  const std::string released = recorded_well(ColorWellStyle::Default, {});
  const std::string pressed =
      recorded_well(ColorWellStyle::Default, ControlState::Clicked);
  const std::string focused =
      recorded_well(ColorWellStyle::Default, ControlState::Focused);
  const std::string expanded = recorded_well(ColorWellStyle::Expanded, {});
  const std::string expanded_pressed =
      recorded_well(ColorWellStyle::Expanded, ControlState::Clicked);
  const std::string minimal = recorded_well(ColorWellStyle::Minimal, {});
  const std::string minimal_focused =
      recorded_well(ColorWellStyle::Minimal, ControlState::Focused);

  const std::string ring = dumped_color(0xE6E6E6);
  const std::string pressed_button = dumped_color(0xD4D4D4);
  EXPECT_TRUE(has(released, ring.c_str())) << released;
  EXPECT_TRUE(has(pressed, pressed_button.c_str())) << pressed;
  EXPECT_FALSE(has(focused, ring.c_str())) << focused;
  EXPECT_TRUE(has(focused, dumped_color(0x0077F9).c_str())) << focused;
  EXPECT_NE(focused, released);
  EXPECT_TRUE(has(expanded, dumped_color(0xEBEBEB).c_str())) << expanded;
  EXPECT_TRUE(has(expanded_pressed, pressed_button.c_str()))
      << expanded_pressed;
  EXPECT_NE(minimal_focused, minimal);
}

TEST(ColorWellTest, MatchesItsSnapshot) {
  // What is tested: In a window in the macOS look, light and dark side by
  //   side: color wells for a layout in each style, at their preferred
  //   size, in the colors #3366CC, #FF9500 and #34C759; the default one
  //   again with its picker open; rendered by Skia at scale 1 and 2
  //   against ColorWellTest_Wells.mac-liquid-glass.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance; each well
  //   is the look's size.
  // Why it matters: The snapshot pins the wells as the macOS look draws
  //   them through NewGUI's BColorWell.
  static const bool registered =
      maclook::register_mac_look(LookRegistry::Default());
  (void)registered;
  BWindow window({.x0 = 0, .y0 = 0, .x1 = 400, .y1 = 80}, "wells");
  ASSERT_TRUE(window.SetControlLook(maclook::mac_look_id).has_value());
  const gfx::Caps caps;
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 400, .y1 = 80});
  const auto styles = std::to_array<ColorWellStyle>({ColorWellStyle::Default,
                                                     ColorWellStyle::Minimal,
                                                     ColorWellStyle::Expanded});
  const auto colors =
      std::to_array<gfx::Color>({gfx::Color::FromRgba8(0x33, 0x66, 0xCC, 255),
                                 gfx::Color::FromRgba8(0xFF, 0x95, 0x00, 255),
                                 gfx::Color::FromRgba8(0x34, 0xC7, 0x59, 255)});
  for (int scheme = 0; scheme < 2; scheme++) {
    const Palette palette = maclook::mac_palette(scheme != 0);
    const float left = static_cast<float>(scheme) * 200.0F;
    canvas.FillRect({.x0 = left, .y0 = 0, .x1 = left + 200, .y1 = 80},
                    {.color = palette.Get(BColorWhich::PanelBackground)});
    const DrawEnvironment environment{.caps = caps,
                                      .palette = palette,
                                      .text = TextSystem::Default(),
                                      .scale = 1};
    for (int index = 0; index < 4; index++) {
      auto made = std::make_unique<BColorWell>(
          "well", nullptr, styles.at(static_cast<std::size_t>(index % 3)));
      made->SetColor(colors.at(static_cast<std::size_t>(index % 3)));
      auto* well = dynamic_cast<BColorWell*>(window.AddChild(std::move(made)));
      const gfx::Size size = well->PreferredSize();
      EXPECT_EQ(size, (gfx::Size{index % 3 == 2 ? 72.0F : 48.0F, 24}));
      const float x = left + 10 + (static_cast<float>(index % 2) * 90);
      // NOLINTNEXTLINE(bugprone-integer-division): the whole row
      const float y = 10 + (static_cast<float>(index / 2) * 34);
      well->MoveTo({.x = x, .y = y});
      well->ResizeTo(size.w, size.h);
      if (index == 3) {
        well->SetStyle(ColorWellStyle::Default);
        well->OpenPicker();
      }
      canvas.DrawList(well->RecordTree(environment), {.x = x, .y = y});
      well->ClosePicker();
      (void)window.RemoveChild(well);
    }
  }
  const gfx::DisplayListRef list = canvas.Finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::RenderToImage(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    EXPECT_IMAGE_SNAPSHOT(*image, "Wells",
                          {.look = "mac-liquid-glass",
                           .backend = "skia",
                           .scale = scale,
                           .tolerance = test::Tolerance::AntiAliased()});
  }
}

}  // namespace
