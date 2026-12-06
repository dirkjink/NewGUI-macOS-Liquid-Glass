/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


// The system colors of the macOS look (MacPalette(), NewGUI specification
// 18.10): the measured roles, the accent color, and the look bringing them
// to the application.


#include <maclook/MacLook.h>

#include <optional>
#include <string>

#include <gtest/gtest.h>

#include <ngui/LookRegistry.h>
#include <ngui/Palette.h>


namespace {


using namespace ngui;


gfx::Color
Rgb(int red, int green, int blue)
{
	return gfx::Color::FromRgba8(static_cast<std::uint8_t>(red),
		static_cast<std::uint8_t>(green), static_cast<std::uint8_t>(blue), 255);
}


TEST(PaletteTest, TheColorsAreMacOSs)
{
	// What is tested: MacPalette() light and dark: the window's background,
	//   text, the push button's surface, the check mark's accent, the
	//   selection, links, the title bar's title, and a role macOS was not
	//   measured for (the tool tip's background); IsDark() of both.
	// Success criteria: The measured colors of docs/mac-look-masse.md
	//   (#FFFFFF / #1E1E1E, #000000 / #FFFFFF, #EBEBEB / #303030,
	//   #0077F9 / #067DFF, #0064E1 / #0059D1, #0068DA / #419CFF, #1F1F1F /
	//   #9A9A9A); the tool tip's background is Haiku's; the light palette is
	//   not dark, the dark one is (rule L15).
	// Why it matters: The palette colors every view that draws itself
	//   (lists, text, documents) and every part the flat look still draws;
	//   NewGUI chooses light or dark and the looks their shades by
	//   Palette::IsDark().
	const Palette light = maclook::MacPalette(false);
	const Palette dark = maclook::MacPalette(true);

	EXPECT_EQ(light.Get(BColorWhich::PanelBackground), Rgb(255, 255, 255));
	EXPECT_EQ(dark.Get(BColorWhich::PanelBackground), Rgb(30, 30, 30));
	EXPECT_EQ(light.Get(BColorWhich::DocumentText), Rgb(0, 0, 0));
	EXPECT_EQ(dark.Get(BColorWhich::DocumentText), Rgb(255, 255, 255));
	EXPECT_EQ(light.Get(BColorWhich::ControlBackground), Rgb(235, 235, 235));
	EXPECT_EQ(dark.Get(BColorWhich::ControlBackground), Rgb(48, 48, 48));
	EXPECT_EQ(light.Get(BColorWhich::ControlMark), Rgb(0, 119, 249));
	EXPECT_EQ(dark.Get(BColorWhich::ControlMark), Rgb(6, 125, 255));
	EXPECT_EQ(light.Get(BColorWhich::ListSelectedBackground), Rgb(0, 100, 225));
	EXPECT_EQ(dark.Get(BColorWhich::ListSelectedBackground), Rgb(0, 89, 209));
	EXPECT_EQ(light.Get(BColorWhich::LinkText), Rgb(0, 104, 218));
	EXPECT_EQ(dark.Get(BColorWhich::LinkText), Rgb(65, 156, 255));
	EXPECT_EQ(light.Get(BColorWhich::WindowText), Rgb(31, 31, 31));
	EXPECT_EQ(dark.Get(BColorWhich::WindowText), Rgb(154, 154, 154));
	EXPECT_EQ(light.Get(BColorWhich::ToolTipBackground),
		Palette::Default().Get(BColorWhich::ToolTipBackground));
	EXPECT_EQ(dark.Get(BColorWhich::ToolTipBackground),
		Palette::Dark().Get(BColorWhich::ToolTipBackground));
	EXPECT_FALSE(light.IsDark());
	EXPECT_TRUE(dark.IsDark());
}


TEST(PaletteTest, AnAccentColorTakesTheAccentRoles)
{
	// What is tested: MacPalette() light with a green accent (52, 199, 89),
	//   compared with the palette without accent.
	// Success criteria: The check mark, progress, highlight, keyboard focus
	//   and the selected list and menu rows are green; the window's
	//   background, the text and the push button's surface stay.
	// Why it matters: macOS colors checked controls, progress, focus and
	//   selection in the user's accent color; NewGUI hands the system's
	//   accent to the look while the application follows the system.
	const gfx::Color green = Rgb(52, 199, 89);
	const Palette plain = maclook::MacPalette(false);
	const Palette accented = maclook::MacPalette(false, green);

	for (const BColorWhich which : {BColorWhich::ControlMark, BColorWhich::StatusBar,
			BColorWhich::ControlHighlight, BColorWhich::KeyboardNavigation,
			BColorWhich::ListSelectedBackground, BColorWhich::MenuSelectedBackground}) {
		EXPECT_EQ(accented.Get(which), green) << static_cast<int>(which);
	}
	for (const BColorWhich which : {BColorWhich::PanelBackground, BColorWhich::DocumentText,
			BColorWhich::ControlBackground}) {
		EXPECT_EQ(accented.Get(which), plain.Get(which)) << static_cast<int>(which);
	}
}


TEST(PaletteTest, TheLookBringsItsColorsToTheApplication)
{
	// What is tested: Colors() of the macOS look, light and dark, with and
	//   without accent; the macOS look made the current look of the
	//   process's registry, then the previous one again (no application
	//   running, so the colors are the light ones).
	// Success criteria: Colors() gives MacPalette(); while the macOS look is
	//   current, the application's palette (Palette::Current()) is
	//   MacPalette(false); with the previous look, Haiku's light colors again.
	// Why it matters: Choosing the look "mac-liquid-glass" brings macOS's colors
	//   (specification 18.10); leaving it must not leave them behind.
	const auto look = maclook::CreateMacLook();
	const gfx::Color green = Rgb(52, 199, 89);
	for (const bool dark : {false, true}) {
		EXPECT_EQ(look->Colors(dark, std::nullopt), maclook::MacPalette(dark)) << dark;
		EXPECT_EQ(look->Colors(dark, green), maclook::MacPalette(dark, green)) << dark;
	}

	static const bool registered = maclook::RegisterMacLook(LookRegistry::Default());
	(void)registered;
	const std::string previous(LookRegistry::Default().Current()->Info().id);
	ASSERT_TRUE(LookRegistry::Default().SetCurrent(maclook::kMacLookId).has_value());
	const Palette withMac = Palette::Current();
	ASSERT_TRUE(LookRegistry::Default().SetCurrent(previous).has_value());
	const Palette after = Palette::Current();

	EXPECT_EQ(withMac, maclook::MacPalette(false));
	EXPECT_EQ(after, Palette::Default());
}


} // namespace
