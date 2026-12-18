// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The push button in the macOS style: draw_button_frame(),
// draw_button_background(), the frame insets of look::FrameType::button and the
// label of the default button, as recorded drawing commands and rendered by
// Skia against the reference images of mac-reference/
// (docs/mac-look-measurements.md).

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>
#include <support/scheme_half.hpp>

#include <gtest/gtest.h>
#include <libngui/error.hpp>
#include <libngui/gfx/canvas.hpp>
#include <libngui/gfx/color.hpp>
#include <libngui/gfx/display_list.hpp>
#include <libngui/gfx/dump.hpp>
#include <libngui/gfx/extension/backend.hpp>
#include <libngui/gfx/glyph_run.hpp>
#include <libngui/gfx/point.hpp>
#include <libngui/gfx/rect.hpp>
#include <libngui/gfx/skia_backend.hpp>
#include <libngui/interface_defs.hpp>
#include <libngui/look/control_look.hpp>
#include <libngui/look/flat_look.hpp>
#include <libngui/look/palette.hpp>
#include <libngui/test/gtest.hpp>
#include <libngui/test/image.hpp>
#include <libngui/test/image_compare.hpp>
#include <libngui/test/render.hpp>
#include <libngui/text/text_system.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string>

namespace {

using namespace ngui;
using namespace maclook_test;

const gfx::Color base =
    look::Palette::light().get(look::ColorRole::control_background);

// The drawing commands \a draw records on a canvas of 100 x 40, as text.
template <typename Draw>
std::string recorded(
    Draw draw, const look::Palette& palette = maclook::mac_palette(false)) {
  gfx::Canvas canvas({0, 0, 100, 40});
  const gfx::extension::Caps caps;
  look::DrawContext context{.canvas = canvas,
                            .caps = caps,
                            .palette = palette,
                            .text = text::TextSystem::get_default(),
                            .scale = 1};
  draw(context);
  return gfx::dump_text(*canvas.finish());
}

const std::string nothing_drawn = recorded([](look::DrawContext&) {});

TEST(ButtonTest, TheDefaultButtonIsAsLargeAsAnyOther) {
  // What is tested: frame_insets() of look::FrameType::button with and without
  //   the default-button state, and the rectangle draw_button_frame() leaves.
  // Success criteria: The same 3 on each side at the plain font's size 12
  //   in both states (the focus ring's 3 outside the bezel at macOS's 13,
  //   rounded up), and draw_button_frame() shrinks the rectangle by exactly
  //   these insets.
  // Why it matters: On a Mac the default button is as large as the others,
  //   only its color marks it; Haiku's looks give it a wider frame, which
  //   would make it smaller than its neighbors. A frame that shrinks the
  //   rectangle by other amounts than its insets would put the label off
  //   the place widgets::Button measured for it (rule L6).
  const auto look = maclook::create_mac_look();
  const text::TextSystem& text = text::TextSystem::get_default();
  ASSERT_EQ(text.font_size(text::FontRole::plain), 12.0F);

  const look::Insets normal =
      look->frame_insets(text, look::FrameType::button, {});
  const look::Insets default_button = look->frame_insets(
      text, look::FrameType::button, look::ControlState::default_button);

  EXPECT_EQ(normal, (look::Insets{3, 3, 3, 3}));
  EXPECT_EQ(default_button, normal);
  for (const look::ControlStateFlags flags :
       {look::ControlStateFlags{},
        look::ControlStateFlags{look::ControlState::default_button},
        look::ControlStateFlags{look::ControlState::focused}}) {
    SCOPED_TRACE(flags.raw());
    gfx::Rect rect{0, 0, 80, 30};
    (void)recorded([&](look::DrawContext& context) {
      look->draw_button_frame(context, rect, base, base, flags);
    });
    EXPECT_EQ(rect, (gfx::Rect{3, 3, 77, 27}));
  }
}

TEST(ButtonTest, TheFocusRingReachesOverTheBezel) {
  // What is tested: draw_button_background() of a bezel 74 x 24, focused,
  //   focused but disabled, and without the focus.
  // Success criteria: Focused, after the surface a ring of 0.5 in the
  //   focus color at half opacity over the bezel's edge, rounded 6 outside
  //   and 5.5 inside; nothing of it disabled or without the focus.
  // Why it matters: macOS's focus ring is 3.5 wide: 3 outside the bezel
  //   (the frame, draw_button_frame()) and 0.5 over it
  //   (desktop-fokus-button-nativ.hell.png).
  const auto look = maclook::create_mac_look();
  const auto background = [&look](look::ControlStateFlags flags) {
    return recorded([&](look::DrawContext& context) {
      gfx::Rect rect{3, 3, 77, 27};
      look->draw_button_background(context, rect, base, flags);
    });
  };
  const std::string focused = background(look::ControlState::focused);

  EXPECT_NE(focused.find("FillRing outer=[3 3 77 27] radii=(6 6 6 6) "
                         "inner=[3.5 3.5 76.5 26.5] radii=(5.5 5.5 5.5 5.5)"),
            std::string::npos)
      << focused;
  EXPECT_NE(focused.find(" 0.5)"), std::string::npos) << focused;
  EXPECT_EQ(
      background(look::ControlState::focused | look::ControlState::disabled)
          .find("FillRing"),
      std::string::npos);
  EXPECT_EQ(background({}).find("FillRing"), std::string::npos);
}

TEST(ButtonTest, TheFrameHoldsOnlyTheFocusRing) {
  // What is tested: What draw_button_frame() draws normal, as default button,
  //   focused, and focused but disabled.
  // Success criteria: Nothing without the focus and when disabled; with the
  //   focus of an enabled button a ring.
  // Why it matters: A macOS button has no outline
  // (docs/mac-look-measurements.md,
  //   section 2); the only thing around it is the keyboard focus, and a
  //   disabled button cannot take the keyboard.
  const auto look = maclook::create_mac_look();
  const auto frame = [&look](look::ControlStateFlags flags) {
    return recorded([&](look::DrawContext& context) {
      gfx::Rect rect{0, 0, 80, 30};
      look->draw_button_frame(context, rect, base, base, flags);
    });
  };

  EXPECT_EQ(frame({}), nothing_drawn);
  EXPECT_EQ(frame(look::ControlState::default_button), nothing_drawn);
  EXPECT_EQ(frame(look::ControlState::focused | look::ControlState::disabled),
            nothing_drawn);
  EXPECT_NE(frame(look::ControlState::focused), nothing_drawn);
  EXPECT_NE(frame(look::ControlState::focused).find("FillRing"),
            std::string::npos)
      << frame(look::ControlState::focused);
}

TEST(ButtonTest, GivenRadiiRoundOnlyTheCornersOfDrawnSides) {
  // What is tested: draw_button_frame() and draw_button_background() with one
  //   radius and with four radii (left top 1, right top 2, left bottom 3,
  //   right bottom 4), with all sides and with some sides left out, and
  //   without radius.
  // Success criteria: Without radius the corners are rounded by 6 (the
  //   push button's); a given radius rounds every corner; of four radii
  //   only those of corners between two drawn sides stay, the others are
  //   square; the frame leaves the sides that are not drawn where they are.
  // Why it matters: Controls made of several buttons (segmented controls,
  //   button groups) leave out the sides where their buttons meet and pass
  //   the radii of their outer corners; a rounded inner corner would leave
  //   a notch between two buttons.
  const auto look = maclook::create_mac_look();
  const look::BorderFlags left_top = look::Border::left | look::Border::top;
  const look::BorderFlags left_top_right = left_top | look::Border::right;

  const std::string standard = recorded([&](look::DrawContext& context) {
    gfx::Rect rect{0, 0, 80, 30};
    look->draw_button_background(context, rect, base, {});
  });
  const std::string one = recorded([&](look::DrawContext& context) {
    gfx::Rect rect{0, 0, 80, 30};
    look->draw_button_frame(context, rect, 4, base, base,
                            look::ControlState::focused);
    look->draw_button_background(context, rect, 4, base, {});
  });
  gfx::Rect left{0, 0, 80, 30};
  const std::string four = recorded([&](look::DrawContext& context) {
    look->draw_button_frame(context, left, 1, 2, 3, 4, base, base,
                            look::ControlState::focused, left_top);
    look->draw_button_background(context, left, 1, 2, 3, 4, base, {},
                                 left_top_right);
  });

  EXPECT_NE(standard.find("radii=(6 6 6 6)"), std::string::npos) << standard;
  EXPECT_NE(
      one.find("FillRing outer=[0 0 80 30] radii=(7 7 7 7) inner=[3 3 77 27] "
               "radii=(4 4 4 4)"),
      std::string::npos)
      << one;
  EXPECT_NE(one.find("FillRRect rrect=[3 3 77 27] radii=(4 4 4 4)"),
            std::string::npos)
      << one;
  // The frame keeps the left top corner only; the background, without
  // the bottom side, its two top corners.
  EXPECT_NE(
      four.find("FillRing outer=[0 0 80 30] radii=(4 0 0 0) inner=[3 3 80 30] "
                "radii=(1 0 0 0)"),
      std::string::npos)
      << four;
  EXPECT_NE(four.find("FillRRect rrect=[3 3 80 30] radii=(1 2 0 0)"),
            std::string::npos)
      << four;
  EXPECT_EQ(left, (gfx::Rect{4, 4, 79, 30}));
}

TEST(ButtonTest, AFlatButtonShowsItsSurfaceOnlyWhenTouched) {
  // What is tested: draw_button_background() of a flat button (a toolbar's)
  //   of 80 x 30: idle, disabled under the mouse, under the mouse, pressed
  //   and on, light and dark.
  // Success criteria: Nothing idle and when disabled; under the mouse a
  //   capsule (rounded 15) in black at 5 % (dark white at 9 %), pressed and
  //   on black at 10 % (white at 15 %), as macOS's toolbar
  //   (desktop-toolbar*.png).
  // Why it matters: Toolbar buttons on a Mac are bare symbols until the
  //   mouse is on them; a surface on every one would turn a toolbar into a
  //   row of push buttons.
  const auto look = maclook::create_mac_look();
  const auto background = [&look](look::ControlStateFlags flags) {
    return recorded([&](look::DrawContext& context) {
      gfx::Rect rect{0, 0, 80, 30};
      look->draw_button_background(context, rect, base,
                                   flags | look::ControlState::flat);
    });
  };

  const auto dark = [&look](look::ControlStateFlags flags) {
    return recorded(
        [&](look::DrawContext& context) {
          gfx::Rect rect{0, 0, 80, 30};
          look->draw_button_background(context, rect, base,
                                       flags | look::ControlState::flat);
        },
        maclook::mac_palette(true));
  };
  const std::string capsule =
      "FillRRect rrect=[0 0 80 30] radii=(15 15 15 15) ";

  EXPECT_EQ(background({}), nothing_drawn);
  EXPECT_EQ(
      background(look::ControlState::hover | look::ControlState::disabled),
      nothing_drawn);
  EXPECT_NE(background(look::ControlState::hover)
                .find(capsule + "color=(0 0 0 0.05)"),
            std::string::npos)
      << background(look::ControlState::hover);
  EXPECT_NE(background(look::ControlState::clicked)
                .find(capsule + "color=(0 0 0 0.1)"),
            std::string::npos)
      << background(look::ControlState::clicked);
  EXPECT_NE(background(look::ControlState::activated)
                .find(capsule + "color=(0 0 0 0.1)"),
            std::string::npos)
      << background(look::ControlState::activated);
  EXPECT_NE(
      dark(look::ControlState::hover).find(capsule + "color=(1 1 1 0.09)"),
      std::string::npos)
      << dark(look::ControlState::hover);
  EXPECT_NE(
      dark(look::ControlState::clicked).find(capsule + "color=(1 1 1 0.15)"),
      std::string::npos)
      << dark(look::ControlState::clicked);
}

TEST(ButtonTest, TheDefaultButtonsLabelIsWhite) {
  // What is tested: The four overloads of draw_label() with the label color
  //   black (as widgets::Button asks for the control text color), for an
  //   enabled and a disabled default button, compared with the flat look
  //   drawing the label in white and in black.
  // Success criteria: The enabled default button's label is drawn as the
  //   flat look draws it in white, the disabled one's as in black.
  // Why it matters: The default button is filled with the accent color
  //   (#007AFF); a black label on it would be hard to read, and macOS draws
  //   it white. A disabled default button is gray like any other and keeps
  //   the dark label.
  const auto mac = maclook::create_mac_look();
  const auto flat = look::create_flat_look();
  const gfx::Color black{0, 0, 0, 1};
  const gfx::Color white{1, 1, 1, 1};
  const layout::Alignment center{
      .horizontal = layout::HorizontalAlignment::center,
      .vertical = layout::VerticalAlignment::middle};
  const auto label = [&](const look::ControlLook& look,
                         look::ControlStateFlags flags,
                         const gfx::Color& color) {
    return recorded([&](look::DrawContext& context) {
      look.draw_label(context, "OK", gfx::ImageHandle{}, {0, 0, 80, 30}, base,
                      flags, center, &color);
      look.draw_label(context, "OK", {0, 0, 80, 30}, base, flags, &color);
      look.draw_label(context, "OK", {0, 0, 80, 30}, base, flags, center,
                      &color);
      look.draw_label(context, "OK", base, flags, gfx::Point{4, 20}, &color);
    });
  };

  const look::ControlStateFlags enabled = look::ControlState::default_button;
  const look::ControlStateFlags disabled =
      look::ControlState::default_button | look::ControlState::disabled;
  EXPECT_EQ(label(*mac, enabled, black), label(*flat, enabled, white));
  EXPECT_EQ(label(*mac, disabled, black), label(*flat, disabled, black));
}

// The button states of the reference images (mac-reference/button*.png).
struct ReferenceButton {
  const char* name;
  look::ControlStateFlags flags;
};

const auto reference_buttons = std::to_array<ReferenceButton>({
    {.name = "button", .flags = {}},
    {.name = "button-default", .flags = look::ControlState::default_button},
    {.name = "button-pressed", .flags = look::ControlState::clicked},
    {.name = "button-disabled", .flags = look::ControlState::disabled},
    {.name = "button-default-pressed",
     .flags = look::ControlState::default_button | look::ControlState::clicked},
});

// The bezel drawn by \a look for \a flags, as widgets::Button draws it: frame,
// then background, in a canvas of \a width x \a height points whose bezel
// covers
// \a bezel, rendered by Skia at \a scale on \a clear.
std::expected<test::Image, Error> rendered_bezel(const look::ControlLook& look,
                                                 const look::Palette& palette,
                                                 look::ControlStateFlags flags,
                                                 gfx::Rect bezel, float width,
                                                 float height, float scale,
                                                 const gfx::Color& clear) {
  gfx::Canvas canvas({0, 0, width, height});
  const gfx::extension::Caps caps;
  look::DrawContext context{.canvas = canvas,
                            .caps = caps,
                            .palette = palette,
                            .text = text::TextSystem::get_default(),
                            .scale = scale};
  const look::Insets frame =
      look.frame_insets(context.text, look::FrameType::button, flags);
  gfx::Rect rect{bezel.x0 - frame.left, bezel.y0 - frame.top,
                 bezel.x1 + frame.right, bezel.y1 + frame.bottom};
  look.draw_button_frame(context, rect, base, clear, flags);
  look.draw_button_background(context, rect, base, flags);
  gfx::SkiaBackend backend;
  return test::render_to_image(backend, *canvas.finish(), scale, clear);
}

TEST(ButtonTest, MatchesTheReferenceImages) {
  // What is tested: The bezel of the macOS look - normal, default, pressed,
  //   disabled and default pressed, light and dark - rendered by Skia at scale
  //   2 in the size and place of the bezel in the reference image of macOS 26
  //   (mac-reference/button*.{light,dark}.2x.png), compared pixel by pixel
  //   outside the label (the middle of the bezel, 10 points from each end).
  // Success criteria: The bezel lies where the reference's does, and at
  //   least 98 % of the compared pixels are within 6 of the reference in
  //   every component (measured: 99.9 % or more for normal, pressed and
  //   disabled, 99.2 % for the default button, whose blue edge shows that macOS
  //   draws the corners as continuous curves and the look as circular arcs, and
  //   99.3 % for the default button pressed, #006EE6 light but lighter
  //   dark, #1987FF).
  // Why it matters: The reference images are what the look imitates; this
  //   ties the colors, the radius and the absence of an outline to them
  //   rather than to numbers copied from them.
  const auto look = maclook::create_mac_look();

  for (const bool dark : {false, true}) {
    // the colors an application in the macOS look has
    const look::Palette palette = maclook::mac_palette(dark);
    for (const ReferenceButton& button : reference_buttons) {
      const std::string file =
          std::string(button.name) + (dark ? ".dark" : ".light") + ".2x.png";
      SCOPED_TRACE(file);
      const auto reference = read_reference(file);
      ASSERT_TRUE(reference.has_value()) << reference.error().message;
      const PixelBox bezel = control_box(*reference);
      ASSERT_FALSE(bezel.is_empty());

      const auto image = rendered_bezel(
          *look, palette, button.flags,
          {to_points(bezel.x0), to_points(bezel.y0), to_points(bezel.x1),
           to_points(bezel.y1)},
          to_points(reference->width()), to_points(reference->height()), 2,
          background_of(*reference));
      ASSERT_TRUE(image.has_value()) << image.error().message;
      ASSERT_EQ(image->width(), reference->width());
      ASSERT_EQ(image->height(), reference->height());

      // Outside the label, the middle of the bezel 10 points from each end
      const Agreement agreement = compare(
          *image, *reference, 6, [&bezel](std::int32_t x, std::int32_t) {
            return x < bezel.x0 + 20 || x >= bezel.x1 - 20;
          });
      EXPECT_TRUE(agreement.at_least(98))
          << agreement.matching << " of " << agreement.compared;
    }
  }
}

TEST(ButtonTest, MatchesItsSnapshot) {
  // What is tested: The bezels of the macOS look side by side - normal,
  //   default, pressed, disabled, focused, focused default - light and dark,
  //   rendered by Skia at scale 1 and 2 against
  //   ButtonTest_Bezels.mac-liquid-glass.{light,dark}.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference images cover four states and no focus;
  //   the snapshot pins all six, the focus ring included, in every change
  //   to the look, to NewGUI or to Skia.
  const auto look = maclook::create_mac_look();
  const auto states = std::to_array<look::ControlStateFlags>(
      {{},
       look::ControlState::default_button,
       look::ControlState::clicked,
       look::ControlState::disabled,
       look::ControlState::focused,
       look::ControlState::focused | look::ControlState::default_button});

  gfx::Canvas canvas({0, 0, 6 * 80, 2 * 36});
  const gfx::extension::Caps caps;
  for (int row = 0; row < 2; row++) {
    const look::Palette palette = maclook::mac_palette(row != 0);
    const gfx::Color window =
        row == 0 ? gfx::Color{1, 1, 1, 1}
                 : gfx::Color::from_rgba8(0x1E, 0x1E, 0x1E, 255);
    look::DrawContext context{.canvas = canvas,
                              .caps = caps,
                              .palette = palette,
                              .text = text::TextSystem::get_default(),
                              .scale = 1};
    const float top = static_cast<float>(row) * 36.0F;
    canvas.fill_rect({0, top, 6 * 80, top + 36}, {.color = window});
    for (int column = 0; column < 6; column++) {
      const float left = static_cast<float>(column) * 80.0F;
      gfx::Rect rect{left + 6, top + 4, left + 74, top + 32};
      look->draw_button_frame(context, rect, base, window,
                              states.at(static_cast<std::size_t>(column)));
      look->draw_button_background(context, rect, base,
                                   states.at(static_cast<std::size_t>(column)));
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
              *image, maclook_test::SchemeSplit::top_bottom, dark_half),
          "Bezels",
          {.look = "mac-liquid-glass",
           .scheme = dark_half ? "dark" : "light",
           .backend = "skia",
           .scale = scale,
           .tolerance = test::Tolerance::anti_aliased()});
    }
  }
}

}  // namespace
