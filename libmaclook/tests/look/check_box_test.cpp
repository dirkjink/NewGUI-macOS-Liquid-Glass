// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The check box and the radio button in the macOS style: DrawCheckBox() and
// DrawRadioButton(), as recorded drawing commands and rendered by Skia
// against the reference images of mac-reference/
// (docs/mac-look-measurements.md).

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>

#include <gtest/gtest.h>
#include <libngui/ControlLook.hpp>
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
#include <functional>
#include <string>

namespace {

using namespace ngui;
using namespace maclook_test;

const gfx::Color base = Palette::Default().Get(BColorWhich::PanelBackground);

// A drawing method of a box control: DrawCheckBox() or DrawRadioButton().
using BoxDraw = std::function<void(const ControlLook&, DrawContext&, gfx::Rect&,
                                   ControlStateFlags)>;

const BoxDraw check_box = [](const ControlLook& look, DrawContext& context,
                             gfx::Rect& rect, ControlStateFlags flags) {
  look.DrawCheckBox(context, rect, base, flags);
};
const BoxDraw radio_button = [](const ControlLook& look, DrawContext& context,
                                gfx::Rect& rect, ControlStateFlags flags) {
  look.DrawRadioButton(context, rect, base, flags);
};

// The drawing commands \a draw records for \a flags in \a rect, as text, and
// the rectangle it leaves.
std::string recorded(const BoxDraw& draw, ControlStateFlags flags,
                     gfx::Rect& rect) {
  const auto look = maclook::create_mac_look();
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 40, .y1 = 40});
  const gfx::Caps caps;
  const Palette palette = maclook::mac_palette(false);
  DrawContext context{.canvas = canvas,
                      .caps = caps,
                      .palette = palette,
                      .text = TextSystem::Default(),
                      .scale = 1};
  draw(*look, context, rect, flags);
  return gfx::DumpText(*canvas.Finish());
}

TEST(CheckBoxTest, TheBoxIsTheLargestSquareInTheMiddle) {
  // What is tested: DrawCheckBox() and DrawRadioButton() in a rectangle of
  //   20 x 16 at (2, 4), normal and focused.
  // Success criteria: Both leave the square of 16 in the middle of the
  //   rectangle, [4, 4, 20, 20], focused as well.
  // Why it matters: BCheckBox and BRadioButton hand the look a box made
  //   from the font's ascent, which need not be square; a box stretched to
  //   it would make the radio button an ellipse. The focus must not change
  //   the box's size, or the control would jump when it takes the keyboard.
  for (const BoxDraw* draw : {&check_box, &radio_button}) {
    for (const ControlStateFlags flags :
         {ControlStateFlags{}, ControlStateFlags{ControlState::Focused}}) {
      gfx::Rect rect{.x0 = 2, .y0 = 4, .x1 = 22, .y1 = 20};
      (void)recorded(*draw, flags, rect);
      EXPECT_EQ(rect, (gfx::Rect{4, 4, 20, 20})) << flags.Raw();
    }
  }
}

TEST(CheckBoxTest, TheMarkShowsTheValue) {
  // What is tested: What DrawCheckBox() draws off, on and mixed, and
  //   DrawRadioButton() off and on, in a box of 16.
  // Success criteria: Off only the box; on a check mark (a stroked polyline)
  //   or a dot (an ellipse); mixed a bar (a second rounded rectangle) and no
  //   check mark.
  // Why it matters: The mark is the value of the control; a mixed check box
  //   drawn with a check mark would show a partial selection as a full one.
  const auto commands = [](const BoxDraw& draw, ControlStateFlags flags) {
    gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 16, .y1 = 16};
    return recorded(draw, flags, rect);
  };

  const std::string off = commands(check_box, {});
  const std::string on = commands(check_box, ControlState::Activated);
  const std::string mixed =
      commands(check_box, ControlState::PartiallyActivated);
  EXPECT_EQ(off.find("StrokePolyline"), std::string::npos) << off;
  EXPECT_NE(on.find("StrokePolyline"), std::string::npos) << on;
  EXPECT_EQ(mixed.find("StrokePolyline"), std::string::npos) << mixed;
  EXPECT_NE(mixed.find("FillRRect", mixed.find("FillRRect") + 1),
            std::string::npos)
      << mixed;

  const std::string radio_off = commands(radio_button, {});
  const std::string radio_on = commands(radio_button, ControlState::Activated);
  EXPECT_EQ(radio_off.find("FillEllipse"), std::string::npos) << radio_off;
  EXPECT_NE(radio_on.find("FillEllipse"), std::string::npos) << radio_on;
}

