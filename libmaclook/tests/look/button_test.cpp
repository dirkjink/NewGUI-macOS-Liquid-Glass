// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The push button in the macOS style: DrawButtonFrame(),
// DrawButtonBackground(), the frame insets of FrameType::Button and the label
// of the default button, as recorded drawing commands and rendered by Skia
// against the reference images of mac-reference/
// (docs/mac-look-measurements.md).

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>

#include <gtest/gtest.h>
#include <libngui/ControlLook.hpp>
#include <libngui/Error.hpp>
#include <libngui/FlatLook.hpp>
#include <libngui/InterfaceDefs.hpp>
#include <libngui/Palette.hpp>
#include <libngui/TextSystem.hpp>
#include <libngui/gfx/Backend.hpp>
#include <libngui/gfx/Canvas.hpp>
#include <libngui/gfx/Color.hpp>
#include <libngui/gfx/DisplayList.hpp>
#include <libngui/gfx/Dump.hpp>
#include <libngui/gfx/GlyphRun.hpp>
#include <libngui/gfx/Point.hpp>
#include <libngui/gfx/Rect.hpp>
#include <libngui/gfx/SkiaBackend.hpp>
#include <libngui/test/GTest.hpp>
#include <libngui/test/Image.hpp>
#include <libngui/test/ImageCompare.hpp>
#include <libngui/test/Render.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string>

namespace {

using namespace ngui;
using namespace maclook_test;

const gfx::Color base = Palette::Default().Get(BColorWhich::ControlBackground);

// The drawing commands \a draw records on a canvas of 100 x 40, as text.
template <typename Draw>
std::string recorded(Draw draw,
                     const Palette& palette = maclook::mac_palette(false)) {
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 100, .y1 = 40});
  const gfx::Caps caps;
  DrawContext context{.canvas = canvas,
                      .caps = caps,
                      .palette = palette,
                      .text = TextSystem::Default(),
                      .scale = 1};
  draw(context);
  return gfx::DumpText(*canvas.Finish());
}

const std::string nothing_drawn = recorded([](DrawContext&) {});

TEST(ButtonTest, TheDefaultButtonIsAsLargeAsAnyOther) {
  // What is tested: FrameInsets() of FrameType::Button with and without
  //   the default-button state, and the rectangle DrawButtonFrame() leaves.
  // Success criteria: The same 3 on each side at the plain font's size 12
  //   in both states (the focus ring's 3 outside the bezel at macOS's 13,
  //   rounded up), and DrawButtonFrame() shrinks the rectangle by exactly
  //   these insets.
  // Why it matters: On a Mac the default button is as large as the others,
  //   only its color marks it; Haiku's looks give it a wider frame, which
  //   would make it smaller than its neighbors. A frame that shrinks the
  //   rectangle by other amounts than its insets would put the label off
  //   the place BButton measured for it (rule L6).
  const auto look = maclook::create_mac_look();
  const TextSystem& text = TextSystem::Default();
  ASSERT_EQ(text.FontSize(FontRole::Plain), 12.0F);

  const Insets normal = look->FrameInsets(text, FrameType::Button, {});
  const Insets default_button =
      look->FrameInsets(text, FrameType::Button, ControlState::DefaultButton);

  EXPECT_EQ(normal, (Insets{3, 3, 3, 3}));
  EXPECT_EQ(default_button, normal);
  for (const ControlStateFlags flags :
       {ControlStateFlags{}, ControlStateFlags{ControlState::DefaultButton},
        ControlStateFlags{ControlState::Focused}}) {
    SCOPED_TRACE(flags.Raw());
    gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 80, .y1 = 30};
    (void)recorded([&](DrawContext& context) {
      look->DrawButtonFrame(context, rect, base, base, flags);
    });
    EXPECT_EQ(rect, (gfx::Rect{3, 3, 77, 27}));
  }
}

