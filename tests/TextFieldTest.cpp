/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


// The text field in the macOS style: DrawTextControlBorder() and
// TextControlInsets(), as recorded drawing commands, rendered by Skia against
// the reference images of mac-reference/ (docs/mac-look-masse.md), and as
// BTextControl draws it in a window in the macOS look.


#include <maclook/MacLook.h>

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

#include <gtest/gtest.h>

#include <ngui/AppDefs.h>
#include <ngui/LookRegistry.h>
#include <ngui/Palette.h>
#include <ngui/TextControl.h>
#include <ngui/TextView.h>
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


// The macOS look for \a window.
void
UseMacLook(BWindow& window)
{
	static const bool registered = maclook::RegisterMacLook(LookRegistry::Default());
	(void)registered;
	ASSERT_TRUE(window.SetControlLook(maclook::kMacLookId).has_value());
}


TEST(TextFieldTest, TheFieldIsARoundedRingAroundTheText)
{
	// What is tested: DrawTextControlBorder() of a field 140 x 24, normal
	//   and focused; TextControlInsets(); a BTextControl in a window in the
	//   macOS look, laid out 200 wide.
	// Success criteria: The border is a ring rounded 6 and the document's
	//   color inside it, and the rectangle shrinks by the ring's 1; focused
	//   the ring is the focus color at half opacity. The text lies 4 in from
	//   the sides and 3 from top and bottom; in the window the control is 22
	//   high (macOS's 24 at 13 points, at NewGUI's 12) and its text view sits
	//   at (4, 3) to (196, 19).
	// Why it matters: The text view fills its rectangle with the document's
	//   color; the room around it keeps the rounded corners free, which a
	//   margin of 2 (Haiku's) would cover.
	const auto look = maclook::CreateMacLook();
	const Palette palette = maclook::MacPalette(false);
	const gfx::Color base = palette.Get(BColorWhich::PanelBackground);
	const auto recorded = [&](ControlStateFlags flags, gfx::Rect& rect) {
		gfx::Canvas canvas({0, 0, 160, 40});
		const gfx::Caps caps;
		DrawContext context{canvas, caps, palette, TextSystem::Default(), 1};
		look->DrawTextControlBorder(context, rect, base, flags, kAllBorders);
		return gfx::DumpText(*canvas.Finish());
	};
	gfx::Rect normalRect{0, 0, 140, 24};
	gfx::Rect focusedRect{0, 0, 140, 24};
	const std::string normal = recorded({}, normalRect);
	const std::string focused = recorded(ControlState::Focused, focusedRect);

	BWindow window({0, 0, 300, 100}, "field");
	UseMacLook(window);
	auto* field = static_cast<BTextControl*>(window.AddChild(
		std::make_unique<BTextControl>("text", "", "Text", nullptr)));
	field->ResizeTo(200, field->PreferredSize().h);
	field->Layout(true);

	EXPECT_EQ(Count(normal, "FillRing outer=[0 0 140 24] radii=(6 6 6 6)"), 1) << normal;
	EXPECT_EQ(Count(normal, "color=(1 1 1 1)"), 1) << normal;
	EXPECT_EQ(normalRect, (gfx::Rect{1, 1, 139, 23}));
	EXPECT_EQ(Count(focused, "FillRing"), 1) << focused;
	EXPECT_EQ(Count(focused, " 0.5)"), 1) << focused;
	EXPECT_EQ(look->TextControlInsets(TextSystem::Default()), (Insets{4, 3, 4, 3}));
	EXPECT_EQ(field->PreferredSize().h, 22);
	EXPECT_EQ(field->TextView()->Frame(), (gfx::Rect{4, 3, 196, 19}));
}


// The placeholder text system with other vertical metrics: those of a real
// font, for the room its line needs.
class TallTextSystem final : public TextSystem {
public:
	explicit TallTextSystem(FontHeight height)
		:
		fHeight(height)
	{
	}

	float FontSize(FontRole role) const override { return fInner.FontSize(role); }
	FontHeight Height(FontRole /*role*/) const override { return fHeight; }
	float StringWidth(std::string_view text, FontRole role) const override
	{
		return fInner.StringWidth(text, role);
	}
	std::string Truncate(std::string_view text, float width, TruncationMode mode,
		FontRole role) const override
	{
		return fInner.Truncate(text, width, mode, role);
	}
	ShapedText Shape(std::string_view text, FontRole role) const override
	{
		return fInner.Shape(text, role);
	}

private:
	const TextSystem&	fInner = TextSystem::Default();
	FontHeight			fHeight;
};