TEST(CheckBoxTest, OnlyAnEnabledBoxShowsTheFocus) {
  // What is tested: DrawCheckBox() and DrawRadioButton() focused, and
  //   focused but disabled.
  // Success criteria: Focused, the box filled whole and a ring from 3
  //   outside it to 0.5 inside it (desktop-fokus3-checkbox.*.png, -radio),
  //   none when also disabled. MarkFocusInsets() keeps 3 around the box
  //   at NewGUI's 12 points (macOS's 3 at 13, rounded up).
  // Why it matters: The ring tells which control the keyboard acts on; a
  //   disabled control cannot take the keyboard. macOS's ring lies outside
  //   the box; NewGUI keeps room for it there.
  const auto look = maclook::create_mac_look();
  EXPECT_EQ(look->MarkFocusInsets(TextSystem::Default()), (Insets{3, 3, 3, 3}));
  for (const BoxDraw* draw : {&check_box, &radio_button}) {
    gfx::Rect rect{.x0 = 4, .y0 = 4, .x1 = 20, .y1 = 20};
    const std::string focused = recorded(*draw, ControlState::Focused, rect);
    const std::string disabled =
        recorded(*draw, ControlState::Focused | ControlState::Disabled, rect);
    EXPECT_NE(focused.find("FillRing outer=[1 1 23 23]"), std::string::npos)
        << focused;
    EXPECT_NE(focused.find("inner=[4.5 4.5 19.5 19.5]"), std::string::npos)
        << focused;
    EXPECT_NE(focused.find("FillRRect rrect=[4 4 20 20]"), std::string::npos)
        << focused;
    EXPECT_EQ(disabled.find("FillRing"), std::string::npos) << disabled;
  }
}

// The states of the reference images (mac-reference/<name>.<scheme>.2x.png)
struct ReferenceBox {
  const char* name;
  const BoxDraw* draw;
  ControlStateFlags flags;
};

const auto reference_boxes = std::to_array<ReferenceBox>({
    {.name = "checkbox-off", .draw = &check_box, .flags = {}},
    {.name = "checkbox-on",
     .draw = &check_box,
     .flags = ControlState::Activated},
    {.name = "checkbox-mixed",
     .draw = &check_box,
     .flags = ControlState::PartiallyActivated},
    {.name = "checkbox-disabled",
     .draw = &check_box,
     .flags = ControlState::Activated | ControlState::Disabled},
    {.name = "radio-off", .draw = &radio_button, .flags = {}},
    {.name = "radio-on",
     .draw = &radio_button,
     .flags = ControlState::Activated},
    {.name = "checkbox-off-pressed",
     .draw = &check_box,
     .flags = ControlState::Clicked},
    {.name = "checkbox-on-pressed",
     .draw = &check_box,
     .flags = ControlState::Activated | ControlState::Clicked},
    {.name = "radio-on-pressed",
     .draw = &radio_button,
     .flags = ControlState::Activated | ControlState::Clicked},
});

