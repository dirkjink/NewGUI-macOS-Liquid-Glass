// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The controls of the macOS look in the system's accent color: the default
// button, the check box and radio button on, pressed and disabled, and the
// keyboard focus take their colors from the palette (mac_palette() with an
// accent), rendered by Skia.

#include <libmaclook/mac_look.hpp>

#include <gtest/gtest.h>
#include <libngui/gfx/canvas.hpp>
#include <libngui/gfx/color.hpp>
#include <libngui/gfx/extension/backend.hpp>
#include <libngui/gfx/rect.hpp>
#include <libngui/gfx/skia_backend.hpp>
#include <libngui/look/control_look.hpp>
#include <libngui/look/palette.hpp>
#include <libngui/test/image.hpp>
#include <libngui/test/render.hpp>
#include <libngui/text/text_system.hpp>

#include <cstdlib>
#include <functional>

namespace {

using namespace ngui;

// macOS's green accent
const gfx::Color green_accent = gfx::Color::from_rgba8(52, 199, 89, 255);

// The pixel at \a x, \a y (points) of what \a draw draws on a white canvas of
// 40 x 40 with the light macOS palette in the green accent, rendered by Skia
// at scale 1.
test::Rgba8 pixel_of(const std::function<void(const look::ControlLook&,
                                              look::DrawContext&)>& draw,
                     int x, int y) {
  const auto look = maclook::create_mac_look();
  const look::Palette palette = maclook::mac_palette(false, green_accent);
  gfx::Canvas canvas({0, 0, 40, 40});
  const gfx::extension::Caps caps;
  look::DrawContext context{.canvas = canvas,
                            .caps = caps,
                            .palette = palette,
                            .text = text::TextSystem::get_default(),
                            .scale = 1};
  draw(*look, context);
  gfx::SkiaBackend backend;
  const auto image = test::render_to_image(backend, *canvas.finish(), 1);
  if (!image.has_value()) {
    return {};
  }
  return image->at(x, y);
}

// Whether \a pixel is \a red, \a green, \a blue within 2.
bool near(test::Rgba8 pixel, int red, int green, int blue) {
  return std::abs(pixel.r - red) <= 2 && std::abs(pixel.g - green) <= 2 &&
         std::abs(pixel.b - blue) <= 2;
}

TEST(AccentTest, TheControlsTakeTheSystemsAccentColor) {
  // What is tested: With the light macOS palette in the green accent
  //   (52, 199, 89): a default button, normal and pressed; a check box on,
  //   pressed and disabled; a radio button on; a focused push button.
  // Success criteria: The default button and the check box and radio
  //   button on are green; pressed they are green darkened by 10 %
  //   (47, 179, 80); the check box on and disabled is green at 44 % over the
  //   white window (165, 230, 182); the focus ring is green at half
  //   opacity over white (154, 227, 172).
  // Why it matters: macOS draws these controls in the accent color the
  //   user chose; NewGUI hands it to the look through the palette while the
  //   application follows the system (specification 18.10). Before, the
  //   look drew them in macOS's fixed blue whatever the accent.
  const gfx::Color base =
      maclook::mac_palette(false).get(look::ColorRole::control_background);
  const auto button = [&base](look::ControlStateFlags flags) {
    return [base, flags](const look::ControlLook& look,
                         look::DrawContext& context) {
      gfx::Rect rect{0, 0, 40, 24};
      look.draw_button_frame(context, rect, base, base, flags);
      look.draw_button_background(context, rect, base, flags);
    };
  };
  const auto check_box = [&base](look::ControlStateFlags flags) {
    return [base, flags](const look::ControlLook& look,
                         look::DrawContext& context) {
      gfx::Rect rect{0, 0, 16, 16};
      look.draw_check_box(context, rect, base, flags);
    };
  };
  const auto radio_button = [&base](const look::ControlLook& look,
                                    look::DrawContext& context) {
    gfx::Rect rect{0, 0, 16, 16};
    look.draw_radio_button(context, rect, base, look::ControlState::activated);
  };

  // the default button in its middle; the boxes beside the mark (x 3,
  // y 3); the radio button at its edge (x 8, y 2); the focus ring in the
  // frame's 2 points (x 20, y 1)
  const test::Rgba8 default_button =
      pixel_of(button(look::ControlState::default_button), 20, 12);
  const test::Rgba8 default_pressed = pixel_of(
      button(look::ControlState::default_button | look::ControlState::clicked),
      20, 12);
  const test::Rgba8 on =
      pixel_of(check_box(look::ControlState::activated), 3, 3);
  const test::Rgba8 on_pressed = pixel_of(
      check_box(look::ControlState::activated | look::ControlState::clicked), 3,
      3);
  const test::Rgba8 on_disabled = pixel_of(
      check_box(look::ControlState::activated | look::ControlState::disabled),
      3, 3);
  const test::Rgba8 radio = pixel_of(radio_button, 8, 2);
  const test::Rgba8 focus =
      pixel_of(button(look::ControlState::focused), 20, 1);

  EXPECT_TRUE(near(default_button, 52, 199, 89));
  EXPECT_TRUE(near(default_pressed, 47, 179, 80));
  EXPECT_TRUE(near(on, 52, 199, 89));
  EXPECT_TRUE(near(on_pressed, 47, 179, 80));
  EXPECT_TRUE(near(on_disabled, 165, 230, 182));
  EXPECT_TRUE(near(radio, 52, 199, 89));
  EXPECT_TRUE(near(focus, 154, 227, 172));
}

}  // namespace
