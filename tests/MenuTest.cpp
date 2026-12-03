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


TEST(MenuTest, MatchesItsSnapshot)
{
	// What is tested: A menu of 135 x 117 with its second row selected,
	//   light and dark, rendered by Skia at scale 1 and 2 against
	//   MenuTest_Menus.mac.skia.{1,2}x.png.
	// Success criteria: Equal within the anti-aliasing tolerance.
	// Why it matters: The reference images show the selection without the
	//   menu's material and edge; the snapshot pins them together.
	const auto look = maclook::CreateMacLook();
	gfx::Canvas canvas({0, 0, 2 * 155, 137});
	const gfx::Caps caps;
	for (int scheme = 0; scheme < 2; scheme++) {
		const Palette palette = maclook::MacPalette(scheme != 0);
		DrawContext context{canvas, caps, palette, TextSystem::Default(), 1};
		const float left = scheme * 155.0f;
		canvas.FillRect({left, 0, left + 155, 137},
			{.color = palette.Get(BColorWhich::PanelBackground)});
		gfx::Rect menu{left + 10, 10, left + 145, 127};
		look->DrawMenuBackground(context, menu, {}, {}, kAllBorders);
		gfx::Rect row{left + 10, 39, left + 145, 63};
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