TEST(CheckBoxTest, MatchesTheReferenceImages) {
  // What is tested: The check box - off, on, mixed, on and disabled, off
  //   and on pressed - and the radio button - off, on, on pressed -, light
  //   and dark, rendered by Skia at
  //   scale 2 in the size and place of the box in the reference image of
  //   macOS 26 (mac-reference/{checkbox,radio}-*.{light,dark}.2x.png),
  //   compared pixel by pixel in the box and 2 points around it.
  // Success criteria: The box lies where the reference's does, 16 x 16 pt,
  //   and at least 92 % of the compared pixels are within 6 of the
  //   reference in every component. Measured: 100 % off, 97 % disabled,
  //   96 % mixed, 93.6 % on and 92.9 % for the radio button on; pressed
  //   99.4 / 100 % off, 93.6 / 93.9 % on, radio 92.4 / 92.6 % (light /
  //   dark); the rest
  //   are anti-aliased edges, of the check mark (a glyph on macOS) and of
  //   the box, where the blue against the window shows every difference.
  // Why it matters: The reference images are what the look imitates; this
  //   ties the colors, the radius and the marks to them rather than to
  //   numbers copied from them.
  const auto look = maclook::create_mac_look();

  for (const bool dark : {false, true}) {
    // the colors an application in the macOS look has
    const Palette palette = maclook::mac_palette(dark);
    for (const ReferenceBox& reference : reference_boxes) {
      const std::string file =
          std::string(reference.name) + (dark ? ".dark" : ".light") + ".2x.png";
      SCOPED_TRACE(file);
      const auto expected = read_reference(file);
      ASSERT_TRUE(expected.has_value()) << expected.error().message;
      const PixelBox box = control_box(*expected, true);
      ASSERT_EQ(box.x1 - box.x0, 32);
      ASSERT_EQ(box.y1 - box.y0, 32);

      const float width = to_points(expected->Width());
      const float height = to_points(expected->Height());
      gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = width, .y1 = height});
      const gfx::Caps caps;
      DrawContext context{.canvas = canvas,
                          .caps = caps,
                          .palette = palette,
                          .text = TextSystem::Default(),
                          .scale = 2};
      gfx::Rect rect{.x0 = to_points(box.x0),
                     .y0 = to_points(box.y0),
                     .x1 = to_points(box.x1),
                     .y1 = to_points(box.y1)};
      (*reference.draw)(*look, context, rect, reference.flags);
      gfx::SkiaBackend backend;
      const auto image = test::RenderToImage(backend, *canvas.Finish(), 2,
                                             background_of(*expected));
      ASSERT_TRUE(image.has_value()) << image.error().message;

      // The box and 2 points around it; the label begins after that
      const Agreement agreement =
          compare(*image, *expected, 6, [&box](std::int32_t x, std::int32_t y) {
            return x >= box.x0 - 4 && x < box.x1 + 4 && y >= box.y0 - 4 &&
                   y < box.y1 + 4;
          });
      EXPECT_TRUE(agreement.at_least(92))
          << agreement.matching << " of " << agreement.compared;
    }
  }
}

TEST(CheckBoxTest, MatchesItsSnapshot) {
  // What is tested: Check boxes - off, on, mixed - and radio buttons - off,
  //   on -, each normal, pressed, focused and disabled, light and dark,
  //   rendered by Skia at scale 1 and 2 against
  //   CheckBoxTest_Boxes.mac-liquid-glass.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference images cover six states; the snapshot pins
  //   all twenty, the focus ring and the states not measured (pressed,
  //   disabled off) included, in every change to the look, to NewGUI or to
  //   Skia.
  const auto look = maclook::create_mac_look();
  struct Column {
    const BoxDraw* draw;
    ControlStateFlags value;
  };
  const auto columns = std::to_array<Column>(
      {{.draw = &check_box, .value = {}},
       {.draw = &check_box, .value = ControlState::Activated},
       {.draw = &check_box, .value = ControlState::PartiallyActivated},
       {.draw = &radio_button, .value = {}},
       {.draw = &radio_button, .value = ControlState::Activated}});
  const auto states =
      std::to_array<ControlStateFlags>({{},
                                        ControlState::Clicked,
                                        ControlState::Focused,
                                        ControlState::Disabled});

  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 5 * 24, .y1 = 2 * 4 * 24});
  const gfx::Caps caps;
  for (int scheme = 0; scheme < 2; scheme++) {
    const Palette palette = maclook::mac_palette(scheme != 0);
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 1};
    const float top = static_cast<float>(scheme) * 4 * 24.0F;
    canvas.FillRect(
        {.x0 = 0, .y0 = top, .x1 = 5 * 24, .y1 = top + (4 * 24)},
        {.color = scheme == 0 ? gfx::Color{.r = 1, .g = 1, .b = 1, .a = 1}
                              : gfx::Color::FromRgba8(0x1E, 0x1E, 0x1E, 255)});
    for (int row = 0; row < 4; row++) {
      const float row_top = top + (static_cast<float>(row) * 24.0F);
      for (int column = 0; column < 5; column++) {
        const float left = static_cast<float>(column) * 24.0F;
        gfx::Rect rect{.x0 = left + 4,
                       .y0 = row_top + 4,
                       .x1 = left + 20,
                       .y1 = row_top + 20};
        (*columns.at(static_cast<std::size_t>(column)).draw)(
            *look, context, rect,
            columns.at(static_cast<std::size_t>(column)).value |
                states.at(static_cast<std::size_t>(row)));
      }
    }
  }
  const gfx::DisplayListRef list = canvas.Finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::RenderToImage(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    EXPECT_IMAGE_SNAPSHOT(*image, "Boxes",
                          {.look = "mac-liquid-glass",
                           .backend = "skia",
                           .scale = scale,
                           .tolerance = test::Tolerance::AntiAliased()});
  }
}

}  // namespace
