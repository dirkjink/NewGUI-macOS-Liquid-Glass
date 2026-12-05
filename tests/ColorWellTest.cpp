/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


// The color well (NewGUI specification 18.19): ColorWellSize() and
// DrawColorWell() in macOS's three styles, rendered by Skia against the
// reference images of mac-reference/ (docs/mac-look-masse.md section 6), and
// BColorWell in a window in the macOS look.


#include <maclook/MacLook.h>

#include <cstdint>
#include <memory>
#include <string>

#include <gtest/gtest.h>

#include <ngui/ColorWell.h>
#include <ngui/LookRegistry.h>
#include <ngui/Palette.h>
#include <ngui/Window.h>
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


// What DrawColorWell() draws of a red well in \a style at (12, 12) with the
// look's size, on \a background, with the macOS palette (\a dark or not),
// rendered by Skia at scale 2 on a canvas of \a width x 48 points.
std::expected<test::Image, Error>
RenderedWell(ColorWellStyle style, bool dark, float width, const gfx::Color& background,
	ControlStateFlags flags = {})
{
	const auto look = maclook::CreateMacLook();
	const Palette palette = maclook::MacPalette(dark);
	gfx::Canvas canvas({0, 0, width, 48});
	const gfx::Caps caps;
	DrawContext context{canvas, caps, palette, TextSystem::Default(), 2};
	const gfx::Size size = look->ColorWellSize(TextSystem::Default(), style);
	look->DrawColorWell(context, {12, 12, 12 + size.w, 12 + size.h}, background,
		{1, 0, 0, 1}, style, flags);
	gfx::SkiaBackend backend;
	return test::RenderToImage(backend, *canvas.Finish(), 2, background);
}


// What DrawColorWell() records of a red well in \a style with \a flags, light.
std::string
RecordedWell(ColorWellStyle style, ControlStateFlags flags)
{
	const auto look = maclook::CreateMacLook();
	const Palette palette = maclook::MacPalette(false);
	gfx::Canvas canvas({0, 0, 100, 40});
	const gfx::Caps caps;
	DrawContext context{canvas, caps, palette, TextSystem::Default(), 1};
	const gfx::Size size = look->ColorWellSize(TextSystem::Default(), style);
	look->DrawColorWell(context, {0, 0, size.w, size.h}, {1, 1, 1, 1}, {1, 0, 0, 1}, style,
		flags);
	return gfx::DumpText(*canvas.Finish());
}


TEST(ColorWellTest, TheStylesMatchTheReferenceImages)
{
	// What is tested: A red color well in each style (Default, Minimal,
	//   Expanded), light and dark, at (12, 12) with the look's size,
	//   rendered by Skia at scale 2, against
	//   mac-reference/colorwell-<style>.<scheme>.2x.png (NSColorWell, sRGB,
	//   cacheDisplay); the expanded style's color wheel compared on its own.
	// Success criteria: Default and Minimal are 48 x 24, Expanded 72 x 24.
	//   Outside the wheel at least 97 % of the pixels are within 8 of the
	//   reference in every component; in the wheel's square at least 85 %
	//   within 48. Measured: outside the wheel 99.0 / 99.1 % (Default),
	//   97.6 / 97.7 % (Minimal, the rest at the capsule's edge), 98.9 / 99.0 %
	//   (Expanded), light / dark; the wheel 93.3 / 90.8 %, with the hue
	//   spread evenly over the angle only 73 / 71 % (macOS gives yellow and
	//   green less of the circle).
	// Why it matters: macOS's three styles differ in shape (a capsule with a
	//   ring, a bare capsule, a rounded swatch with a button and a color
	//   wheel); the reference images are the only source of their sizes,
	//   colors and the wheel (docs/mac-look-masse.md section 6).
	struct Case {
		ColorWellStyle	style;
		const char*		file;
		float			width;
	};
	const auto look = maclook::CreateMacLook();
	EXPECT_EQ(look->ColorWellSize(TextSystem::Default(), ColorWellStyle::Default),
		(gfx::Size{48, 24}));
	EXPECT_EQ(look->ColorWellSize(TextSystem::Default(), ColorWellStyle::Minimal),
		(gfx::Size{48, 24}));
	EXPECT_EQ(look->ColorWellSize(TextSystem::Default(), ColorWellStyle::Expanded),
		(gfx::Size{72, 24}));
	for (const Case& example : {Case{ColorWellStyle::Default, "colorwell-default", 72},
			Case{ColorWellStyle::Minimal, "colorwell-minimal", 72},
			Case{ColorWellStyle::Expanded, "colorwell-expanded", 96}}) {
		for (const bool dark : {false, true}) {
			const std::string file = std::string(example.file) + (dark ? ".dark" : ".light")
				+ ".2x.png";
			SCOPED_TRACE(file);
			const auto expected = ReadReference(file);
			ASSERT_TRUE(expected.has_value()) << expected.error().message;
			const auto image = RenderedWell(example.style, dark, example.width,
				BackgroundOf(*expected));
			ASSERT_TRUE(image.has_value()) << image.error().message;
			// the wheel: 8 points around (72, 24)
			const auto inWheel = [](std::int32_t x, std::int32_t y) {
				return x >= 128 && x < 160 && y >= 32 && y < 64;
			};
			const bool expanded = example.style == ColorWellStyle::Expanded;
			const Agreement outside = Compare(*image, *expected, 8,
				[&](std::int32_t x, std::int32_t y) { return !expanded || !inWheel(x, y); });
			EXPECT_TRUE(outside.AtLeast(97)) << outside.matching << " of " << outside.compared;
			if (expanded) {
				const Agreement wheel = Compare(*image, *expected, 48, inWheel);
				EXPECT_TRUE(wheel.AtLeast(85)) << wheel.matching << " of " << wheel.compared;
			}
		}
	}
}