TEST(TextFieldTest, TheLineOfARealFontFitsIntoTheField)
{
	// What is tested: TextControlInsets() and ControlHeight() of the text
	//   field, and a BTextControl in a window in the macOS look, with the
	//   vertical metrics of Noto Sans at 12 (NewGUI's bundled font: ascent
	//   12.83, descent 3.52) and of a taller font (ascent 16, descent 5).
	// Success criteria: With Noto Sans the field stays 22 high and its text
	//   view moves to 1 from top and bottom (20 high), room for BTextView's
	//   line of 18 and its 1 above and below; the taller font makes the
	//   field 26 high (its line of 22, 1 above and below, the ring), the
	//   text view again 1 from the edges.
	// Why it matters: On macOS the descenders of "Otto Gugenheim" were cut
	//   off (docs/desktop-test-macos.md): the text view kept 3 from top and
	//   bottom and was 16 high, too low for Noto Sans' line.
	struct Case {
		FontHeight	height;
		float		field;
		float		inset;
	};
	for (const Case& c : {Case{{12.83f, 3.52f, 0}, 22, 1}, Case{{16, 5, 0}, 26, 1}}) {
		SCOPED_TRACE(c.field);
		const TallTextSystem text(c.height);
		TextSystem::SetDefault(&text);
		const auto look = maclook::CreateMacLook();
		EXPECT_EQ(look->ControlHeight(ControlKind::TextControl, text), c.field);
		EXPECT_EQ(look->TextControlInsets(text), (Insets{4, c.inset, 4, c.inset}));
		{
			BWindow window({0, 0, 300, 100}, "field");
			UseMacLook(window);
			auto* field = static_cast<BTextControl*>(window.AddChild(
				std::make_unique<BTextControl>("text", "", "Otto Gugenheim", nullptr)));
			field->ResizeTo(200, field->PreferredSize().h);
			field->Layout(true);
			const BTextView* view = field->TextView();
			EXPECT_EQ(field->PreferredSize().h, c.field);
			EXPECT_EQ(view->Frame(), (gfx::Rect{4, c.inset, 196, c.field - c.inset}));
			EXPECT_LE(view->LineHeight(0) + 2, view->Frame().Height());
		}
		TextSystem::SetDefault(nullptr);
	}
}


TEST(TextFieldTest, SelectedTextLiesOnMacOSsBlue)
{
	// What is tested: TextSelectionBackground() light and dark and
	//   HighlightsMenuFieldLabel(); a text view with "Hello" selected,
	//   focused in an active window in the macOS look, recorded with the
	//   light palette.
	// Success criteria: The selection is #B3D7FF light and #3F638B dark; a
	//   menu field's label is not highlighted. The text view fills its
	//   selection light blue, not inverted (black).
	// Why it matters: macOS marks selected text light blue under the text;
	//   Haiku's inversion made it black (docs/desktop-test-macos.md).
	const auto look = maclook::CreateMacLook();
	const auto selection = [&look](bool dark) {
		return look->TextSelectionBackground(maclook::MacPalette(dark), ControlState::Focused);
	};
	ASSERT_TRUE(selection(false).has_value());
	ASSERT_TRUE(selection(true).has_value());
	EXPECT_EQ(*selection(false), gfx::Color::FromRgba8(0xB3, 0xD7, 0xFF, 255));
	EXPECT_EQ(*selection(true), gfx::Color::FromRgba8(0x3F, 0x63, 0x8B, 255));
	EXPECT_FALSE(look->HighlightsMenuFieldLabel());

	BWindow window({0, 0, 300, 100}, "selection");
	UseMacLook(window);
	auto* view = static_cast<BTextView*>(window.AddChild(std::make_unique<BTextView>(
		gfx::Rect{10, 10, 210, 40}, "text", gfx::Rect{0, 0, 200, 30})));
	view->SetText("Hello");
	view->MakeFocus(true);
	BMessage activated(kWindowActivated);
	(void)activated.AddBool("active", true);
	window.DispatchMessage(&activated, &window);
	view->Select(0, 5);
	const gfx::Caps caps;
	const std::string dump = gfx::DumpText(*view->RecordTree(
		{caps, maclook::MacPalette(false), TextSystem::Default(), 1}));
	EXPECT_EQ(Count(dump, "color=(0.702 0.843 1 1)"), 1) << dump;
}


