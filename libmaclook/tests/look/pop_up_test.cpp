// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The popup button (widgets::MenuField) in the macOS style:
// draw_menu_field_frame() and draw_menu_field_background(), as recorded drawing
// commands and rendered by Skia against the reference images of mac-reference/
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
#include <libngui/interface_defs.hpp>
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
  // What is tested: draw_menu_field_frame() normal and focused, and the
  //   rectangle it leaves; draw_menu_field_background() with and without the
  //   popup marker, and the overload for a menu bar's fields (borders,
  //   no marker).
  // Success criteria: The frame draws nothing without the focus and a ring
  //   with it, and shrinks the rectangle by 3 on each side as the push
  //   button's; the background fills one rounded rectangle and, with the
  //   marker, strokes the two chevrons of the double arrow, without it none.
  // Why it matters: widgets::MenuField draws the frame around its menu bar and
  // the
  //   bar its background; the double arrow says that a click opens a list
  //   to choose from, which a bar without marker must not claim.
  const auto look = maclook::create_mac_look();
  const look::Palette palette = maclook::mac_palette(false);
  const gfx::Color base = palette.get(look::ColorRole::control_background);
  const auto recorded = [&](auto draw) {
    gfx::Canvas canvas({0, 0, 120, 40});
    const gfx::extension::Caps caps;
    look::DrawContext context{.canvas = canvas,
                              .caps = caps,
                              .palette = palette,
                              .text = text::TextSystem::get_default(),
                              .scale = 1};
    draw(context);
    return gfx::dump_text(*canvas.finish());
  };

  gfx::Rect framed{0, 0, 100, 28};
  const std::string plain_frame = recorded([&](look::DrawContext& context) {
    look->draw_menu_field_frame(context, framed, base, base, {});
  });
  const std::string focused_frame = recorded([&](look::DrawContext& context) {
    gfx::Rect rect{0, 0, 100, 28};
    look->draw_menu_field_frame(context, rect, base, base,
                                look::ControlState::focused);
  });
  const std::string marked = recorded([&](look::DrawContext& context) {
    gfx::Rect rect{0, 0, 94, 24};
    look->draw_menu_field_background(context, rect, base, true, {});
  });
  const std::string unmarked = recorded([&](look::DrawContext& context) {
    gfx::Rect rect{0, 0, 94, 24};
    look->draw_menu_field_background(context, rect, base, false, {});
  });
  const std::string bar_field = recorded([&](look::DrawContext& context) {
    gfx::Rect rect{0, 0, 94, 24};
    look->draw_menu_field_background(context, rect, base, {},
                                     look::all_borders);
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
  // What is tested: The three overloads of draw_button_with_pop_up_background()
  //   (a widgets::Button with a menu), normal, as the default button and
  //   disabled; the overload with a radius per corner with two of them 0.
  // Success criteria: Each fills the push button's bezel (one rounded
  //   rectangle, 6 at the corners) and strokes one chevron pointing down,
  //   in the control text's color, white on the default button and at 30 %
  //   disabled (popup-disabled.*.2x.png); corners the caller makes square stay
  //   square.
  // Why it matters: macOS's pull-down button is a push button with one
  //   chevron; the double arrow belongs to the popup button, which shows
  //   its choice.
  const auto look = maclook::create_mac_look();
  const look::Palette palette = maclook::mac_palette(false);
  const gfx::Color base = palette.get(look::ColorRole::control_background);
  const auto recorded = [&](auto draw) {
    gfx::Canvas canvas({0, 0, 120, 40});
    const gfx::extension::Caps caps;
    look::DrawContext context{.canvas = canvas,
                              .caps = caps,
                              .palette = palette,
                              .text = text::TextSystem::get_default(),
                              .scale = 1};
    draw(context);
    return gfx::dump_text(*canvas.finish());
  };
  const auto pull_down = [&](look::ControlStateFlags flags) {
    return recorded([&](look::DrawContext& context) {
      gfx::Rect rect{0, 0, 94, 24};
      look->draw_button_with_pop_up_background(context, rect, base, flags,
                                               look::all_borders,
                                               layout::Orientation::horizontal);
    });
  };
  const std::string normal = pull_down({});
  const std::string default_button =
      pull_down(look::ControlState::default_button);
  const std::string disabled = pull_down(look::ControlState::disabled);
  const std::string radius = recorded([&](look::DrawContext& context) {
    gfx::Rect rect{0, 0, 94, 24};
    look->draw_button_with_pop_up_background(context, rect, 4, base, {},
                                             look::all_borders,
                                             layout::Orientation::horizontal);
  });
  const std::string corners = recorded([&](look::DrawContext& context) {
    gfx::Rect rect{0, 0, 94, 24};
    look->draw_button_with_pop_up_background(context, rect, 4, 0, 4, 0, base,
                                             {}, look::all_borders,
                                             layout::Orientation::horizontal);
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
      const look::Palette palette = maclook::mac_palette(dark);
      gfx::Canvas canvas(
          {0, 0, to_points(expected->width()), to_points(expected->height())});
      const gfx::extension::Caps caps;
      look::DrawContext context{.canvas = canvas,
                                .caps = caps,
                                .palette = palette,
                                .text = text::TextSystem::get_default(),
                                .scale = 2};
      gfx::Rect rect{12, 12, 106, 36};
      look->draw_menu_field_background(
          context, rect, palette.get(look::ColorRole::control_background), true,
          disabled ? look::ControlStateFlags{look::ControlState::disabled}
                   : look::ControlStateFlags{});
      gfx::SkiaBackend backend;
      const auto image = test::render_to_image(backend, *canvas.finish(), 2,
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
  //   widgets::MenuField draws them, rendered by Skia at scale 1 and 2 against
  //   PopUpTest_PopUps.mac-liquid-glass.{light,dark}.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference images show one popup button; the
  //   snapshot pins the focus ring, the disabled arrow and the field
  //   without marker.
  const auto look = maclook::create_mac_look();
  struct PopUpRow {
    look::ControlStateFlags flags;
    bool marker = false;
  };
  const auto states = std::to_array<PopUpRow>(
      {{.flags = {}, .marker = true},
       {.flags = look::ControlState::focused, .marker = true},
       {.flags = look::ControlState::disabled, .marker = true},
       {.flags = {}, .marker = false}});
  gfx::Canvas canvas({0, 0, 2 * 130, 4 * 36});
  const gfx::extension::Caps caps;
  for (int scheme = 0; scheme < 2; scheme++) {
    const look::Palette palette = maclook::mac_palette(scheme != 0);
    look::DrawContext context{.canvas = canvas,
                              .caps = caps,
                              .palette = palette,
                              .text = text::TextSystem::get_default(),
                              .scale = 1};
    const float left = static_cast<float>(scheme) * 130.0F;
    const gfx::Color base = palette.get(look::ColorRole::control_background);
    canvas.fill_rect({left, 0, left + 130, 4 * 36},
                     {.color = palette.get(look::ColorRole::panel_background)});
    for (int row = 0; row < 4; row++) {
      const float top = static_cast<float>(row) * 36.0F;
      gfx::Rect rect{left + 16, top + 4, left + 114, top + 32};
      look->draw_menu_field_frame(
          context, rect, base, base,
          states.at(static_cast<std::size_t>(row)).flags);
      look->draw_menu_field_background(
          context, rect, base, states.at(static_cast<std::size_t>(row)).marker,
          states.at(static_cast<std::size_t>(row)).flags);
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
          "PopUps",
          {.look = "mac-liquid-glass",
           .scheme = dark_half ? "dark" : "light",
           .backend = "skia",
           .scale = scale,
           .tolerance = test::Tolerance::anti_aliased()});
    }
  }
}

}  // namespace
