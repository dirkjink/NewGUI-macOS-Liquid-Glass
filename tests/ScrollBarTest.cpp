/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


// The scroll bar in macOS's legacy style: HasScrollBarArrows(),
// ScrollBarWidth(), DrawScrollBarBackground(), DrawScrollBarThumb(),
// DrawScrollBarBorder() and DrawScrollViewFrame(), as recorded drawing
// commands, rendered by Skia against the reference images of mac-reference/
// (docs/mac-look-masse.md), and as BScrollBar draws them in a window in the
// macOS look.


#include <maclook/MacLook.h>

#include <cstdint>
#include <memory>
#include <string>

#include <gtest/gtest.h>

#include <ngui/LookRegistry.h>
#include <ngui/Palette.h>
#include <ngui/ScrollBar.h>
#include <ngui/View.h>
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


// How often \a what occurs in \a text.
int
Count(const std::string& text, const std::string& what)
{
	int count = 0;
	for (std::size_t at = text.find(what); at != std::string::npos;
			at = text.find(what, at + 1)) {
		count++;
	}
	return count;
}


// What \a draw records on a canvas of 200 x 200 with the light macOS palette.
template<typename Draw>
std::string
Recorded(Draw draw)
{
	gfx::Canvas canvas({0, 0, 200, 200});
	const gfx::Caps caps;
	const Palette palette = maclook::MacPalette(false);
	DrawContext context{canvas, caps, palette, TextSystem::Default(), 1};
	draw(context);
	return gfx::DumpText(*canvas.Finish());
}


TEST(ScrollBarTest, TheBarHasASlotAndAThumbButNoArrows)
{
	// What is tested: HasScrollBarArrows() and ScrollBarWidth(); for a
	//   horizontal bar of 135 x 17 (inside BScrollBar's border of 1:
	//   1 .. 134 x 1 .. 16) the slot beside a thumb from 1 to 42, the thumb,
	//   the thumb with nothing to scroll (disabled) and the border; the frame
	//   of a scroll view with every border.
	// Success criteria: No arrows; the width is 16, Haiku's measure of 17
	//   pixels. The slot is three bands, its edges and its inside, from x = 3
	//   to 132 and y = 3 to 14; the thumb one capsule from x = 4 to 39 and
	//   y = 4 to 12; disabled no thumb; the border nothing. The scroll view's
	//   frame is a line on each side, the rectangle 1 smaller all round.
	// Why it matters: macOS's scroll bars have no arrows and no border, a
	//   thin slot and a thumb of grey; BScrollBar leaves the arrows out when
	//   the look has none (NewGUI specification 18.13).
	const auto look = maclook::CreateMacLook();
	const gfx::Color base = maclook::MacPalette(false).Get(BColorWhich::PanelBackground);
	const std::string slot = Recorded([&](DrawContext& context) {
		gfx::Rect before{1, 1, 1, 16};
		gfx::Rect after{42, 1, 134, 16};
		look->DrawScrollBarBackground(context, before, after, base, {},
			BOrientation::Horizontal);
	});
	const std::string thumb = Recorded([&](DrawContext& context) {
		gfx::Rect rect{1, 1, 42, 16};
		look->DrawScrollBarThumb(context, rect, base, {}, BOrientation::Horizontal,
			KnobStyle::None);
	});
	const std::string disabled = Recorded([&](DrawContext& context) {
		gfx::Rect rect{1, 1, 42, 16};
		look->DrawScrollBarThumb(context, rect, base, ControlState::Disabled,
			BOrientation::Horizontal, KnobStyle::None);
	});
	const std::string border = Recorded([&](DrawContext& context) {
		look->DrawScrollBarBorder(context, {0, 0, 135, 17}, base, {}, BOrientation::Horizontal);
	});
	gfx::Rect viewRect{0, 0, 100, 100};
	const std::string view = Recorded([&](DrawContext& context) {
		look->DrawScrollViewFrame(context, viewRect, {}, {}, base, BBorderStyle::Fancy, {},
			kAllBorders);
	});

	EXPECT_FALSE(look->HasScrollBarArrows());
	EXPECT_EQ(look->ScrollBarWidth(TextSystem::Default(), BOrientation::Vertical), 16);
	EXPECT_EQ(Count(slot, "FillRect rect=[3 "), 3) << slot;
	EXPECT_EQ(Count(slot, " 132 "), 3) << slot;
	EXPECT_EQ(Count(thumb, "FillRRect rrect=[4 4 39 12]"), 1) << thumb;
	EXPECT_EQ(Count(disabled, "Fill"), 0) << disabled;
	EXPECT_EQ(Count(border, "Fill"), 0) << border;
	EXPECT_EQ(Count(view, "FillRect"), 4) << view;
	EXPECT_EQ(viewRect, (gfx::Rect{1, 1, 99, 99}));
}