TEST(ButtonTest, TheFocusRingReachesOverTheBezel) {
  // What is tested: DrawButtonBackground() of a bezel 74 x 24, focused,
  //   focused but disabled, and without the focus.
  // Success criteria: Focused, after the surface a ring of 0.5 in the
  //   focus color at half opacity over the bezel's edge, rounded 6 outside
  //   and 5.5 inside; nothing of it disabled or without the focus.
  // Why it matters: macOS's focus ring is 3.5 wide: 3 outside the bezel
  //   (the frame, DrawButtonFrame()) and 0.5 over it
  //   (desktop-fokus-button-nativ.hell.png).
  const auto look = maclook::create_mac_look();
  const auto background = [&look](ControlStateFlags flags) {
    return recorded([&](DrawContext& context) {
      gfx::Rect rect{.x0 = 3, .y0 = 3, .x1 = 77, .y1 = 27};
      look->DrawButtonBackground(context, rect, base, flags);
    });
  };
  const std::string focused = background(ControlState::Focused);

  EXPECT_NE(focused.find("FillRing outer=[3 3 77 27] radii=(6 6 6 6) "
                         "inner=[3.5 3.5 76.5 26.5] radii=(5.5 5.5 5.5 5.5)"),
            std::string::npos)
      << focused;
  EXPECT_NE(focused.find(" 0.5)"), std::string::npos) << focused;
  EXPECT_EQ(background(ControlState::Focused | ControlState::Disabled)
                .find("FillRing"),
            std::string::npos);
  EXPECT_EQ(background({}).find("FillRing"), std::string::npos);
}

TEST(ButtonTest, TheFrameHoldsOnlyTheFocusRing) {
  // What is tested: What DrawButtonFrame() draws normal, as default button,
  //   focused, and focused but disabled.
  // Success criteria: Nothing without the focus and when disabled; with the
  //   focus of an enabled button a ring.
  // Why it matters: A macOS button has no outline
  // (docs/mac-look-measurements.md,
  //   section 2); the only thing around it is the keyboard focus, and a
  //   disabled button cannot take the keyboard.
  const auto look = maclook::create_mac_look();
  const auto frame = [&look](ControlStateFlags flags) {
    return recorded([&](DrawContext& context) {
      gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 80, .y1 = 30};
      look->DrawButtonFrame(context, rect, base, base, flags);
    });
  };

  EXPECT_EQ(frame({}), nothing_drawn);
  EXPECT_EQ(frame(ControlState::DefaultButton), nothing_drawn);
  EXPECT_EQ(frame(ControlState::Focused | ControlState::Disabled),
            nothing_drawn);
  EXPECT_NE(frame(ControlState::Focused), nothing_drawn);
  EXPECT_NE(frame(ControlState::Focused).find("FillRing"), std::string::npos)
      << frame(ControlState::Focused);
}

TEST(ButtonTest, GivenRadiiRoundOnlyTheCornersOfDrawnSides) {
  // What is tested: DrawButtonFrame() and DrawButtonBackground() with one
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
  const BorderFlags left_top = Border::Left | Border::Top;
  const BorderFlags left_top_right = left_top | Border::Right;

  const std::string standard = recorded([&](DrawContext& context) {
    gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 80, .y1 = 30};
    look->DrawButtonBackground(context, rect, base, {});
  });
  const std::string one = recorded([&](DrawContext& context) {
    gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 80, .y1 = 30};
    look->DrawButtonFrame(context, rect, 4, base, base, ControlState::Focused);
    look->DrawButtonBackground(context, rect, 4, base, {});
  });
  gfx::Rect left{.x0 = 0, .y0 = 0, .x1 = 80, .y1 = 30};
  const std::string four = recorded([&](DrawContext& context) {
    look->DrawButtonFrame(context, left, 1, 2, 3, 4, base, base,
                          ControlState::Focused, left_top);
    look->DrawButtonBackground(context, left, 1, 2, 3, 4, base, {},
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
  // What is tested: DrawButtonBackground() of a flat button (a toolbar's)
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
  const auto background = [&look](ControlStateFlags flags) {
    return recorded([&](DrawContext& context) {
      gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 80, .y1 = 30};
      look->DrawButtonBackground(context, rect, base,
                                 flags | ControlState::Flat);
    });
  };

  const auto dark = [&look](ControlStateFlags flags) {
    return recorded(
        [&](DrawContext& context) {
          gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 80, .y1 = 30};
          look->DrawButtonBackground(context, rect, base,
                                     flags | ControlState::Flat);
        },
        maclook::mac_palette(true));
  };
  const std::string capsule =
      "FillRRect rrect=[0 0 80 30] radii=(15 15 15 15) ";

  EXPECT_EQ(background({}), nothing_drawn);
  EXPECT_EQ(background(ControlState::Hover | ControlState::Disabled),
            nothing_drawn);
  EXPECT_NE(
      background(ControlState::Hover).find(capsule + "color=(0 0 0 0.05)"),
      std::string::npos)
      << background(ControlState::Hover);
  EXPECT_NE(
      background(ControlState::Clicked).find(capsule + "color=(0 0 0 0.1)"),
      std::string::npos)
      << background(ControlState::Clicked);
  EXPECT_NE(
      background(ControlState::Activated).find(capsule + "color=(0 0 0 0.1)"),
      std::string::npos)
      << background(ControlState::Activated);
  EXPECT_NE(dark(ControlState::Hover).find(capsule + "color=(1 1 1 0.09)"),
            std::string::npos)
      << dark(ControlState::Hover);
  EXPECT_NE(dark(ControlState::Clicked).find(capsule + "color=(1 1 1 0.15)"),
            std::string::npos)
      << dark(ControlState::Clicked);
}

