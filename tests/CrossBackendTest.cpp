/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


// The look on NewGUI's two backends, as NewGUI's CrossBackendTest checks its
// own looks: every drawing method in every state, and the window frame,
// rendered by Skia and by Blend2D. The look draws almost only rounded and
// antialiased shapes, so the two must look alike (specification 21.2), not
// be equal pixel for pixel.


#include <maclook/MacLook.h>

#include <functional>
#include <string>
#include <utility>
#include <vector>

#include <gtest/gtest.h>

#include <ngui/Palette.h>
#include <ngui/WindowDecorator.h>
#include <ngui/gfx/Blend2DBackend.h>
#include <ngui/gfx/Canvas.h>
#include <ngui/gfx/SkiaBackend.h>
#include <ngui/test/Image.h>
#include <ngui/test/ImageCompare.h>
#include <ngui/test/Render.h>

#include "look/LookCalls.h"
#include "support/FixedTextSystem.h"


namespace {


using namespace ngui;


// \a list rendered by Skia (first) and by Blend2D (second) at \a scale.
std::pair<test::Image, test::Image>
RenderBoth(const gfx::DisplayList& list, float scale)
{
	gfx::SkiaBackend skia;
	gfx::Blend2DBackend blend2d;
	auto reference = test::RenderToImage(skia, list, scale);
	auto actual = test::RenderToImage(blend2d, list, scale);
	if (!reference.has_value() || !actual.has_value())
		return {};
	return {std::move(*reference), std::move(*actual)};
}


// A drawing method of the look under a name, drawn into a rectangle in a
// state (as NewGUI's test::LookCall).
struct Call {
	std::string	name;
	std::function<void(const ControlLook&, DrawContext&, gfx::Rect&, ControlStateFlags)> draw;
};


// The methods NewGUI added to Haiku's look interface, which
// test::EveryLookCall() does not list, each in the forms the look draws
// differently.
std::vector<Call>
NewGUIsCalls()
{
	const gfx::Color base{0.9f, 0.9f, 0.9f, 1};
	const gfx::Color red{1, 0, 0, 1};
	std::vector<Call> calls = {
		{"DrawSwitch", [=](const ControlLook& look, DrawContext& context, gfx::Rect& rect,
			ControlStateFlags flags) {
			gfx::Rect frame{rect.x0, rect.y0, rect.x0 + 54, rect.y0 + 24};
			look.DrawSwitch(context, frame, base, flags);
		}},
		{"DrawStepperButton", [=](const ControlLook& look, DrawContext& context,
			gfx::Rect& rect, ControlStateFlags flags) {
			gfx::Rect up{rect.x0, rect.y0, rect.x0 + 20, rect.y0 + 12};
			gfx::Rect down{rect.x0, rect.y0 + 12, rect.x0 + 20, rect.y0 + 24};
			look.DrawStepperButton(context, up, base, flags, ArrowDirection::Up);
			look.DrawStepperButton(context, down, base, flags, ArrowDirection::Down);
		}},
		{"DrawTabContentFrame", [=](const ControlLook& look, DrawContext& context,
			gfx::Rect& rect, ControlStateFlags) {
			look.DrawTabContentFrame(context, rect, base, kAllBorders);
		}},
		{"DrawOverlayScrollBar", [=](const ControlLook& look, DrawContext& context,
			gfx::Rect& rect, ControlStateFlags flags) {
			const gfx::Rect bar{rect.x0, rect.y1 - 16, rect.x1, rect.y1};
			const gfx::Rect thumb{rect.x0 + 20, bar.y0, rect.x0 + 60, bar.y1};
			look.DrawOverlayScrollBar(context, bar, thumb, base, flags,
				BOrientation::Horizontal, 1);
		}},
		{"DrawMenuShadow", [](const ControlLook& look, DrawContext& context, gfx::Rect& rect,
			ControlStateFlags) {
			look.DrawMenuShadow(context, rect.InsetByCopy(20, 8));
		}},
		{"DrawMenuItemMark", [](const ControlLook& look, DrawContext& context,
			gfx::Rect& rect, ControlStateFlags flags) {
			look.DrawMenuItemMark(context, {rect.x0, rect.y0, rect.x0 + 26, rect.y0 + 24},
				{0, 0, 0, 1}, flags);
		}},
		{"DrawColumnTitleBackground", [=](const ControlLook& look, DrawContext& context,
			gfx::Rect& rect, ControlStateFlags flags) {
			look.DrawColumnTitleBackground(context, rect, base, flags);
		}},
		{"DrawColumnTitleSeparator", [=](const ControlLook& look, DrawContext& context,
			gfx::Rect& rect, ControlStateFlags) {
			look.DrawColumnTitleSeparator(context, rect, base, base, BOrientation::Horizontal);
			look.DrawColumnTitleSeparator(context, {rect.x0 + 40, rect.y0, rect.x0 + 41,
				rect.y1}, base, base, BOrientation::Vertical);
		}},
		{"DrawSortIndicator", [=](const ControlLook& look, DrawContext& context,
			gfx::Rect& rect, ControlStateFlags) {
			look.DrawSortIndicator(context, {rect.x0, rect.y0, rect.x0 + 7, rect.y0 + 4.5f},
				base, true, true);
			look.DrawSortIndicator(context, {rect.x0 + 20, rect.y0, rect.x0 + 27,
				rect.y0 + 4.5f}, base, false, true);
		}},
	};
	for (const bool expanded : {false, true}) {
		calls.push_back({expanded ? "DrawDisclosure expanded" : "DrawDisclosure",
			[=](const ControlLook& look, DrawContext& context, gfx::Rect& rect,
				ControlStateFlags flags) {
				look.DrawDisclosure(context, {rect.x0, rect.y0, rect.x0 + 14, rect.y0 + 14},
					base, expanded, flags);
			}});
	}
	for (const ListKind kind : {ListKind::List, ListKind::Outline, ListKind::Columns,
			ListKind::SidebarList, ListKind::SidebarOutline}) {
		const std::string suffix = " kind " + std::to_string(static_cast<int>(kind));
		calls.push_back({"DrawListRow" + suffix, [=](const ControlLook& look,
			DrawContext& context, gfx::Rect& rect, ControlStateFlags flags) {
			look.DrawListRow(context, {rect.x0, rect.y0, rect.x1, rect.y0 + 24}, base, flags,
				kind);
		}});
		calls.push_back({"DrawListLatch" + suffix, [=](const ControlLook& look,
			DrawContext& context, gfx::Rect& rect, ControlStateFlags flags) {
			look.DrawListLatch(context, {rect.x0, rect.y0, rect.x0 + 14, rect.y0 + 14}, base,
				true, flags, kind);
		}});
	}
	calls.push_back({"DrawListRowBackground", [=](const ControlLook& look,
		DrawContext& context, gfx::Rect& rect, ControlStateFlags flags) {
		look.DrawListRowBackground(context, {rect.x0, rect.y0, rect.x1, rect.y0 + 24}, base,
			flags);
	}});
	for (const ColorWellStyle style : {ColorWellStyle::Default, ColorWellStyle::Minimal,
			ColorWellStyle::Expanded}) {
		calls.push_back({"DrawColorWell style " + std::to_string(static_cast<int>(style)),
			[=](const ControlLook& look, DrawContext& context, gfx::Rect& rect,
				ControlStateFlags flags) {
				const gfx::Size size = look.ColorWellSize(context.text, style);
				look.DrawColorWell(context, {rect.x0, rect.y0, rect.x0 + size.w,
					rect.y0 + size.h}, base, red, style, flags);
			}});
	}
	return calls;
}


// \a draw on 100 x 40 over the window's background, light and dark, in every
// state of test::LookStates(), at scale 1 and 2: Skia's and Blend2D's
// drawings look alike. Gives the number of pairs compared.
int
ExpectAlike(const std::string& name,
	const std::function<void(DrawContext&, gfx::Rect&, ControlStateFlags)>& draw)
{
	const test::FixedTextSystem text;
	const gfx::Caps caps;
	int compared = 0;
	for (const bool dark : {false, true}) {
		const Palette palette = maclook::MacPalette(dark);
		for (const ControlStateFlags state : test::LookStates()) {
			gfx::Canvas canvas({0, 0, 100, 40});
			canvas.FillRect({0, 0, 100, 40},
				{.color = palette.Get(BColorWhich::PanelBackground)});
			DrawContext context{canvas, caps, palette, text, 1};
			gfx::Rect rect{4, 4, 96, 36};
			draw(context, rect, state);
			const gfx::DisplayListRef list = canvas.Finish();
			for (const float scale : {1.0f, 2.0f}) {
				const auto [reference, actual] = RenderBoth(*list, scale);
				EXPECT_FALSE(reference.IsEmpty() || actual.IsEmpty()) << name;
				const test::RasterizerComparison alike = test::CompareRasterizers(reference,
					actual);
				EXPECT_TRUE(alike.passed) << name << " flags " << state.Raw()
					<< (dark ? " dark" : " light") << " scale " << scale << ": "
					<< alike.Describe();
				compared++;
			}
		}
	}
	return compared;
}


TEST(CrossBackendTest, EveryDrawingMethodLooksTheSame)
{
	// What is tested: Every drawing method of the macOS look in every state
	//   of NewGUI's test::LookStates(): Haiku's (test::EveryLookCall()) and
	//   NewGUI's additions (switch, stepper, tab view's pages, scroll bar over
	//   the content, menu shadow and check mark, column titles and sort
	//   indicator, latches, list rows of every kind, color well in its three
	//   styles), on 100 x 40 over the window's background, light and dark, at
	//   scale 1 and 2, rendered by Skia and by Blend2D.
	// Success criteria: Each pair looks alike as NewGUI's CompareRasterizers()
	//   judges two rasterizers: on average at most 3/255 apart, at most 0.5 %
	//   of the pixels more than 64/255; every image was rendered.
	// Why it matters: The look needs only NewGUI's core profile (level C2),
	//   so an application may run it on Blend2D (NGUI_BACKEND=blend2d); its
	//   measurements were checked with Skia only, and the two rasterizers may
	//   differ only where they antialias.
	const auto look = maclook::CreateMacLook();
	int compared = 0;
	for (const test::LookCall& call : test::EveryLookCall(*look))
		compared += ExpectAlike(call.name, call.draw);
	for (const Call& call : NewGUIsCalls()) {
		compared += ExpectAlike(call.name, [&](DrawContext& context, gfx::Rect& rect,
			ControlStateFlags flags) { call.draw(*look, context, rect, flags); });
	}
	EXPECT_GT(compared, 0);
}


TEST(CrossBackendTest, TheWindowFrameLooksTheSame)
{
	// What is tested: The look's window frame around a content of 200 x 100,
	//   titled "Window", active and inactive, light and dark, with its shadow,
	//   at scale 1 and 2, rendered by Skia and by Blend2D.
	// Success criteria: Each pair looks alike (CompareRasterizers(), as above).
	// Why it matters: The frame is drawn by the look too (NGUI_WINDOW_FRAMES=
	//   look); its rounded outline, shadow rings and round buttons are all
	//   antialiased.
	const test::FixedTextSystem text;
	const gfx::Caps caps;
	for (const bool dark : {false, true}) {
		for (const bool active : {true, false}) {
			auto frame = maclook::CreateMacLook()->CreateWindowDecorator(text);
			ASSERT_NE(frame, nullptr);
			frame->SetContentSize({200, 100});
			frame->SetTitle("Window");
			frame->SetFocus(active);
			const gfx::Rect bounds = frame->Bounds();
			const gfx::Rect area{0, 0, bounds.Width(), bounds.Height()};
			const Palette palette = maclook::MacPalette(dark);
			gfx::Canvas canvas(area);
			canvas.FillRect(area, {.color = palette.Get(BColorWhich::PanelBackground)});
			DrawContext context{canvas, caps, palette, text, 1};
			canvas.Save();
			canvas.Translate(-bounds.x0, -bounds.y0);
			frame->Draw(context);
			canvas.Restore();
			const gfx::DisplayListRef list = canvas.Finish();
			for (const float scale : {1.0f, 2.0f}) {
				const auto [reference, actual] = RenderBoth(*list, scale);
				ASSERT_FALSE(reference.IsEmpty() || actual.IsEmpty());
				const test::RasterizerComparison alike = test::CompareRasterizers(reference,
					actual);
				EXPECT_TRUE(alike.passed) << (active ? "active" : "inactive")
					<< (dark ? " dark" : " light") << " scale " << scale << ": "
					<< alike.Describe();
			}
		}
	}
}


} // namespace
