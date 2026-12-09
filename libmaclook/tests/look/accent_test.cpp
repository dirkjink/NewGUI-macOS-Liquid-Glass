/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


// The controls of the macOS look in the system's accent color: the default
// button, the check box and radio button on, pressed and disabled, and the
// keyboard focus take their colors from the palette (MacPalette() with an
// accent), rendered by Skia.


#include <libmaclook/mac_look.hpp>

#include <cstdint>
#include <cstdlib>
#include <functional>

#include <gtest/gtest.h>

#include <libngui/Palette.hpp>
#include <libngui/gfx/Canvas.hpp>
#include <libngui/gfx/SkiaBackend.hpp>
#include <libngui/test/Image.hpp>
#include <libngui/test/Render.hpp>


namespace {


using namespace ngui;


// macOS's green accent
const gfx::Color green_accent = gfx::Color::FromRgba8(52, 199, 89, 255);


// The pixel at \a x, \a y (points) of what \a draw draws on a white canvas of
// 40 x 40 with the light macOS palette in the green accent, rendered by Skia
// at scale 1.
test::Rgba8
PixelOf(const std::function<void(const ControlLook&, DrawContext&)>& draw, int x, int y)
{
	const auto look = maclook::CreateMacLook();
	const Palette palette = maclook::MacPalette(false, green_accent);
	gfx::Canvas canvas({0, 0, 40, 40});
	const gfx::Caps caps;
	DrawContext context{canvas, caps, palette, TextSystem::Default(), 1};
	draw(*look, context);
	gfx::SkiaBackend backend;
	const auto image = test::RenderToImage(backend, *canvas.Finish(), 1);
	if (!image.has_value())
		return {};
	return image->At(x, y);
}


// Whether \a pixel is \a red, \a green, \a blue within 2.
bool
Near(test::Rgba8 pixel, int red, int green, int blue)
{
	return std::abs(pixel.r - red) <= 2 && std::abs(pixel.g - green) <= 2
		&& std::abs(pixel.b - blue) <= 2;
}


TEST(AccentTest, TheControlsTakeTheSystemsAccentColor)
{
	// What is tested: With the light macOS palette in the green accent
	//   (52, 199, 89): a default button, normal and pressed; a check box on,
	//   pressed and disabled; a radio button on; a focused push button.
	// Success criteria: The default button and the check box and radio
	//   button on are green; pressed they are green darkened by 10 %
	//   (47, 179, 80); the check box on and disabled is green at 44 % over the
	//   white window (165, 230, 182); the focus ring is green at half
	//   opacity over white (154, 227, 172).
	// Why it matters: macOS draws these controls in the accent color the
	//   user chose; NewGUI hands it to the look through the palette while the
	//   application follows the system (specification 18.10). Before, the
	//   look drew them in macOS's fixed blue whatever the accent.
	const gfx::Color base = maclook::MacPalette(false).Get(BColorWhich::ControlBackground);
	const auto button = [&base](ControlStateFlags flags) {
		return [base, flags](const ControlLook& look, DrawContext& context) {
			gfx::Rect rect{0, 0, 40, 24};
			look.DrawButtonFrame(context, rect, base, base, flags);
			look.DrawButtonBackground(context, rect, base, flags);
		};
	};
	const auto checkBox = [&base](ControlStateFlags flags) {
		return [base, flags](const ControlLook& look, DrawContext& context) {
			gfx::Rect rect{0, 0, 16, 16};
			look.DrawCheckBox(context, rect, base, flags);
		};
	};
	const auto radioButton = [&base](const ControlLook& look, DrawContext& context) {
		gfx::Rect rect{0, 0, 16, 16};
		look.DrawRadioButton(context, rect, base, ControlState::Activated);
	};

	// the default button in its middle; the boxes beside the mark (x 3,
	// y 3); the radio button at its edge (x 8, y 2); the focus ring in the
	// frame's 2 points (x 20, y 1)
	const test::Rgba8 defaultButton = PixelOf(button(ControlState::DefaultButton), 20, 12);
	const test::Rgba8 defaultPressed = PixelOf(
		button(ControlState::DefaultButton | ControlState::Clicked), 20, 12);
	const test::Rgba8 on = PixelOf(checkBox(ControlState::Activated), 3, 3);
	const test::Rgba8 onPressed = PixelOf(
		checkBox(ControlState::Activated | ControlState::Clicked), 3, 3);
	const test::Rgba8 onDisabled = PixelOf(
		checkBox(ControlState::Activated | ControlState::Disabled), 3, 3);
	const test::Rgba8 radio = PixelOf(radioButton, 8, 2);
	const test::Rgba8 focus = PixelOf(button(ControlState::Focused), 20, 1);

	EXPECT_TRUE(Near(defaultButton, 52, 199, 89));
	EXPECT_TRUE(Near(defaultPressed, 47, 179, 80));
	EXPECT_TRUE(Near(on, 52, 199, 89));
	EXPECT_TRUE(Near(onPressed, 47, 179, 80));
	EXPECT_TRUE(Near(onDisabled, 165, 230, 182));
	EXPECT_TRUE(Near(radio, 52, 199, 89));
	EXPECT_TRUE(Near(focus, 154, 227, 172));
}


} // namespace