TEST(ButtonTest, TheDefaultButtonsLabelIsWhite) {
  // What is tested: The four overloads of DrawLabel() with the label color
  //   black (as BButton asks for the control text color), for an enabled
  //   and a disabled default button, compared with the flat look drawing the
  //   label in white and in black.
  // Success criteria: The enabled default button's label is drawn as the
  //   flat look draws it in white, the disabled one's as in black.
  // Why it matters: The default button is filled with the accent color
  //   (#007AFF); a black label on it would be hard to read, and macOS draws
  //   it white. A disabled default button is gray like any other and keeps
  //   the dark label.
  const auto mac = maclook::create_mac_look();
  const auto flat = CreateFlatLook();
  const gfx::Color black{.r = 0, .g = 0, .b = 0, .a = 1};
  const gfx::Color white{.r = 1, .g = 1, .b = 1, .a = 1};
  const BAlignment center{.horizontal = BHorizontalAlignment::Center,
                          .vertical = BVerticalAlignment::Middle};
  const auto label = [&](const ControlLook& look, ControlStateFlags flags,
                         const gfx::Color& color) {
    return recorded([&](DrawContext& context) {
      look.DrawLabel(context, "OK", gfx::ImageHandle{},
                     {.x0 = 0, .y0 = 0, .x1 = 80, .y1 = 30}, base, flags,
                     center, &color);
      look.DrawLabel(context, "OK", {.x0 = 0, .y0 = 0, .x1 = 80, .y1 = 30},
                     base, flags, &color);
      look.DrawLabel(context, "OK", {.x0 = 0, .y0 = 0, .x1 = 80, .y1 = 30},
                     base, flags, center, &color);
      look.DrawLabel(context, "OK", base, flags, gfx::Point{.x = 4, .y = 20},
                     &color);
    });
  };

  const ControlStateFlags enabled = ControlState::DefaultButton;
  const ControlStateFlags disabled =
      ControlState::DefaultButton | ControlState::Disabled;
  EXPECT_EQ(label(*mac, enabled, black), label(*flat, enabled, white));
  EXPECT_EQ(label(*mac, disabled, black), label(*flat, disabled, black));
}

// The button states of the reference images (mac-reference/button*.png).
struct ReferenceButton {
  const char* name;
  ControlStateFlags flags;
};

const auto reference_buttons = std::to_array<ReferenceButton>({
    {.name = "button", .flags = {}},
    {.name = "button-default", .flags = ControlState::DefaultButton},
    {.name = "button-pressed", .flags = ControlState::Clicked},
    {.name = "button-disabled", .flags = ControlState::Disabled},
    {.name = "button-default-pressed",
     .flags = ControlState::DefaultButton | ControlState::Clicked},
});