TEST(ColorWellTest, TheStatesChangeTheRingAndTheButton)
{
	// What is tested: DrawColorWell() of a red well, light, in the default
	//   style released, pressed (Clicked), with its picker open (Activated),
	//   focused and disabled; in the expanded style released, pressed and
	//   open; in the minimal style open.
	// Success criteria: The default style's ring is #E6E6E6 released, the
	//   pressed button's #D4D4D4 pressed, the accent #007AFF open, the focus
	//   ring's color focused, the disabled button's #F5F5F5 disabled, where
	//   the red is dimmed. The expanded style's button is #EBEBEB, pressed
	//   and open #D4D4D4, and open its swatch has an edge in the accent; the
	//   minimal style open too.
	// Why it matters: The well shows that it is pressed, that its picker is
	//   open and that it has the focus (not measured in macOS: the look's
	//   button and accent colors).
	const auto has = [](const std::string& dump, const char* color) {
		return dump.find(color) != std::string::npos;
	};
	const std::string released = RecordedWell(ColorWellStyle::Default, {});
	const std::string pressed = RecordedWell(ColorWellStyle::Default, ControlState::Clicked);
	const std::string open = RecordedWell(ColorWellStyle::Default, ControlState::Activated);
	const std::string focused = RecordedWell(ColorWellStyle::Default, ControlState::Focused);
	const std::string disabled = RecordedWell(ColorWellStyle::Default, ControlState::Disabled);
	const std::string expanded = RecordedWell(ColorWellStyle::Expanded, {});
	const std::string expandedPressed = RecordedWell(ColorWellStyle::Expanded,
		ControlState::Clicked);
	const std::string expandedOpen = RecordedWell(ColorWellStyle::Expanded,
		ControlState::Activated);
	const std::string minimalOpen = RecordedWell(ColorWellStyle::Minimal,
		ControlState::Activated);

	const auto hex = [](std::uint32_t rgb) {
		const gfx::Color color = gfx::Color::FromRgba8(static_cast<std::uint8_t>(rgb >> 16),
			static_cast<std::uint8_t>(rgb >> 8), static_cast<std::uint8_t>(rgb), 255);
		gfx::Canvas canvas({0, 0, 1, 1});
		canvas.FillRect({0, 0, 1, 1}, {.color = color});
		const std::string dump = gfx::DumpText(*canvas.Finish());
		const std::size_t at = dump.find("color=");
		return dump.substr(at, dump.find(')', at) + 1 - at);
	};
	const std::string ring = hex(0xE6E6E6);
	const std::string pressedButton = hex(0xD4D4D4);
	const std::string accent = hex(0x007AFF);
	const std::string button = hex(0xEBEBEB);
	EXPECT_TRUE(has(released, ring.c_str())) << released;
	EXPECT_TRUE(has(pressed, pressedButton.c_str())) << pressed;
	EXPECT_TRUE(has(open, accent.c_str())) << open;
	EXPECT_FALSE(has(focused, ring.c_str())) << focused;
	EXPECT_NE(focused, released);
	EXPECT_TRUE(has(disabled, hex(0xF5F5F5).c_str())) << disabled;
	EXPECT_FALSE(has(disabled, "color=(1 0 0 1)")) << disabled;
	EXPECT_TRUE(has(expanded, button.c_str())) << expanded;
	EXPECT_TRUE(has(expandedPressed, pressedButton.c_str())) << expandedPressed;
	EXPECT_TRUE(has(expandedOpen, pressedButton.c_str())) << expandedOpen;
	EXPECT_TRUE(has(expandedOpen, accent.c_str())) << expandedOpen;
	EXPECT_TRUE(has(minimalOpen, accent.c_str())) << minimalOpen;
}


