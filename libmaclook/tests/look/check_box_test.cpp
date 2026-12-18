// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The check box and the radio button in the macOS style: draw_check_box() and
// draw_radio_button(), as recorded drawing commands and rendered by Skia
// against the reference images of mac-reference/
// (docs/mac-look-measurements.md).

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
#include <libngui/look/control_look.hpp>
#include <libngui/look/palette.hpp>
#include <libngui/test/gtest.hpp>
#include <libngui/test/image.hpp>
#include <libngui/test/image_compare.hpp>
#include <libngui/test/render.hpp>
#include <libngui/text/text_system.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>

namespace {

using namespace ngui;
using namespace maclook_test;

const gfx::Color base =
    look::Palette::light().get(look::ColorRole::panel_background);

// A drawing method of a box control: draw_check_box() or draw_radio_button().
using BoxDraw = std::function<void(const look::ControlLook&, look::DrawContext&,
                                   gfx::Rect&, look::ControlStateFlags)>;

const BoxDraw check_box = [](const look::ControlLook& look,
                             look::DrawContext& context, gfx::Rect& rect,
                             look::ControlStateFlags flags) {
  look.draw_check_box(context, rect, base, flags);
};
const BoxDraw radio_button = [](const look::ControlLook& look,
                                look::DrawContext& context, gfx::Rect& rect,
                                look::ControlStateFlags flags) {
  look.draw_radio_button(context, rect, base, flags);
};

// The drawing commands \a draw records for \a flags in \a rect, as text, and
// the rectangle it leaves.
std::string recorded(const BoxDraw& draw, look::ControlStateFlags flags,
                     gfx::Rect& rect) {
  const auto look = maclook::create_mac_look();
  gfx::Canvas canvas({0, 0, 40, 40});
  const gfx::extension::Caps caps;
  const look::Palette palette = maclook::mac_palette(false);
  look::DrawContext context{.canvas = canvas,
                            .caps = caps,
                            .palette = palette,
                            .text = text::TextSystem::get_default(),
                            .scale = 1};
  draw(*look, context, rect, flags);
  return gfx::dump_text(*canvas.finish());
}

TEST(CheckBoxTest, TheBoxIsTheLargestSquareInTheMiddle) {
  // What is tested: draw_check_box() and draw_radio_button() in a rectangle of
  //   20 x 16 at (2, 4), normal and focused.
  // Success criteria: Both leave the square of 16 in the middle of the
  //   rectangle, [4, 4, 20, 20], focused as well.
  // Why it matters: widgets::CheckBox and widgets::RadioButton hand the look a
  // box made
  //   from the font's ascent, which need not be square; a box stretched to
  //   it would make the radio button an ellipse. The focus must not change
  //   the box's size, or the control would jump when it takes the keyboard.
  for (const BoxDraw* draw : {&check_box, &radio_button}) {
    for (const look::ControlStateFlags flags :
         {look::ControlStateFlags{},
          look::ControlStateFlags{look::ControlState::focused}}) {
      gfx::Rect rect{2, 4, 22, 20};
      (void)recorded(*draw, flags, rect);
      EXPECT_EQ(rect, (gfx::Rect{4, 4, 20, 20})) << flags.raw();
    }
  }
}

TEST(CheckBoxTest, TheMarkShowsTheValue) {
  // What is tested: What draw_check_box() draws off, on and mixed, and
  //   draw_radio_button() off and on, in a box of 16.
  // Success criteria: Off only the box; on a check mark (a stroked polyline)
  //   or a dot (an ellipse); mixed a bar (a second rounded rectangle) and no
  //   check mark.
  // Why it matters: The mark is the value of the control; a mixed check box
  //   drawn with a check mark would show a partial selection as a full one.
  const auto commands = [](const BoxDraw& draw, look::ControlStateFlags flags) {
    gfx::Rect rect{0, 0, 16, 16};
    return recorded(draw, flags, rect);
  };

  const std::string off = commands(check_box, {});
  const std::string on = commands(check_box, look::ControlState::activated);
  const std::string mixed =
      commands(check_box, look::ControlState::partially_activated);
  EXPECT_EQ(off.find("StrokePolyline"), std::string::npos) << off;
  EXPECT_NE(on.find("StrokePolyline"), std::string::npos) << on;
  EXPECT_EQ(mixed.find("StrokePolyline"), std::string::npos) << mixed;
  EXPECT_NE(mixed.find("FillRRect", mixed.find("FillRRect") + 1),
            std::string::npos)
      << mixed;

  const std::string radio_off = commands(radio_button, {});
  const std::string radio_on =
      commands(radio_button, look::ControlState::activated);
  EXPECT_EQ(radio_off.find("FillEllipse"), std::string::npos) << radio_off;
  EXPECT_NE(radio_on.find("FillEllipse"), std::string::npos) << radio_on;
}

TEST(CheckBoxTest, OnlyAnEnabledBoxShowsTheFocus) {
  // What is tested: draw_check_box() and draw_radio_button() focused, and
  //   focused but disabled.
  // Success criteria: Focused, the box filled whole and a ring from 3
  //   outside it to 0.5 inside it (desktop-fokus3-checkbox.*.png, -radio),
  //   none when also disabled. mark_focus_insets() keeps 3 around the box
  //   at NewGUI's 12 points (macOS's 3 at 13, rounded up).
  // Why it matters: The ring tells which control the keyboard acts on; a
  //   disabled control cannot take the keyboard. macOS's ring lies outside
  //   the box; NewGUI keeps room for it there.
  const auto look = maclook::create_mac_look();
  EXPECT_EQ(look->mark_focus_insets(text::TextSystem::get_default()),
            (look::Insets{3, 3, 3, 3}));
  for (const BoxDraw* draw : {&check_box, &radio_button}) {
    gfx::Rect rect{4, 4, 20, 20};
    const std::string focused =
        recorded(*draw, look::ControlState::focused, rect);
    const std::string disabled = recorded(
        *draw, look::ControlState::focused | look::ControlState::disabled,
        rect);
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
  look::ControlStateFlags flags;
};

const auto reference_boxes = std::to_array<ReferenceBox>({
    {.name = "checkbox-off", .draw = &check_box, .flags = {}},
    {.name = "checkbox-on",
     .draw = &check_box,
     .flags = look::ControlState::activated},
    {.name = "checkbox-mixed",
     .draw = &check_box,
     .flags = look::ControlState::partially_activated},
    {.name = "checkbox-disabled",
     .draw = &check_box,
     .flags = look::ControlState::activated | look::ControlState::disabled},
    {.name = "radio-off", .draw = &radio_button, .flags = {}},
    {.name = "radio-on",
     .draw = &radio_button,
     .flags = look::ControlState::activated},
    {.name = "checkbox-off-pressed",
     .draw = &check_box,
     .flags = look::ControlState::clicked},
    {.name = "checkbox-on-pressed",
     .draw = &check_box,
     .flags = look::ControlState::activated | look::ControlState::clicked},
    {.name = "radio-on-pressed",
     .draw = &radio_button,
     .flags = look::ControlState::activated | look::ControlState::clicked},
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
    const look::Palette palette = maclook::mac_palette(dark);
    for (const ReferenceBox& reference : reference_boxes) {
      const std::string file =
          std::string(reference.name) + (dark ? ".dark" : ".light") + ".2x.png";
      SCOPED_TRACE(file);
      const auto expected = read_reference(file);
      ASSERT_TRUE(expected.has_value()) << expected.error().message;
      const PixelBox box = control_box(*expected, true);
      ASSERT_EQ(box.x1 - box.x0, 32);
      ASSERT_EQ(box.y1 - box.y0, 32);

      const float width = to_points(expected->width());
      const float height = to_points(expected->height());
      gfx::Canvas canvas({0, 0, width, height});
      const gfx::extension::Caps caps;
      look::DrawContext context{.canvas = canvas,
                                .caps = caps,
                                .palette = palette,
                                .text = text::TextSystem::get_default(),
                                .scale = 2};
      gfx::Rect rect{to_points(box.x0), to_points(box.y0), to_points(box.x1),
                     to_points(box.y1)};
      (*reference.draw)(*look, context, rect, reference.flags);
      gfx::SkiaBackend backend;
      const auto image = test::render_to_image(backend, *canvas.finish(), 2,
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
  //   CheckBoxTest_Boxes.mac-liquid-glass.{light,dark}.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference images cover six states; the snapshot pins
  //   all twenty, the focus ring and the states not measured (pressed,
  //   disabled off) included, in every change to the look, to NewGUI or to
  //   Skia.
  const auto look = maclook::create_mac_look();
  struct Column {
    const BoxDraw* draw;
    look::ControlStateFlags value;
  };
  const auto columns = std::to_array<Column>(
      {{.draw = &check_box, .value = {}},
       {.draw = &check_box, .value = look::ControlState::activated},
       {.draw = &check_box, .value = look::ControlState::partially_activated},
       {.draw = &radio_button, .value = {}},
       {.draw = &radio_button, .value = look::ControlState::activated}});
  const auto states =
      std::to_array<look::ControlStateFlags>({{},
                                              look::ControlState::clicked,
                                              look::ControlState::focused,
                                              look::ControlState::disabled});

  gfx::Canvas canvas({0, 0, 5 * 24, 2 * 4 * 24});
  const gfx::extension::Caps caps;
  for (int scheme = 0; scheme < 2; scheme++) {
    const look::Palette palette = maclook::mac_palette(scheme != 0);
    look::DrawContext context{.canvas = canvas,
                              .caps = caps,
                              .palette = palette,
                              .text = text::TextSystem::get_default(),
                              .scale = 1};
    const float top = static_cast<float>(scheme) * 4 * 24.0F;
    canvas.fill_rect(
        {0, top, 5 * 24, top + (4 * 24)},
        {.color = scheme == 0 ? gfx::Color{1, 1, 1, 1}
                              : gfx::Color::from_rgba8(0x1E, 0x1E, 0x1E, 255)});
    for (int row = 0; row < 4; row++) {
      const float row_top = top + (static_cast<float>(row) * 24.0F);
      for (int column = 0; column < 5; column++) {
        const float left = static_cast<float>(column) * 24.0F;
        gfx::Rect rect{left + 4, row_top + 4, left + 20, row_top + 20};
        (*columns.at(static_cast<std::size_t>(column)).draw)(
            *look, context, rect,
            columns.at(static_cast<std::size_t>(column)).value |
                states.at(static_cast<std::size_t>(row)));
      }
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
          "Boxes",
          {.look = "mac-liquid-glass",
           .scheme = dark_half ? "dark" : "light",
           .backend = "skia",
           .scale = scale,
           .tolerance = test::Tolerance::anti_aliased()});
    }
  }
}

}  // namespace
