/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


// The check box and the radio button in the macOS style: DrawCheckBox() and
// DrawRadioButton(), as recorded drawing commands and rendered by Skia
// against the reference images of mac-reference/ (docs/mac-look-measurements.md).


#include <libmaclook/mac_look.hpp>

#include <cstdint>
#include <functional>
#include <string>

#include <gtest/gtest.h>

#include <libngui/Palette.hpp>
#include <libngui/gfx/Canvas.hpp>
#include <libngui/gfx/Dump.hpp>
#include <libngui/gfx/SkiaBackend.hpp>
#include <libngui/test/GTest.hpp>
#include <libngui/test/Image.hpp>
#include <libngui/test/Render.hpp>

#include <support/reference.hpp>


namespace {


using namespace ngui;
using namespace maclook_test;


const gfx::Color kBase = Palette::Default().Get(BColorWhich::PanelBackground);


// A drawing method of a box control: DrawCheckBox() or DrawRadioButton().
using BoxDraw = std::function<void(const ControlLook&, DrawContext&, gfx::Rect&,
	ControlStateFlags)>;

const BoxDraw kCheckBox = [](const ControlLook& look, DrawContext& context, gfx::Rect& rect,
	ControlStateFlags flags) { look.DrawCheckBox(context, rect, kBase, flags); };
const BoxDraw kRadioButton = [](const ControlLook& look, DrawContext& context,
	gfx::Rect& rect, ControlStateFlags flags) {
		look.DrawRadioButton(context, rect, kBase, flags);
	};


// The drawing commands \a draw records for \a flags in \a rect, as text, and
// the rectangle it leaves.
std::string
Recorded(const BoxDraw& draw, ControlStateFlags flags, gfx::Rect& rect)
{
	const auto look = maclook::CreateMacLook();
	gfx::Canvas canvas({0, 0, 40, 40});
	const gfx::Caps caps;
	const Palette palette = maclook::MacPalette(false);
	DrawContext context{canvas, caps, palette, TextSystem::Default(), 1};
	draw(*look, context, rect, flags);
	return gfx::DumpText(*canvas.Finish());
}


TEST(CheckBoxTest, TheBoxIsTheLargestSquareInTheMiddle)
{
	// What is tested: DrawCheckBox() and DrawRadioButton() in a rectangle of
	//   20 x 16 at (2, 4), normal and focused.
	// Success criteria: Both leave the square of 16 in the middle of the
	//   rectangle, [4, 4, 20, 20], focused as well.
	// Why it matters: BCheckBox and BRadioButton hand the look a box made
	//   from the font's ascent, which need not be square; a box stretched to
	//   it would make the radio button an ellipse. The focus must not change
	//   the box's size, or the control would jump when it takes the keyboard.
	for (const BoxDraw* draw : {&kCheckBox, &kRadioButton}) {
		for (const ControlStateFlags flags : {ControlStateFlags{},
				ControlStateFlags{ControlState::Focused}}) {
			gfx::Rect rect{2, 4, 22, 20};
			(void)Recorded(*draw, flags, rect);
			EXPECT_EQ(rect, (gfx::Rect{4, 4, 20, 20})) << flags.Raw();
		}
	}
}


TEST(CheckBoxTest, TheMarkShowsTheValue)
{
	// What is tested: What DrawCheckBox() draws off, on and mixed, and
	//   DrawRadioButton() off and on, in a box of 16.
	// Success criteria: Off only the box; on a check mark (a stroked polyline)
	//   or a dot (an ellipse); mixed a bar (a second rounded rectangle) and no
	//   check mark.
	// Why it matters: The mark is the value of the control; a mixed check box
	//   drawn with a check mark would show a partial selection as a full one.
	const auto commands = [](const BoxDraw& draw, ControlStateFlags flags) {
		gfx::Rect rect{0, 0, 16, 16};
		return Recorded(draw, flags, rect);
	};

	const std::string off = commands(kCheckBox, {});
	const std::string on = commands(kCheckBox, ControlState::Activated);
	const std::string mixed = commands(kCheckBox, ControlState::PartiallyActivated);
	EXPECT_EQ(off.find("StrokePolyline"), std::string::npos) << off;
	EXPECT_NE(on.find("StrokePolyline"), std::string::npos) << on;
	EXPECT_EQ(mixed.find("StrokePolyline"), std::string::npos) << mixed;
	EXPECT_NE(mixed.find("FillRRect", mixed.find("FillRRect") + 1), std::string::npos)
		<< mixed;

	const std::string radioOff = commands(kRadioButton, {});
	const std::string radioOn = commands(kRadioButton, ControlState::Activated);
	EXPECT_EQ(radioOff.find("FillEllipse"), std::string::npos) << radioOff;
	EXPECT_NE(radioOn.find("FillEllipse"), std::string::npos) << radioOn;
}


TEST(CheckBoxTest, OnlyAnEnabledBoxShowsTheFocus)
{
	// What is tested: DrawCheckBox() and DrawRadioButton() focused, and
	//   focused but disabled.
	// Success criteria: Focused, the box filled whole and a ring from 3
	//   outside it to 0.5 inside it (desktop-fokus3-checkbox.*.png, -radio),
	//   none when also disabled. MarkFocusInsets() keeps 3 around the box
	//   at NewGUI's 12 points (macOS's 3 at 13, rounded up).
	// Why it matters: The ring tells which control the keyboard acts on; a
	//   disabled control cannot take the keyboard. macOS's ring lies outside
	//   the box; NewGUI keeps room for it there.
	const auto look = maclook::CreateMacLook();
	EXPECT_EQ(look->MarkFocusInsets(TextSystem::Default()), (Insets{3, 3, 3, 3}));
	for (const BoxDraw* draw : {&kCheckBox, &kRadioButton}) {
		gfx::Rect rect{4, 4, 20, 20};
		const std::string focused = Recorded(*draw, ControlState::Focused, rect);
		const std::string disabled = Recorded(*draw,
			ControlState::Focused | ControlState::Disabled, rect);
		EXPECT_NE(focused.find("FillRing outer=[1 1 23 23]"), std::string::npos) << focused;
		EXPECT_NE(focused.find("inner=[4.5 4.5 19.5 19.5]"), std::string::npos) << focused;
		EXPECT_NE(focused.find("FillRRect rrect=[4 4 20 20]"), std::string::npos) << focused;
		EXPECT_EQ(disabled.find("FillRing"), std::string::npos) << disabled;
	}
}


// The states of the reference images (mac-reference/<name>.<scheme>.2x.png)
struct ReferenceBox {
	const char*			name;
	const BoxDraw*		draw;
	ControlStateFlags	flags;
};


const ReferenceBox kReferenceBoxes[] = {
	{"checkbox-off", &kCheckBox, {}},
	{"checkbox-on", &kCheckBox, ControlState::Activated},
	{"checkbox-mixed", &kCheckBox, ControlState::PartiallyActivated},
	{"checkbox-disabled", &kCheckBox, ControlState::Activated | ControlState::Disabled},
	{"radio-off", &kRadioButton, {}},
	{"radio-on", &kRadioButton, ControlState::Activated},
	{"checkbox-off-pressed", &kCheckBox, ControlState::Clicked},
	{"checkbox-on-pressed", &kCheckBox, ControlState::Activated | ControlState::Clicked},
	{"radio-on-pressed", &kRadioButton, ControlState::Activated | ControlState::Clicked},
};


TEST(CheckBoxTest, MatchesTheReferenceImages)
{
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
	const auto look = maclook::CreateMacLook();

	for (const bool dark : {false, true}) {
		// the colors an application in the macOS look has
		const Palette palette = maclook::MacPalette(dark);
		for (const ReferenceBox& reference : kReferenceBoxes) {
			const std::string file = std::string(reference.name) + (dark ? ".dark" : ".light")
				+ ".2x.png";
			SCOPED_TRACE(file);
			const auto expected = ReadReference(file);
			ASSERT_TRUE(expected.has_value()) << expected.error().message;
			const PixelBox box = ControlBox(*expected, true);
			ASSERT_EQ(box.x1 - box.x0, 32);
			ASSERT_EQ(box.y1 - box.y0, 32);

			const float width = ToPoints(expected->Width());
			const float height = ToPoints(expected->Height());
			gfx::Canvas canvas({0, 0, width, height});
			const gfx::Caps caps;
			DrawContext context{canvas, caps, palette, TextSystem::Default(), 2};
			gfx::Rect rect{ToPoints(box.x0), ToPoints(box.y0), ToPoints(box.x1), ToPoints(box.y1)};
			(*reference.draw)(*look, context, rect, reference.flags);
			gfx::SkiaBackend backend;
			const auto image = test::RenderToImage(backend, *canvas.Finish(), 2,
				BackgroundOf(*expected));
			ASSERT_TRUE(image.has_value()) << image.error().message;

			// The box and 2 points around it; the label begins after that
			const Agreement agreement = Compare(*image, *expected, 6,
				[&box](std::int32_t x, std::int32_t y) {
					return x >= box.x0 - 4 && x < box.x1 + 4 && y >= box.y0 - 4 && y < box.y1 + 4;
				});
			EXPECT_TRUE(agreement.AtLeast(92))
				<< agreement.matching << " of " << agreement.compared;
		}
	}
}


TEST(CheckBoxTest, MatchesItsSnapshot)
{
	// What is tested: Check boxes - off, on, mixed - and radio buttons - off,
	//   on -, each normal, pressed, focused and disabled, light and dark,
	//   rendered by Skia at scale 1 and 2 against
	//   CheckBoxTest_Boxes.mac-liquid-glass.skia.{1,2}x.png.
	// Success criteria: Equal within the anti-aliasing tolerance.
	// Why it matters: The reference images cover six states; the snapshot pins
	//   all twenty, the focus ring and the states not measured (pressed,
	//   disabled off) included, in every change to the look, to NewGUI or to
	//   Skia.
	const auto look = maclook::CreateMacLook();
	struct Column {
		const BoxDraw*		draw;
		ControlStateFlags	value;
	};
	const Column columns[] = {{&kCheckBox, {}}, {&kCheckBox, ControlState::Activated},
		{&kCheckBox, ControlState::PartiallyActivated}, {&kRadioButton, {}},
		{&kRadioButton, ControlState::Activated}};
	const ControlStateFlags states[] = {{}, ControlState::Clicked, ControlState::Focused,
		ControlState::Disabled};

	gfx::Canvas canvas({0, 0, 5 * 24, 2 * 4 * 24});
	const gfx::Caps caps;
	for (int scheme = 0; scheme < 2; scheme++) {
		const Palette palette = maclook::MacPalette(scheme != 0);
		DrawContext context{canvas, caps, palette, TextSystem::Default(), 1};
		const float top = static_cast<float>(scheme) * 4 * 24.0f;
		canvas.FillRect({0, top, 5 * 24, top + 4 * 24}, {.color = scheme == 0
			? gfx::Color{1, 1, 1, 1} : gfx::Color::FromRgba8(0x1E, 0x1E, 0x1E, 255)});
		for (int row = 0; row < 4; row++) {
			const float rowTop = top + static_cast<float>(row) * 24.0f;
			for (int column = 0; column < 5; column++) {
				const float left = static_cast<float>(column) * 24.0f;
				gfx::Rect rect{left + 4, rowTop + 4, left + 20, rowTop + 20};
				(*columns[column].draw)(*look, context, rect,
					columns[column].value | states[row]);
			}
		}
	}
	const gfx::DisplayListRef list = canvas.Finish();

	for (const float scale : {1.0f, 2.0f}) {
		gfx::SkiaBackend backend;
		const auto image = test::RenderToImage(backend, *list, scale);
		ASSERT_TRUE(image.has_value()) << image.error().message;
		EXPECT_IMAGE_SNAPSHOT(*image, "Boxes", {.look = "mac-liquid-glass", .backend = "skia",
			.scale = scale, .tolerance = test::Tolerance::AntiAliased()});
	}
}


} // namespace
