/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


// The open menu in the macOS style: MenuCornerRadius(), DrawMenuBackground()
// and DrawMenuItemBackground(), as recorded drawing commands and rendered by
// Skia against the reference images of mac-reference/
// (docs/mac-look-masse.md).


#include <maclook/MacLook.h>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>

#include <gtest/gtest.h>

#include <ngui/Palette.h>
#include <ngui/gfx/Canvas.h>
#include <ngui/gfx/Dump.h>
#include <ngui/gfx/SkiaBackend.h>
#include <ngui/test/GTest.h>
#include <ngui/test/Image.h>
#include <ngui/test/Render.h>

#include "Reference.h"


namespace {


using namespace ngui;
using namespace maclook_test;


TEST(MenuTest, TheMenuIsRoundedAndItsSelectionToo)
{
	// What is tested: MenuCornerRadius(); DrawMenuBackground() of a menu of
	//   135 x 117, light and dark; DrawMenuItemBackground() of a row of 24
	//   activated (the selected item) and not.
	// Success criteria: The menu's corners are rounded 13; its background is
	//   the menu color in a rounded rectangle of 13 with an edge of 1 around
	//   it, and the rectangle shrinks by the edge. The edge is one ring dark;
	//   light, a ring of 0.5 (black at 20 %) and a white one of 0.5 inside it
	//   (mac-reference/screenshots/menu.light.png). The selected row is a
	//   rounded rectangle of 7, 5 in from the menu's sides, in the selection
	//   color; a row that is not selected draws nothing.
	// Why it matters: macOS rounds its menus and their selected row; NewGUI
	//   rounds the menu's popup by MenuCornerRadius() (specification 18.16).
	const auto look = maclook::CreateMacLook();
	const Palette palette = maclook::MacPalette(false);
	const Palette darkPalette = maclook::MacPalette(true);
	const auto recorded = [&](auto draw, const Palette& in) {
		gfx::Canvas canvas({0, 0, 140, 120});
		const gfx::Caps caps;
		DrawContext context{canvas, caps, in, TextSystem::Default(), 1};
		draw(context);
		return gfx::DumpText(*canvas.Finish());
	};
	gfx::Rect menu{0, 0, 135, 117};
	const std::string background = recorded([&](DrawContext& context) {
		look->DrawMenuBackground(context, menu, {}, {}, kAllBorders);
	}, palette);
	gfx::Rect darkMenu{0, 0, 135, 117};
	const std::string darkBackground = recorded([&](DrawContext& context) {
		look->DrawMenuBackground(context, darkMenu, {}, {}, kAllBorders);
	}, darkPalette);
	const auto count = [](const std::string& dump, const std::string& what) {
		int found = 0;
		for (std::size_t at = dump.find(what); at != std::string::npos;
				at = dump.find(what, at + 1))
			found++;
		return found;
	};
	const std::string selected = recorded([&](DrawContext& context) {
		gfx::Rect row{0, 29, 135, 53};
		look->DrawMenuItemBackground(context, row, {}, ControlState::Activated, kAllBorders);
	}, palette);
	const std::string plain = recorded([&](DrawContext& context) {
		gfx::Rect row{0, 29, 135, 53};
		look->DrawMenuItemBackground(context, row, {}, {}, kAllBorders);
	}, palette);

	EXPECT_EQ(look->MenuCornerRadius(), 13);
	EXPECT_NE(background.find("FillRRect rrect=[0 0 135 117] radii=(13 13 13 13)"),
		std::string::npos) << background;
	EXPECT_EQ(count(background, "FillRing"), 2) << background;
	EXPECT_NE(background.find("[0.5 0.5 134.5 116.5] radii=(12.5 12.5 12.5 12.5)"),
		std::string::npos) << background;
	EXPECT_EQ(count(darkBackground, "FillRing"), 1) << darkBackground;
	EXPECT_EQ(menu, (gfx::Rect{1, 1, 134, 116}));
	EXPECT_EQ(darkMenu, menu);
	EXPECT_NE(selected.find("FillRRect rrect=[5 29 130 53] radii=(7 7 7 7)"),
		std::string::npos) << selected;
	EXPECT_EQ(plain.find("Fill"), std::string::npos) << plain;
}


TEST(MenuTest, OverAMaterialOnlyTheEdgeIsDrawn)
{
	// What is tested: MaterialTint() for a menu (the only material);
	//   DrawMenuBackground() of a menu of 135 x 117, light and dark, with
	//   DrawContext::materials (the window system draws macOS's material
	//   behind the menu, NewGUI specification 18.20).
	// Success criteria: A menu wants a material, with a tint that draws
	//   nothing (alpha 0). Over it the background fills nothing: no rounded
	//   rectangle of 13, only the edge, two rings light and one dark, and the
	//   rectangle still shrinks by the edge.
	// Why it matters: macOS's menus are its material, which blurs what lies
	//   behind them; an opaque fill of the look would hide it.
	const auto look = maclook::CreateMacLook();
	const auto recorded = [&](gfx::Rect& menu, bool dark) {
		const Palette palette = maclook::MacPalette(dark);
		gfx::Canvas canvas({0, 0, 140, 120});
		const gfx::Caps caps;
		DrawContext context{canvas, caps, palette, TextSystem::Default(), 1, nullptr, true};
		look->DrawMenuBackground(context, menu, {}, {}, kAllBorders);
		return gfx::DumpText(*canvas.Finish());
	};
	const auto count = [](const std::string& dump, const std::string& what) {
		int found = 0;
		for (std::size_t at = dump.find(what); at != std::string::npos;
				at = dump.find(what, at + 1))
			found++;
		return found;
	};
	gfx::Rect menu{0, 0, 135, 117};
	const std::string light = recorded(menu, false);
	gfx::Rect darkMenu{0, 0, 135, 117};
	const std::string dark = recorded(darkMenu, true);

	const std::optional<gfx::Color> tint = look->MaterialTint(Material::Menu,
		maclook::MacPalette(false));
	ASSERT_TRUE(tint.has_value());
	EXPECT_EQ(tint->a, 0);
	EXPECT_EQ(light.find("FillRRect"), std::string::npos) << light;
	EXPECT_EQ(count(light, "FillRing"), 2) << light;
	EXPECT_EQ(dark.find("FillRRect"), std::string::npos) << dark;
	EXPECT_EQ(count(dark, "FillRing"), 1) << dark;
	EXPECT_EQ(menu, (gfx::Rect{1, 1, 134, 116}));
	EXPECT_EQ(darkMenu, menu);
}


TEST(MenuTest, TheSelectedRowMatchesTheReferenceImages)
{
	// What is tested: The selected row "Second" of macOS 26's menu
	//   (mac-reference/menu.*.2x.png: a menu of 135 x 117, the row from
	//   y = 29 to 53), light and dark, rendered by Skia at scale 2, compared
	//   in the row and 2 points around it except its label and shortcut,
	//   which the menu item draws; the reference, transparent beside the
	//   row, put over white first.
	// Success criteria: At least 97 % of the compared pixels are within 6 of
	//   the reference in every component. Measured: 98.6 % light and dark;
	//   the rest are the row's rounded ends, which macOS rounds as a
	//   continuous curve.
	// Why it matters: The reference images are what the look imitates; this
	//   ties the selection's place, radius and color to them.
	const auto look = maclook::CreateMacLook();
	for (const bool dark : {false, true}) {
		const std::string file = std::string("menu") + (dark ? ".dark" : ".light") + ".2x.png";
		SCOPED_TRACE(file);
		const auto expected = ReadReference(file);
		ASSERT_TRUE(expected.has_value()) << expected.error().message;
		const Palette palette = maclook::MacPalette(dark);
		gfx::Canvas canvas({0, 0, expected->Width() / 2.0f, expected->Height() / 2.0f});
		const gfx::Caps caps;
		DrawContext context{canvas, caps, palette, TextSystem::Default(), 2};
		gfx::Rect row{0, 29, 135, 53};
		look->DrawMenuItemBackground(context, row, {}, ControlState::Activated, kAllBorders);
		gfx::SkiaBackend backend;
		// the reference is transparent beside the row: both over white
		const auto image = test::RenderToImage(backend, *canvas.Finish(), 2, {1, 1, 1, 1});
		ASSERT_TRUE(image.has_value()) << image.error().message;
		test::Image overWhite = *expected;
		for (std::int32_t y = 0; y < overWhite.Height(); y++) {
			for (std::int32_t x = 0; x < overWhite.Width(); x++) {
				const test::Rgba8 pixel = overWhite.At(x, y);
				const auto over = [&pixel](std::uint8_t color) {
					return static_cast<std::uint8_t>((color * pixel.a + 255 * (255 - pixel.a)) / 255);
				};
				overWhite.Set(x, y, {over(pixel.r), over(pixel.g), over(pixel.b), 255});
			}
		}

		const Agreement agreement = Compare(*image, overWhite, 6,
			[](std::int32_t x, std::int32_t y) {
				const bool label = x >= 30 && x < 250 && y >= 60 && y < 104;
				return y >= 54 && y < 110 && !label;
			});
		EXPECT_TRUE(agreement.AtLeast(97))
			<< agreement.matching << " of " << agreement.compared;
	}
}


TEST(MenuTest, ItsShadowMatchesTheScreenshots)
{
	// What is tested: MenuShadowInsets(); DrawMenuShadow() and
	//   DrawMenuBackground() of a menu as macOS 26 showed it over a window
	//   (mac-reference/screenshots/menu.light.png, menu-dark.png, 2x: the
	//   menu from (311, 483) to (593, 671)), light and dark, rendered by Skia
	//   at scale 2 on the window's color, compared where the window below is
	//   plain: 15 points below the menu and 23 right of it.
	// Success criteria: The shadow reaches 14 above, 17 beside and 20 below
	//   the menu. At least 93 % of the compared pixels are within 6 of the
	//   screenshot in every component. Measured: 96.1 % light and 96.6 %
	//   dark; the rest is the shadow's tail, which macOS blurs and the look
	//   draws in 16 rings.
	// Why it matters: macOS's menus cast a soft shadow, stronger below them;
	//   NewGUI makes the menu's popup larger for it (specification 18.16).
	const auto look = maclook::CreateMacLook();
	EXPECT_EQ(look->MenuShadowInsets(), (Insets{17, 14, 17, 20}));
	for (const bool dark : {false, true}) {
		const std::string file = dark ? "menu-dark.png" : "menu.light.png";
		SCOPED_TRACE(file);
		const auto screenshot = ReadReference("screenshots/" + file);
		ASSERT_TRUE(screenshot.has_value()) << screenshot.error().message;
		// the part from (300, 470), 350 x 230 pixels
		test::Image expected(350, 230);
		for (std::int32_t y = 0; y < 230; y++) {
			for (std::int32_t x = 0; x < 350; x++)
				expected.Set(x, y, screenshot->At(300 + x, 470 + y));
		}
		const Palette palette = maclook::MacPalette(dark);
		gfx::Canvas canvas({0, 0, 175, 115});
		const gfx::Caps caps;
		DrawContext context{canvas, caps, palette, TextSystem::Default(), 2};
		gfx::Rect menu{5.5f, 6.5f, 146.5f, 100.5f};
		look->DrawMenuShadow(context, menu);
		look->DrawMenuBackground(context, menu, {}, {}, kAllBorders);
		gfx::SkiaBackend backend;
		// on the window's color, taken right of the menu
		const test::Rgba8 window = expected.At(340, 90);
		const auto image = test::RenderToImage(backend, *canvas.Finish(), 2,
			gfx::Color::FromRgba8(window.r, window.g, window.b, 255));
		ASSERT_TRUE(image.has_value()) << image.error().message;

		const Agreement agreement = Compare(*image, expected, 6,
			[](std::int32_t x, std::int32_t y) {
				const bool below = x >= 11 && x < 293 && y >= 201 && y < 230;
				const bool right = x >= 293 && x < 340 && y >= 75 && y < 120;
				return below || right;
			});
		EXPECT_TRUE(agreement.AtLeast(93))
			<< agreement.matching << " of " << agreement.compared;
	}
}


TEST(MenuTest, TheItemsHaveMacOSsRowsAndCheckMark)
{
	// What is tested: MenuItemMargins() with NewGUI's placeholder font (a
	//   line of 12); DrawMenuItemMark() of the item "Erster" as macOS 26
	//   showed it (mac-reference/screenshots/menu.light.png, 2x: the menu's
	//   outer edge at x = 311, the row's middle at y = 517.5), rendered by
	//   Skia at scale 2 on the menu's color in the label's (#232323),
	//   compared in the 40 x 40 pixels around the mark.
	// Success criteria: The label 25.5 in, the row 24 high (a line of 12, 5
	//   above and 6 below, a point between the rows), the right margin
	//   Haiku's. Where either image has ink (60 darker than the menu), at
	//   least 78 % of the pixels within 24 of the screenshot in every
	//   component. Measured: 80.3 %; the rest is the edge of macOS's glyph,
	//   which the look draws as a polyline.
	// Why it matters: macOS's menus have a column for the check mark inside
	//   the menu; with Haiku's margin the mark lay on the menu's rounded edge
	//   (docs/desktop-test-macos.md).
	const auto look = maclook::CreateMacLook();
	const Insets margins = look->MenuItemMargins(TextSystem::Default());
	EXPECT_EQ(margins.left, 25.5f);
	EXPECT_EQ(margins.top + margins.bottom, 11);
	EXPECT_EQ(margins.top, 5);
	const auto screenshot = ReadReference("screenshots/menu.light.png");
	ASSERT_TRUE(screenshot.has_value()) << screenshot.error().message;
	// the part from (320, 498), 40 x 40 pixels
	test::Image expected(40, 40);
	for (std::int32_t y = 0; y < 40; y++) {
		for (std::int32_t x = 0; x < 40; x++)
			expected.Set(x, y, screenshot->At(320 + x, 498 + y));
	}
	gfx::Canvas canvas({0, 0, 20, 20});
	const gfx::Caps caps;
	DrawContext context{canvas, caps, maclook::MacPalette(false), TextSystem::Default(), 2};
	// the menu's edge 4.5 left of the part, the row's middle 9.75 below its top
	look->DrawMenuItemMark(context, {-4.5f, 9.75f - 12, 21, 9.75f + 12},
		gfx::Color::FromRgba8(0x23, 0x23, 0x23, 255), {});
	gfx::SkiaBackend backend;
	const test::Rgba8 menu = expected.At(0, 0);
	const auto image = test::RenderToImage(backend, *canvas.Finish(), 2,
		gfx::Color::FromRgba8(menu.r, menu.g, menu.b, 255));
	ASSERT_TRUE(image.has_value()) << image.error().message;

	// where the mark is, in either: darker than the menu by more than 60
	const auto ink = [&menu](test::Rgba8 pixel) {
		return menu.r + menu.g + menu.b - pixel.r - pixel.g - pixel.b > 3 * 60;
	};
	const Agreement agreement = Compare(*image, expected, 24,
		[&](std::int32_t x, std::int32_t y) {
			return ink(image->At(x, y)) || ink(expected.At(x, y));
		});
	EXPECT_TRUE(agreement.AtLeast(78))
		<< agreement.matching << " of " << agreement.compared;
}


TEST(MenuTest, MatchesItsSnapshot)
{
	// What is tested: A menu of 135 x 117 with its shadow and its second
	//   row selected, light and dark, rendered by Skia at scale 1 and 2
	//   against MenuTest_Menus.mac.skia.{1,2}x.png.
	// Success criteria: Equal within the anti-aliasing tolerance.
	// Why it matters: The reference images show the selection without the
	//   menu's material, edge and shadow; the snapshot pins them together.
	const auto look = maclook::CreateMacLook();
	gfx::Canvas canvas({0, 0, 2 * 175, 157});
	const gfx::Caps caps;
	for (int scheme = 0; scheme < 2; scheme++) {
		const Palette palette = maclook::MacPalette(scheme != 0);
		DrawContext context{canvas, caps, palette, TextSystem::Default(), 1};
		const float left = scheme * 175.0f;
		canvas.FillRect({left, 0, left + 175, 157},
			{.color = palette.Get(BColorWhich::PanelBackground)});
		gfx::Rect menu{left + 20, 16, left + 155, 133};
		look->DrawMenuShadow(context, menu);
		look->DrawMenuBackground(context, menu, {}, {}, kAllBorders);
		gfx::Rect row{left + 20, 45, left + 155, 69};
		look->DrawMenuItemBackground(context, row, {}, ControlState::Activated, kAllBorders);
	}
	const gfx::DisplayListRef list = canvas.Finish();

	for (const float scale : {1.0f, 2.0f}) {
		gfx::SkiaBackend backend;
		const auto image = test::RenderToImage(backend, *list, scale);
		ASSERT_TRUE(image.has_value()) << image.error().message;
		EXPECT_IMAGE_SNAPSHOT(*image, "Menus", {.look = "mac", .backend = "skia",
			.scale = scale, .tolerance = test::Tolerance::AntiAliased()});
	}
}


} // namespace
