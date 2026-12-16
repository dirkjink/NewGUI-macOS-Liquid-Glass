// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The system colors of the macOS look (mac_palette(), NewGUI specification
// 18.10): the measured roles, the accent color, and the look bringing them
// to the application.

#include <libmaclook/mac_look.hpp>

#include <gtest/gtest.h>
#include <libngui/gfx/color.hpp>
#include <libngui/look/look_registry.hpp>
#include <libngui/look/palette.hpp>

#include <cstdint>
#include <optional>
#include <string>

namespace {

using namespace ngui;

gfx::Color rgb(int red, int green, int blue) {
  return gfx::Color::from_rgba8(static_cast<std::uint8_t>(red),
                                static_cast<std::uint8_t>(green),
                                static_cast<std::uint8_t>(blue), 255);
}

TEST(PaletteTest, TheColorsAreMacOSs) {
  // What is tested: mac_palette() light and dark: the window's background,
  //   text, the push button's surface, the check mark's accent, the
  //   selection, links, the title bar's title, and a role macOS was not
  //   measured for (the tool tip's background); is_dark() of both.
  // Success criteria: The measured colors of docs/mac-look-measurements.md
  //   (#FFFFFF / #1E1E1E, #000000 / #FFFFFF, #EBEBEB / #303030,
  //   #0077F9 / #067DFF, #0064E1 / #0059D1, #0068DA / #419CFF, #1F1F1F /
  //   #9A9A9A); the tool tip's background is Haiku's; the light palette is
  //   not dark, the dark one is (rule L15).
  // Why it matters: The palette colors every view that draws itself
  //   (lists, text, documents) and every part the flat look still draws;
  //   NewGUI chooses light or dark and the looks their shades by
  //   look::Palette::is_dark().
  const look::Palette light = maclook::mac_palette(false);
  const look::Palette dark = maclook::mac_palette(true);

  EXPECT_EQ(light.get(look::ColorRole::panel_background), rgb(255, 255, 255));
  EXPECT_EQ(dark.get(look::ColorRole::panel_background), rgb(30, 30, 30));
  EXPECT_EQ(light.get(look::ColorRole::document_text), rgb(0, 0, 0));
  EXPECT_EQ(dark.get(look::ColorRole::document_text), rgb(255, 255, 255));
  EXPECT_EQ(light.get(look::ColorRole::control_background), rgb(235, 235, 235));
  EXPECT_EQ(dark.get(look::ColorRole::control_background), rgb(48, 48, 48));
  EXPECT_EQ(light.get(look::ColorRole::control_mark), rgb(0, 119, 249));
  EXPECT_EQ(dark.get(look::ColorRole::control_mark), rgb(6, 125, 255));
  EXPECT_EQ(light.get(look::ColorRole::list_selected_background),
            rgb(0, 100, 225));
  EXPECT_EQ(dark.get(look::ColorRole::list_selected_background),
            rgb(0, 89, 209));
  EXPECT_EQ(light.get(look::ColorRole::link_text), rgb(0, 104, 218));
  EXPECT_EQ(dark.get(look::ColorRole::link_text), rgb(65, 156, 255));
  EXPECT_EQ(light.get(look::ColorRole::window_text), rgb(31, 31, 31));
  EXPECT_EQ(dark.get(look::ColorRole::window_text), rgb(154, 154, 154));
  EXPECT_EQ(
      light.get(look::ColorRole::tool_tip_background),
      look::Palette::get_default().get(look::ColorRole::tool_tip_background));
  EXPECT_EQ(dark.get(look::ColorRole::tool_tip_background),
            look::Palette::dark().get(look::ColorRole::tool_tip_background));
  EXPECT_FALSE(light.is_dark());
  EXPECT_TRUE(dark.is_dark());
}

TEST(PaletteTest, AnAccentColorTakesTheAccentRoles) {
  // What is tested: mac_palette() light with a green accent (52, 199, 89),
  //   compared with the palette without accent.
  // Success criteria: The check mark, progress, highlight, keyboard focus
  //   and the selected list and menu rows are green; the window's
  //   background, the text and the push button's surface stay.
  // Why it matters: macOS colors checked controls, progress, focus and
  //   selection in the user's accent color; NewGUI hands the system's
  //   accent to the look while the application follows the system.
  const gfx::Color green = rgb(52, 199, 89);
  const look::Palette plain = maclook::mac_palette(false);
  const look::Palette accented = maclook::mac_palette(false, green);

  for (const look::ColorRole which :
       {look::ColorRole::control_mark, look::ColorRole::status_bar,
        look::ColorRole::control_highlight,
        look::ColorRole::keyboard_navigation,
        look::ColorRole::list_selected_background,
        look::ColorRole::menu_selected_background}) {
    EXPECT_EQ(accented.get(which), green) << static_cast<int>(which);
  }
  for (const look::ColorRole which :
       {look::ColorRole::panel_background, look::ColorRole::document_text,
        look::ColorRole::control_background}) {
    EXPECT_EQ(accented.get(which), plain.get(which)) << static_cast<int>(which);
  }
}

TEST(PaletteTest, MacOSsBlueKeepsTheMeasuredColors) {
  // What is tested: mac_palette() light and dark with #007AFF, the accent
  //   macOS reports for its blue and for "multicolor", the default
  //   (mac-reference/accent-colors.txt), against mac_palette() without accent.
  // Success criteria: Both palettes are the same, light and dark: the
  //   check mark #0077F9, the focus #0067F4, the selected row #0064E1 and
  //   the menu's selection #1881EF stay (dark #067DFF, #1AA9FF, #0059D1,
  //   #246CD9).
  // Why it matters: NewGUI hands the look the system's accent on every Mac
  //   that follows the system; with the default blue the look must show
  //   macOS's measured tones, not the bare accent (public contract of
  //   mac_palette(); defect analysis 2026-12-06T14-06-43, finding 1).
  for (const bool dark : {false, true}) {
    EXPECT_EQ(maclook::mac_palette(dark, rgb(0x00, 0x7A, 0xFF)),
              maclook::mac_palette(dark))
        << dark;
  }
}

TEST(PaletteTest, AnotherMacOSAccentTakesMacOSsTones) {
  // What is tested: mac_palette() light and dark with macOS's green as
  //   macOS reports it (#62BA46) and with its purple, whose dark value
  //   differs (#953D96 light, #A550A7 dark).
  // Success criteria: Check mark, progress, highlight and the menu's
  //   selection take the accent as it is; the selected row and the keyboard
  //   focus take macOS's derived tones: green #4DA033 / #4EAB30 light,
  //   #43932A / #8DF56C dark; purple dark #803482 / #DC78DE.
  // Why it matters: macOS does not draw selection and focus in the bare
  //   accent but in tones it derives from it, measured for every accent
  //   on macOS 26 (mac-reference/accent-colors.txt).
  const gfx::Color green = rgb(0x62, 0xBA, 0x46);
  const look::Palette light = maclook::mac_palette(false, green);
  const look::Palette dark = maclook::mac_palette(true, green);
  const look::Palette purple =
      maclook::mac_palette(true, rgb(0xA5, 0x50, 0xA7));

  for (const look::ColorRole which :
       {look::ColorRole::control_mark, look::ColorRole::status_bar,
        look::ColorRole::control_highlight,
        look::ColorRole::menu_selected_background}) {
    EXPECT_EQ(light.get(which), green) << static_cast<int>(which);
    EXPECT_EQ(dark.get(which), green) << static_cast<int>(which);
  }
  EXPECT_EQ(light.get(look::ColorRole::list_selected_background),
            rgb(0x4D, 0xA0, 0x33));
  EXPECT_EQ(light.get(look::ColorRole::keyboard_navigation),
            rgb(0x4E, 0xAB, 0x30));
  EXPECT_EQ(dark.get(look::ColorRole::list_selected_background),
            rgb(0x43, 0x93, 0x2A));
  EXPECT_EQ(dark.get(look::ColorRole::keyboard_navigation),
            rgb(0x8D, 0xF5, 0x6C));
  EXPECT_EQ(purple.get(look::ColorRole::list_selected_background),
            rgb(0x80, 0x34, 0x82));
  EXPECT_EQ(purple.get(look::ColorRole::keyboard_navigation),
            rgb(0xDC, 0x78, 0xDE));
}

TEST(PaletteTest, TheLookBringsItsColorsToTheApplication) {
  // What is tested: Colors() of the macOS look, light and dark, with and
  //   without accent; the macOS look made the current look of the
  //   process's registry, then the previous one again (no application
  //   running, so the colors are the light ones).
  // Success criteria: Colors() gives mac_palette(); while the macOS look is
  //   current, the application's palette (look::Palette::current()) is
  //   mac_palette(false); with the previous look, Haiku's light colors again.
  // Why it matters: Choosing the look "mac-liquid-glass" brings macOS's colors
  //   (specification 18.10); leaving it must not leave them behind.
  const auto look = maclook::create_mac_look();
  const gfx::Color green = rgb(52, 199, 89);
  for (const bool dark : {false, true}) {
    EXPECT_EQ(look->colors(dark, std::nullopt), maclook::mac_palette(dark))
        << dark;
    EXPECT_EQ(look->colors(dark, green), maclook::mac_palette(dark, green))
        << dark;
  }

  static const bool registered =
      maclook::register_mac_look(look::LookRegistry::get_default());
  (void)registered;
  const std::string previous(
      look::LookRegistry::get_default().current()->info().id);
  ASSERT_TRUE(look::LookRegistry::get_default()
                  .set_current(maclook::mac_look_id)
                  .has_value());
  const look::Palette with_mac = look::Palette::current();
  ASSERT_TRUE(
      look::LookRegistry::get_default().set_current(previous).has_value());
  const look::Palette after = look::Palette::current();

  EXPECT_EQ(with_mac, maclook::mac_palette(false));
  EXPECT_EQ(after, look::Palette::get_default());
}

}  // namespace
