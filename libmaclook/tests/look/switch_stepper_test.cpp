// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The switch, the stepper and macOS's sizes of check boxes, radio buttons
// and the slider's thumb (NewGUI specification 18.14): switch_size(),
// draw_switch(), has_stepper(), draw_stepper_button(), control_height() and
// slider_thumb_size(), rendered by Skia against the reference images of
// mac-reference/ (docs/mac-look-measurements.md).

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>
#include <support/scheme_half.hpp>

#include <gtest/gtest.h>
#include <libngui/error.hpp>
#include <libngui/gfx/canvas.hpp>
#include <libngui/gfx/display_list.hpp>
#include <libngui/gfx/extension/backend.hpp>
#include <libngui/gfx/rect.hpp>
#include <libngui/gfx/size.hpp>
#include <libngui/gfx/skia_backend.hpp>
#include <libngui/interface_defs.hpp>
#include <libngui/look/control_look.hpp>
#include <libngui/look/palette.hpp>
#include <libngui/test/gtest.hpp>
#include <libngui/test/image.hpp>
#include <libngui/test/image_compare.hpp>
#include <libngui/test/render.hpp>
#include <libngui/text/text_system.hpp>

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string>

namespace {

using namespace ngui;
using namespace maclook_test;

TEST(SwitchStepperTest, TheSizesAreMacOSs) {
  // What is tested: switch_size(), control_height() of check boxes and radio
  //   buttons, slider_thumb_size() lying and upright, and has_stepper(), at the
  //   plain font's size.
  // Success criteria: The switch is macOS's 54 x 24 at 13 points, the
  //   boxes 16, the thumb 20 x 16 (16 x 20 upright), each scaled by the
  //   font's size / 13 and rounded; the look has a stepper.
  // Why it matters: macOS sizes these controls by its system font; NewGUI
  //   would derive them from the font's ascent (boxes) or fix them (thumb).
  const auto look = maclook::create_mac_look();
  const text::TextSystem& text = text::TextSystem::get_default();
  const float scale = text.font_size(text::FontRole::plain) / 13;
  const auto scaled = [scale](float value) {
    return std::round(value * scale);
  };

  EXPECT_EQ(look->switch_size(text), (gfx::Size{scaled(54), scaled(24)}));
  EXPECT_EQ(look->control_height(look::ControlKind::check_box, text),
            scaled(16));
  EXPECT_EQ(look->control_height(look::ControlKind::radio_button, text),
            scaled(16));
  EXPECT_EQ(look->slider_thumb_size(text, layout::Orientation::horizontal),
            (gfx::Size{scaled(20), scaled(16)}));
  EXPECT_EQ(look->slider_thumb_size(text, layout::Orientation::vertical),
            (gfx::Size{scaled(16), scaled(20)}));
  EXPECT_TRUE(look->has_stepper());
}

// What \a draw draws on a canvas of the reference's size in points, with the
// macOS palette, rendered by Skia at scale 2 on the reference's background.
template <typename Draw>
std::expected<test::Image, Error> rendered(const test::Image& reference,
                                           const look::Palette& palette,
                                           Draw draw) {
  const auto look = maclook::create_mac_look();
  gfx::Canvas canvas(
      {0, 0, to_points(reference.width()), to_points(reference.height())});
  const gfx::extension::Caps caps;
  look::DrawContext context{.canvas = canvas,
                            .caps = caps,
                            .palette = palette,
                            .text = text::TextSystem::get_default(),
                            .scale = 2};
  draw(*look, context);
  gfx::SkiaBackend backend;
  return test::render_to_image(backend, *canvas.finish(), 2,
                               background_of(reference));
}

TEST(SwitchStepperTest, MatchesTheReferenceImages) {
  // What is tested: The switch on (mac-reference/switch-on.*.2x.png: 54 x 24
  //   at (12, 12)) and the stepper (mac-reference/stepper.*.2x.png: 20 x 26
  //   at (12, 12), its halves meeting at y = 25), light and dark, rendered
  //   by Skia at scale 2, compared pixel by pixel in the control and 2
  //   points around it.
  // Success criteria: At least 92 % (switch) and 90 % (stepper) of the
  //   compared pixels are within 6 of the reference in every component.
  //   Measured: switch 94.7 % light and 93.6 % dark; stepper 91.5 % light
  //   and 91.7 % dark. The rest are the knob's soft shadow, which macOS
  //   blurs and the look draws as two rings, the ends of the capsules, and
  //   the stepper's chevrons, which macOS draws as glyphs.
  // Why it matters: The reference images are what the look imitates; this
  //   ties the switch's track and knob and the stepper's halves, line and
  //   chevrons to them.
  for (const bool dark : {false, true}) {
    const look::Palette palette = maclook::mac_palette(dark);
    const std::string scheme = dark ? ".dark" : ".light";
    {
      SCOPED_TRACE("switch-on" + scheme);
      const auto expected = read_reference("switch-on" + scheme + ".2x.png");
      ASSERT_TRUE(expected.has_value()) << expected.error().message;
      const auto image = rendered(
          *expected, palette,
          [](const look::ControlLook& look, look::DrawContext& context) {
            gfx::Rect rect{12, 12, 66, 36};
            look.draw_switch(context, rect, {}, look::ControlState::activated);
          });
      ASSERT_TRUE(image.has_value()) << image.error().message;
      const Agreement agreement =
          compare(*image, *expected, 6, [](std::int32_t x, std::int32_t y) {
            return x >= 20 && x < 136 && y >= 20 && y < 76;
          });
      EXPECT_TRUE(agreement.at_least(92))
          << agreement.matching << " of " << agreement.compared;
    }
    {
      SCOPED_TRACE("stepper" + scheme);
      const auto expected = read_reference("stepper" + scheme + ".2x.png");
      ASSERT_TRUE(expected.has_value()) << expected.error().message;
      const auto image = rendered(
          *expected, palette,
          [](const look::ControlLook& look, look::DrawContext& context) {
            gfx::Rect up{12, 12, 32, 25};
            gfx::Rect down{12, 25, 32, 38};
            look.draw_stepper_button(context, up, {}, {},
                                     look::ArrowDirection::up);
            look.draw_stepper_button(context, down, {}, {},
                                     look::ArrowDirection::down);
          });
      ASSERT_TRUE(image.has_value()) << image.error().message;
      const Agreement agreement =
          compare(*image, *expected, 6, [](std::int32_t x, std::int32_t y) {
            return x >= 20 && x < 68 && y >= 20 && y < 80;
          });
      EXPECT_TRUE(agreement.at_least(90))
          << agreement.matching << " of " << agreement.compared;
    }
  }
}

// A reference image of mac-reference/ for a state of the switch or the
// stepper, what the look draws for it, and which pixels to compare.
struct State {
  const char* name = nullptr;
  bool stepper = false;
  look::ControlStateFlags flags;
  // the stepper: which half is pressed (the other one is not)
  bool up_pressed = false;
  // the switch pressed: macOS's image lacks the knob, so only the track
  // beyond it is compared, the end away from the knob
  bool track_only = false;
};

// Draws \a state as its reference image shows it: the switch 54 x 24, the
// stepper 20 x 26, at (12, 12).
void draw_state(const State& state, const look::ControlLook& look,
                look::DrawContext& context) {
  if (!state.stepper) {
    gfx::Rect rect{12, 12, 66, 36};
    look.draw_switch(context, rect, {}, state.flags);
    return;
  }
  const bool pressed = state.flags.has(look::ControlState::activated);
  const look::ControlStateFlags rest =
      state.flags & ~look::ControlStateFlags(look::ControlState::activated);
  gfx::Rect up{12, 12, 32, 25};
  gfx::Rect down{12, 25, 32, 38};
  look.draw_stepper_button(context, up, {},
                           pressed && state.up_pressed ? state.flags : rest,
                           look::ArrowDirection::up);
  look.draw_stepper_button(context, down, {},
                           pressed && !state.up_pressed ? state.flags : rest,
                           look::ArrowDirection::down);
}

// Whether the pixel (\a x, \a y) of the 2x image of \a state is compared:
// the control and 2 points around it; of the pressed switch only the end of
// the track beyond the knob and its shadow, 2 pt in from the capsule's
// rounding.
bool is_compared(const State& state, std::int32_t x, std::int32_t y) {
  if (state.stepper) {
    return x >= 20 && x < 68 && y >= 20 && y < 80;
  }
  if (state.track_only) {
    const bool on = state.flags.has(look::ControlState::activated);
    return y >= 32 && y < 64 && (on ? x >= 36 && x < 58 : x >= 98 && x < 120);
  }
  return x >= 20 && x < 136 && y >= 20 && y < 76;
}

// The share of the compared pixels of \a state that must match, in percent.
int required_percent(const State& state) {
  if (state.stepper) {
    return 90;
  }
  return state.track_only ? 99 : 95;
}

TEST(SwitchStepperTest, TheOtherStatesMatchTheReferenceImages) {
  // What is tested: The switch off, disabled on and off, pressed on and off
  //   (mac-reference/switch-*.2x.png: 54 x 24 at (12, 12)), and the stepper
  //   with its upper or lower half pressed and disabled
  //   (mac-reference/stepper-*.2x.png: 20 x 26 at (12, 12)), light and
  //   dark, rendered by Skia at scale 2, compared pixel by pixel in the
  //   control and 2 points around it; of the pressed switch only the end
  //   of the track away from the knob, which macOS draws on a layer of its
  //   own that the images lack.
  // Success criteria: Of the compared pixels within 6 of the reference in
  //   every component at least 95 % (switch), 99 % (the pressed switch's
  //   track) and 90 % (stepper). Measured, light / dark: switch off 98.4 /
  //   98.6 %, disabled on 95.8 / 96.9 %, disabled off 98.4 / 98.5 %; the
  //   pressed track 100 % on and off; the stepper's upper half pressed 91.3
  //   / 91.5 %, its lower half 92.8 / 93.1 %, disabled 92.9 / 93.1 %. The
  //   rest are the knob's soft shadow, the ends of the capsules and the
  //   chevrons, as in MatchesTheReferenceImages.
  // Why it matters: The look's states were estimated before these images
  //   were taken (macOS 26, tools/mac-reference); this ties the track's
  //   colors when pressed and disabled, the opaque knob of the disabled
  //   switch, the stepper's pressed half and its paler line and chevrons
  //   when disabled to them.
  const auto states = std::to_array<State>({
      {.name = "switch-off", .stepper = false, .flags = {}},
      {.name = "switch-disabled-on",
       .stepper = false,
       .flags = look::ControlState::activated | look::ControlState::disabled},
      {.name = "switch-disabled-off",
       .stepper = false,
       .flags = look::ControlState::disabled},
      {.name = "switch-pressed",
       .stepper = false,
       .flags = look::ControlState::activated | look::ControlState::clicked,
       .up_pressed = false,
       .track_only = true},
      {.name = "switch-off-pressed",
       .stepper = false,
       .flags = look::ControlState::clicked,
       .up_pressed = false,
       .track_only = true},
      {.name = "stepper-pressed-up",
       .stepper = true,
       .flags = look::ControlState::activated,
       .up_pressed = true},
      {.name = "stepper-pressed-down",
       .stepper = true,
       .flags = look::ControlState::activated,
       .up_pressed = false},
      {.name = "stepper-disabled",
       .stepper = true,
       .flags = look::ControlState::disabled},
  });
  for (const bool dark : {false, true}) {
    const look::Palette palette = maclook::mac_palette(dark);
    for (const State& state : states) {
      const std::string file =
          std::string(state.name) + (dark ? ".dark" : ".light") + ".2x.png";
      SCOPED_TRACE(file);
      const auto expected = read_reference(file);
      ASSERT_TRUE(expected.has_value()) << expected.error().message;
      const auto image = rendered(
          *expected, palette,
          [&state](const look::ControlLook& look, look::DrawContext& context) {
            draw_state(state, look, context);
          });
      ASSERT_TRUE(image.has_value()) << image.error().message;
      const Agreement agreement = compare(
          *image, *expected, 6, [&state](std::int32_t x, std::int32_t y) {
            return is_compared(state, x, y);
          });
      EXPECT_TRUE(agreement.at_least(required_percent(state)))
          << agreement.matching << " of " << agreement.compared;
    }
  }
}

TEST(SwitchStepperTest, MatchesItsSnapshot) {
  // What is tested: Switches off, on, pressed on and disabled on, and
  //   steppers normal, with the upper half pressed and disabled, light and
  //   dark, rendered by Skia at scale 1 and 2 against
  //   SwitchStepperTest_Switches.mac-liquid-glass.{light,dark}.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference images show one switch on and one
  //   stepper; the snapshot pins the other states.
  const auto look = maclook::create_mac_look();
  gfx::Canvas canvas({0, 0, 2 * 140, 4 * 34});
  const gfx::extension::Caps caps;
  const auto switches = std::to_array<look::ControlStateFlags>(
      {{},
       look::ControlState::activated,
       look::ControlState::activated | look::ControlState::clicked,
       look::ControlState::activated | look::ControlState::disabled});
  const auto steppers = std::to_array<look::ControlStateFlags>(
      {{}, look::ControlState::activated, look::ControlState::disabled});
  for (int scheme = 0; scheme < 2; scheme++) {
    const look::Palette palette = maclook::mac_palette(scheme != 0);
    look::DrawContext context{.canvas = canvas,
                              .caps = caps,
                              .palette = palette,
                              .text = text::TextSystem::get_default(),
                              .scale = 1};
    const float left = static_cast<float>(scheme) * 140.0F;
    canvas.fill_rect({left, 0, left + 140, 4 * 34},
                     {.color = palette.get(look::ColorRole::panel_background)});
    for (int row = 0; row < 4; row++) {
      const float top = static_cast<float>(row) * 34.0F;
      gfx::Rect rect{left + 10, top + 5, left + 64, top + 29};
      look->draw_switch(context, rect, {},
                        switches.at(static_cast<std::size_t>(row)));
    }
    for (int row = 0; row < 3; row++) {
      const float x = left + 90;
      const float y = (static_cast<float>(row) * 34.0F) + 4;
      gfx::Rect up{x, y, x + 20, y + 13};
      gfx::Rect down{x, y + 13, x + 20, y + 26};
      look->draw_stepper_button(context, up, {},
                                steppers.at(static_cast<std::size_t>(row)),
                                look::ArrowDirection::up);
      look->draw_stepper_button(
          context, down, {},
          steppers.at(static_cast<std::size_t>(row)) &
              ~look::ControlStateFlags(look::ControlState::activated),
          look::ArrowDirection::down);
    }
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
          "Switches",
          {.look = "mac-liquid-glass",
           .scheme = dark_half ? "dark" : "light",
           .backend = "skia",
           .scale = scale,
           .tolerance = test::Tolerance::anti_aliased()});
    }
  }
}

}  // namespace