TEST(TextFieldTest, MatchesTheReferenceImages)
{
	// What is tested: The text field of macOS 26, light and dark, rendered
	//   by Skia at scale 2 in the size and place of the reference images
	//   (mac-reference/textfield.*.2x.png: the field 140 x 22 at (12, 12),
	//   its ring 1 outside it), compared pixel by pixel in the ring and 2
	//   points around it except the selected text, which the text view
	//   draws.
	// Success criteria: At least 97 % of the compared pixels are within 6 of
	//   the reference in every component. Measured: 99.5 % light and 99.2 %
	//   dark; the rest are the corners, which macOS rounds as a continuous
	//   curve.
	// Why it matters: The reference images are what the look imitates; this
	//   ties the ring's color, width and radius and the field's color to
	//   them.
	const auto look = maclook::CreateMacLook();
	for (const bool dark : {false, true}) {
		const std::string file = std::string("textfield") + (dark ? ".dark" : ".light")
			+ ".2x.png";
		SCOPED_TRACE(file);
		const auto expected = ReadReference(file);
		ASSERT_TRUE(expected.has_value()) << expected.error().message;
		const Palette palette = maclook::MacPalette(dark);
		gfx::Canvas canvas({0, 0, expected->Width() / 2.0f, expected->Height() / 2.0f});
		const gfx::Caps caps;
		DrawContext context{canvas, caps, palette, TextSystem::Default(), 2};
		gfx::Rect rect{11, 11, 153, 35};
		look->DrawTextControlBorder(context, rect, palette.Get(BColorWhich::PanelBackground),
			{}, kAllBorders);
		gfx::SkiaBackend backend;
		const auto image = test::RenderToImage(backend, *canvas.Finish(), 2,
			BackgroundOf(*expected));
		ASSERT_TRUE(image.has_value()) << image.error().message;

		// the field and 2 points around it, without the selected text
		const Agreement agreement = Compare(*image, *expected, 6,
			[](std::int32_t x, std::int32_t y) {
				const bool text = x >= 32 && x < 92 && y >= 26 && y < 66;
				return x >= 18 && x < 310 && y >= 18 && y < 74 && !text;
			});
		EXPECT_TRUE(agreement.AtLeast(97))
			<< agreement.matching << " of " << agreement.compared;
	}
}


TEST(TextFieldTest, MatchesItsSnapshot)
{
	// What is tested: Text fields 140 x 22 drawn with DrawTextControlBorder()
	//   - normal, focused and disabled - light and dark, rendered by Skia at
	//   scale 1 and 2 against TextFieldTest_TextFields.mac.skia.{1,2}x.png.
	// Success criteria: Equal within the anti-aliasing tolerance.
	// Why it matters: The reference images show one field; the snapshot pins
	//   the focus ring and the disabled field.
	const auto look = maclook::CreateMacLook();
	const ControlStateFlags states[] = {{}, ControlState::Focused, ControlState::Disabled};
	gfx::Canvas canvas({0, 0, 2 * 170, 3 * 34});
	const gfx::Caps caps;
	for (int scheme = 0; scheme < 2; scheme++) {
		const Palette palette = maclook::MacPalette(scheme != 0);
		DrawContext context{canvas, caps, palette, TextSystem::Default(), 1};
		const float left = scheme * 170.0f;
		canvas.FillRect({left, 0, left + 170, 3 * 34},
			{.color = palette.Get(BColorWhich::PanelBackground)});
		for (int row = 0; row < 3; row++) {
			gfx::Rect rect{left + 15, row * 34.0f + 6, left + 155, row * 34.0f + 28};
			look->DrawTextControlBorder(context, rect,
				palette.Get(BColorWhich::PanelBackground), states[row], kAllBorders);
		}
	}
	const gfx::DisplayListRef list = canvas.Finish();

	for (const float scale : {1.0f, 2.0f}) {
		gfx::SkiaBackend backend;
		const auto image = test::RenderToImage(backend, *list, scale);
		ASSERT_TRUE(image.has_value()) << image.error().message;
		EXPECT_IMAGE_SNAPSHOT(*image, "TextFields", {.look = "mac", .backend = "skia",
			.scale = scale, .tolerance = test::Tolerance::AntiAliased()});
	}
}


} // namespace