TEST(ColorWellTest, MatchesItsSnapshot)
{
	// What is tested: In a window in the macOS look, light and dark side by
	//   side: color wells for a layout in each style, at their preferred
	//   size, in the colors #3366CC, #FF9500 and #34C759; the default one
	//   again with its picker open; rendered by Skia at scale 1 and 2
	//   against ColorWellTest_Wells.mac.skia.{1,2}x.png.
	// Success criteria: Equal within the anti-aliasing tolerance; each well
	//   is the look's size.
	// Why it matters: The snapshot pins the wells as the macOS look draws
	//   them through NewGUI's BColorWell.
	static const bool registered = maclook::RegisterMacLook(LookRegistry::Default());
	(void)registered;
	BWindow window({0, 0, 400, 80}, "wells");
	ASSERT_TRUE(window.SetControlLook(maclook::kMacLookId).has_value());
	const gfx::Caps caps;
	gfx::Canvas canvas({0, 0, 400, 80});
	const ColorWellStyle styles[] = {ColorWellStyle::Default, ColorWellStyle::Minimal,
		ColorWellStyle::Expanded};
	const gfx::Color colors[] = {gfx::Color::FromRgba8(0x33, 0x66, 0xCC, 255),
		gfx::Color::FromRgba8(0xFF, 0x95, 0x00, 255), gfx::Color::FromRgba8(0x34, 0xC7, 0x59, 255)};
	for (int scheme = 0; scheme < 2; scheme++) {
		const Palette palette = maclook::MacPalette(scheme != 0);
		const float left = scheme * 200.0f;
		canvas.FillRect({left, 0, left + 200, 80},
			{.color = palette.Get(BColorWhich::PanelBackground)});
		const DrawEnvironment environment{caps, palette, TextSystem::Default(), 1};
		for (int index = 0; index < 4; index++) {
			auto made = std::make_unique<BColorWell>("well", nullptr, styles[index % 3]);
			made->SetColor(colors[index % 3]);
			auto* well = static_cast<BColorWell*>(window.AddChild(std::move(made)));
			const gfx::Size size = well->PreferredSize();
			EXPECT_EQ(size, (gfx::Size{index % 3 == 2 ? 72.0f : 48.0f, 24}));
			const float x = left + 10 + static_cast<float>(index % 2) * 90;
			const float y = 10 + static_cast<float>(index / 2) * 34;
			well->MoveTo({x, y});
			well->ResizeTo(size.w, size.h);
			if (index == 3) {
				well->SetStyle(ColorWellStyle::Default);
				well->OpenPicker();
			}
			canvas.DrawList(well->RecordTree(environment), {x, y});
			well->ClosePicker();
			(void)window.RemoveChild(well);
		}
	}
	const gfx::DisplayListRef list = canvas.Finish();

	for (const float scale : {1.0f, 2.0f}) {
		gfx::SkiaBackend backend;
		const auto image = test::RenderToImage(backend, *list, scale);
		ASSERT_TRUE(image.has_value()) << image.error().message;
		EXPECT_IMAGE_SNAPSHOT(*image, "Wells", {.look = "mac", .backend = "skia",
			.scale = scale, .tolerance = test::Tolerance::AntiAliased()});
	}
}


} // namespace