// The bezel drawn by \a look for \a flags, as BButton draws it: frame, then
// background, in a canvas of \a width x \a height points whose bezel covers
// \a bezel, rendered by Skia at \a scale on \a clear.
std::expected<test::Image, Error> rendered_bezel(const ControlLook& look,
                                                 const Palette& palette,
                                                 ControlStateFlags flags,
                                                 gfx::Rect bezel, float width,
                                                 float height, float scale,
                                                 const gfx::Color& clear) {
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = width, .y1 = height});
  const gfx::Caps caps;
  DrawContext context{.canvas = canvas,
                      .caps = caps,
                      .palette = palette,
                      .text = TextSystem::Default(),
                      .scale = scale};
  const Insets frame = look.FrameInsets(context.text, FrameType::Button, flags);
  gfx::Rect rect{.x0 = bezel.x0 - frame.left,
                 .y0 = bezel.y0 - frame.top,
                 .x1 = bezel.x1 + frame.right,
                 .y1 = bezel.y1 + frame.bottom};
  look.DrawButtonFrame(context, rect, base, clear, flags);
  look.DrawButtonBackground(context, rect, base, flags);
  gfx::SkiaBackend backend;
  return test::RenderToImage(backend, *canvas.Finish(), scale, clear);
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
    const Palette palette = maclook::mac_palette(dark);
    for (const ReferenceButton& button : reference_buttons) {
      const std::string file =
          std::string(button.name) + (dark ? ".dark" : ".light") + ".2x.png";
      SCOPED_TRACE(file);
      const auto reference = read_reference(file);
      ASSERT_TRUE(reference.has_value()) << reference.error().message;
      const PixelBox bezel = control_box(*reference);
      ASSERT_FALSE(bezel.is_empty());

      const auto image = rendered_bezel(*look, palette, button.flags,
                                        {.x0 = to_points(bezel.x0),
                                         .y0 = to_points(bezel.y0),
                                         .x1 = to_points(bezel.x1),
                                         .y1 = to_points(bezel.y1)},
                                        to_points(reference->Width()),
                                        to_points(reference->Height()), 2,
                                        background_of(*reference));
      ASSERT_TRUE(image.has_value()) << image.error().message;
      ASSERT_EQ(image->Width(), reference->Width());
      ASSERT_EQ(image->Height(), reference->Height());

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
  //   ButtonTest_Bezels.mac-liquid-glass.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference images cover four states and no focus;
  //   the snapshot pins all six, the focus ring included, in every change
  //   to the look, to NewGUI or to Skia.
  const auto look = maclook::create_mac_look();
  const auto states = std::to_array<ControlStateFlags>(
      {{},
       ControlState::DefaultButton,
       ControlState::Clicked,
       ControlState::Disabled,
       ControlState::Focused,
       ControlState::Focused | ControlState::DefaultButton});

  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 6 * 80, .y1 = 2 * 36});
  const gfx::Caps caps;
  for (int row = 0; row < 2; row++) {
    const Palette palette = maclook::mac_palette(row != 0);
    const gfx::Color window =
        row == 0 ? gfx::Color{.r = 1, .g = 1, .b = 1, .a = 1}
                 : gfx::Color::FromRgba8(0x1E, 0x1E, 0x1E, 255);
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 1};
    const float top = static_cast<float>(row) * 36.0F;
    canvas.FillRect({.x0 = 0, .y0 = top, .x1 = 6 * 80, .y1 = top + 36},
                    {.color = window});
    for (int column = 0; column < 6; column++) {
      const float left = static_cast<float>(column) * 80.0F;
      gfx::Rect rect{
          .x0 = left + 6, .y0 = top + 4, .x1 = left + 74, .y1 = top + 32};
      look->DrawButtonFrame(context, rect, base, window,
                            states.at(static_cast<std::size_t>(column)));
      look->DrawButtonBackground(context, rect, base,
                                 states.at(static_cast<std::size_t>(column)));
    }
  }
  const gfx::DisplayListRef list = canvas.Finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::RenderToImage(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    EXPECT_IMAGE_SNAPSHOT(*image, "Bezels",
                          {.look = "mac-liquid-glass",
                           .backend = "skia",
                           .scale = scale,
                           .tolerance = test::Tolerance::AntiAliased()});
  }
}

}  // namespace