TEST(ScrollBarTest, MatchesTheReferenceImages)
{
	// What is tested: The horizontal and vertical scroll bar of macOS 26 in
	//   the legacy style, light and dark, rendered by Skia at scale 1 in the
	//   size of the reference images (mac-reference/scroller-{h,v}-legacy.*
	//   .1x.png: 135 x 17 and 17 x 143, the thumb from 4 to 39 and from 32
	//   to 69 along the bar), as BScrollBar asks for them: the slot beside the thumb and the
	//   thumb, inside the bar's border of 1.
	// Success criteria: At least 95 % of the pixels are within 6 of the
	//   reference in every component. Measured: light 99.0 % horizontal and
	//   99.2 % vertical, dark 95.9 % and 96.5 %; the rest are the thumb's
	//   ends, the darker rim macOS draws around the thumb in dark mode and
	//   the shading of its dark slot, which the look leaves out.
	// Why it matters: The reference images are what the look imitates; this
	//   ties the slot's and the thumb's place, thickness and colors to them.
	//   The images are drawn by hand at 1x (macOS does not capture a
	//   scroller's layer), so the measure is coarse.
	const auto look = maclook::CreateMacLook();
	for (const bool dark : {false, true}) {
		for (const bool horizontal : {true, false}) {
			const std::string file = std::string("scroller-") + (horizontal ? "h" : "v")
				+ "-legacy" + (dark ? ".dark" : ".light") + ".1x.png";
			SCOPED_TRACE(file);
			const auto expected = ReadReference(file);
			ASSERT_TRUE(expected.has_value()) << expected.error().message;
			const Palette palette = maclook::MacPalette(dark);
			const float length = static_cast<float>(
				horizontal ? expected->Width() : expected->Height());
			const BOrientation orientation = horizontal ? BOrientation::Horizontal
				: BOrientation::Vertical;
			const auto along = [horizontal](float from, float to) {
				return horizontal ? gfx::Rect{from, 1, to, 16} : gfx::Rect{1, from, 16, to};
			};
			gfx::Canvas canvas({0, 0, static_cast<float>(expected->Width()),
				static_cast<float>(expected->Height())});
			const gfx::Caps caps;
			DrawContext context{canvas, caps, palette, TextSystem::Default(), 1};
			const gfx::Color base = palette.Get(BColorWhich::PanelBackground);
			gfx::Rect before = along(1, 1);
			// the thumb where macOS has it: from 4 to 39 and from 32 to 69
			const float thumbStart = horizontal ? 1.0f : 29.0f;
			const float thumbEnd = horizontal ? 42.0f : 72.0f;
			gfx::Rect after = along(thumbEnd, length - 1);
			look->DrawScrollBarBackground(context, before, after, base, {}, orientation);
			gfx::Rect thumb = along(thumbStart, thumbEnd);
			look->DrawScrollBarThumb(context, thumb, base, {}, orientation, KnobStyle::None);
			gfx::SkiaBackend backend;
			const auto image = test::RenderToImage(backend, *canvas.Finish(), 1,
				BackgroundOf(*expected));
			ASSERT_TRUE(image.has_value()) << image.error().message;

			const Agreement agreement = Compare(*image, *expected, 6,
				[](std::int32_t, std::int32_t) { return true; });
			EXPECT_TRUE(agreement.AtLeast(95))
				<< agreement.matching << " of " << agreement.compared;
		}
	}
}


// The macOS look for \a window.
void
UseMacLook(BWindow& window)
{
	static const bool registered = maclook::RegisterMacLook(LookRegistry::Default());
	(void)registered;
	ASSERT_TRUE(window.SetControlLook(maclook::kMacLookId).has_value());
}


TEST(ScrollBarTest, MatchesItsSnapshot)
{
	// What is tested: A horizontal scroll bar of 150 x 17 and a vertical one
	//   of 17 x 100, from 0 to 100 with a proportion of 0.3, at 40, and one
	//   with nothing to scroll, in a window in the macOS look, light and dark
	//   side by side, rendered by Skia at scale 1 and 2 against
	//   ScrollBarTest_ScrollBars.mac.skia.{1,2}x.png.
	// Success criteria: Equal within the anti-aliasing tolerance.
	// Why it matters: The reference images show the parts as macOS draws
	//   them by hand; the snapshot pins BScrollBar in the macOS look: no
	//   arrows, the thumb in its place along the whole bar, an empty slot
	//   when there is nothing to scroll.
	BWindow window({0, 0, 400, 130}, "bars");
	UseMacLook(window);
	const gfx::Caps caps;
	gfx::Canvas canvas({0, 0, 400, 130});
	for (int scheme = 0; scheme < 2; scheme++) {
		const Palette palette = maclook::MacPalette(scheme != 0);
		const float left = scheme * 200.0f;
		canvas.FillRect({left, 0, left + 200, 130},
			{.color = palette.Get(BColorWhich::PanelBackground)});
		const auto add = [&](gfx::Rect frame, BOrientation orientation, bool scrolls) {
			auto* bar = static_cast<BScrollBar*>(window.AddChild(std::make_unique<BScrollBar>(
				gfx::Rect{left + frame.x0, frame.y0, left + frame.x1, frame.y1}, "bar", nullptr,
				0.0f, scrolls ? 100.0f : 0.0f, orientation)));
			bar->SetProportion(scrolls ? 0.3f : 1.0f);
			bar->SetValue(scrolls ? 40.0f : 0.0f);
			canvas.DrawList(bar->RecordTree({caps, palette, TextSystem::Default(), 1}),
				{bar->Frame().x0, bar->Frame().y0});
		};
		add({10, 10, 160, 27}, BOrientation::Horizontal, true);
		add({10, 40, 160, 57}, BOrientation::Horizontal, false);
		add({170, 10, 187, 110}, BOrientation::Vertical, true);
	}
	const gfx::DisplayListRef list = canvas.Finish();

	for (const float scale : {1.0f, 2.0f}) {
		gfx::SkiaBackend backend;
		const auto image = test::RenderToImage(backend, *list, scale);
		ASSERT_TRUE(image.has_value()) << image.error().message;
		EXPECT_IMAGE_SNAPSHOT(*image, "ScrollBars", {.look = "mac", .backend = "skia",
			.scale = scale, .tolerance = test::Tolerance::AntiAliased()});
	}
}


} // namespace
