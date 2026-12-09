/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


#include <libmaclook/private/mac_window_decorator.hpp>

#include <algorithm>
#include <string>

#include <libngui/ControlLook.hpp>
#include <libngui/TextSystem.hpp>
#include <libngui/gfx/Canvas.hpp>

#include <libmaclook/private/mac_colors.hpp>


using namespace ngui;


namespace maclook {


namespace {


// The title bar (docs/mac-look-measurements.md, section 4, measured on
// mac-reference/window-plain-*.2x.png): 32 pt over the content, its last
// point the separator; the window's background, unified with the content.
constexpr float kTitleBarHeight = 32;
constexpr Shade kTitleBar{Hex(0xFFFFFF), Hex(0x1E1E1E)};
constexpr Shade kSeparator{Hex(0xE6E6E6), Hex(0x232323)};
// In dark mode a lighter edge along the top: 0.5 pt each
constexpr gfx::Color kDarkTopEdge = Hex(0x4B4B4B);
constexpr gfx::Color kDarkTopEdgeInner = Hex(0x353535);

// The outline around the window (screenshots/window-*.png): 1 pt, in light
// mode black at 20 %, in dark mode a gray line
constexpr float kBorder = 1;
constexpr Shade kOutline{Hex(0x000000, 0.2f), Hex(0x525554)};

// The corners, top and bottom alike (handmade screenshot, 2x): about 18 pt
// (a circle fits 17 to the continuous curve)
constexpr float kCornerRadius = 18;

// The shadow (screenshots/window-*.png): black, falling off linearly from
// the frame over 22 pt above it, 31 beside it and 50 below it (macOS throws
// it downwards); at the frame 19 % in light mode, 33 % in dark mode (beside
// it; macOS's is stronger below, weaker above). Drawn as rings of falling
// opacity, since NewGUI has no blur.
constexpr float kShadowTop = 22;
constexpr float kShadowSide = 31;
constexpr float kShadowBottom = 50;
constexpr float kShadowOpacity = 0.19f;
constexpr float kDarkShadowOpacity = 0.33f;
constexpr int kShadowRings = 16;

// The buttons: 14 pt across, centered at x = 16, 39 and 62, y = 16 of the
// title bar; a ring of 0.5 pt in a darker shade around the color
constexpr float kButtonSize = 14;
// The title bar keeps room for the three buttons in a window narrower than
// they are: the zoom button's right edge (69) and the margin left of the
// close button (9)
constexpr float kMinTitleBarWidth = 78;
constexpr float kButtonRing = 0.5f;
constexpr float kCloseCenterX = 16;
constexpr float kMinimizeCenterX = 39;
constexpr float kZoomCenterX = 62;
constexpr float kButtonCenterY = 16;
struct ButtonColors {
	Shade	fill;
	Shade	ring;
};
constexpr ButtonColors kClose{{Hex(0xFF5C5F), Hex(0xFF5C5F)}, {Hex(0xFF2025), Hex(0xEF1015)}};
constexpr ButtonColors kMinimize{{Hex(0xFAC800), Hex(0xFAC800)}, {Hex(0xF8B300), Hex(0xE8A400)}};
constexpr ButtonColors kZoom{{Hex(0x34C759), Hex(0x34C759)}, {Hex(0x00B21C), Hex(0x00A30C)}};
// An inactive window's buttons, and a button the window does without
constexpr ButtonColors kGray{{Hex(0xDCDCDC), Hex(0x414141)}, {Hex(0xCFCFCF), Hex(0x4D4D4D)}};
// The symbols under the mouse (mac-reference/screenshots/desktop-ampel-
// nativ.*.png, desktop-ampel4.*.png, 2x): the button's color darkened by
// half, evenly where the strokes cross (light and dark alike), strokes 2 pt
// wide with round ends; the × 7 pt across, the − 8 pt long. macOS's green
// button shows its full screen symbol; NewGUI's zooms, so the look draws a +,
// as long as the −. A pressed button (desktop-ampel4-gedrueckt.*.png) is
// 17 % darker, its symbol half of that. The measured colors:
// docs/mac-look-measurements.md section 4.
constexpr float kSymbolDarken = 0.5f;
constexpr float kSymbolWidth = 2;
constexpr float kCrossHalf = 2.5f;
constexpr float kBarHalf = 3;
constexpr float kPressedDarken = 0.17f;
constexpr gfx::Color kPressedShade = Hex(0x000000, kPressedDarken);

// The title: bold, starting at x = 84.5, its baseline 16 + 0.42 of the font
// size below the title bar's top (21.5 at 13 pt, as measured)
constexpr float kTitleX = 84.5f;
constexpr float kTitleRightMargin = 8;
constexpr float kTitleBaseline = 0.42f;
constexpr Shade kTitle{Hex(0x1F1F1F), Hex(0x9A9A9A)};
constexpr Shade kTitleInactive{Hex(0x858585), Hex(0x5F5F5F)};

// Where the window resizes: its right bottom corner over the whole rounding
// (the corner's radius into the content: one takes the visible curve
// anywhere, as on macOS 26; with 8 pt the curve's inner part did nothing,
// docs/desktop-test-macos.md) and 5 pt out into the shadow, where macOS
// also lets one take a window (not measured)
constexpr float kResizeInside = kCornerRadius;
constexpr float kResizeOutside = 5;
// The other edges and corners resize too (ResizeAreas()), as macOS's
// windows do: the outline and 4 pt out into the shadow; the left bottom
// corner over its rounding as the right one, the top corners 8 pt along
// the edges, which keeps the close button (from 9 pt) free (not measured)
constexpr float kEdgeOutside = 4;
constexpr float kTopCorner = 8;


bool
IsButton(WindowDecorator::Region region)
{
	return region == WindowDecorator::Region::CloseButton
		|| region == WindowDecorator::Region::MinimizeButton
		|| region == WindowDecorator::Region::ZoomButton;
}


} // namespace


MacWindowDecorator::MacWindowDecorator(const TextSystem& text)
	:
	WindowDecorator(text)
{
}


gfx::Rect
MacWindowDecorator::Bounds() const
{
	// the frame and its shadow (NewGUI specification 18.16)
	const gfx::Rect frame = _Frame();
	if (!_HasBorder())
		return frame;
	return {frame.x0 - kShadowSide, frame.y0 - kShadowTop, frame.x1 + kShadowSide,
		frame.y1 + kShadowBottom};
}


gfx::Rect
MacWindowDecorator::_Frame() const
{
	const gfx::Size size = ContentSize();
	if (!_HasBorder())
		return {0, 0, size.w, size.h};
	if (!_HasTitleBar())
		return {-kBorder, -kBorder, size.w + kBorder, size.h + kBorder};
	return {-kBorder, -kTitleBarHeight - kBorder, _BarWidth() + kBorder, size.h + kBorder};
}


gfx::Rect
MacWindowDecorator::_BodyFrame() const
{
	// the frame, but on the right no wider than the content and its outline
	const gfx::Rect frame = _Frame();
	return {frame.x0, frame.y0, std::min(frame.x1, ContentSize().w + kBorder), frame.y1};
}


std::vector<WindowDecorator::ResizeArea>
MacWindowDecorator::ResizeAreas() const
{
	if (!_HasBorder() || !IsResizable())
		return {};
	// strips along the outline, out into the shadow, and squares at the
	// corners, at the bottom over the rounding, at the top smaller; the
	// right bottom one is ResizeRect(); a small window keeps its middle
	const gfx::Rect frame = _Frame();
	// below the title bar the frame is as wide as the content, also where
	// the title bar reaches beyond it (a window narrower than its buttons)
	const gfx::Rect body = _BodyFrame();
	const float out = kEdgeOutside;
	const float top = std::min(kTopCorner, std::min(frame.Width(), frame.Height()) / 3);
	const float bottom = std::min(kCornerRadius, std::min(body.Width(), body.Height()) / 3);
	const float rightTop = body.x1 < frame.x1 ? 0 : frame.y0 + top;
	return {
		{{frame.x0 - out, frame.y0 + top, frame.x0 + kBorder, frame.y1 - bottom},
			Region::LeftBorder},
		{{body.x1 - kBorder, rightTop, body.x1 + out, body.y1 - bottom}, Region::RightBorder},
		{{frame.x0 + top, frame.y0 - out, frame.x1 - top, frame.y0 + kBorder},
			Region::TopBorder},
		{{body.x0 + bottom, body.y1 - kBorder, body.x1 - bottom, body.y1 + out},
			Region::BottomBorder},
		{{frame.x0 - out, frame.y0 - out, frame.x0 + top, frame.y0 + top},
			Region::LeftTopCorner},
		{{frame.x1 - top, frame.y0 - out, frame.x1 + out, frame.y0 + top},
			Region::RightTopCorner},
		{{frame.x0 - out, frame.y1 - bottom, frame.x0 + bottom, frame.y1 + out},
			Region::LeftBottomCorner}};
}


gfx::RRect
MacWindowDecorator::ContentShape() const
{
	if (!_HasBorder())
		return {{0, 0, 0, 0}, gfx::Radii::Uniform(0)};
	const gfx::Size size = ContentSize();
	const float inner = kCornerRadius - kBorder;
	const float top = _HasTitleBar() ? 0 : inner;
	return {{0, 0, size.w, size.h}, {top, top, inner, inner}};
}


std::vector<gfx::Rect>
MacWindowDecorator::Footprint() const
{
	if (!_HasBorder())
		return {};
	const gfx::Rect bounds = _Frame();
	const gfx::Size size = ContentSize();
	std::vector<gfx::Rect> footprint;
	if (_HasTitleBar())
		footprint.push_back(TitleBarRect());
	else
		footprint.push_back({-kBorder, -kBorder, size.w + kBorder, 0});
	footprint.push_back({-kBorder, 0, 0, size.h});
	footprint.push_back({size.w, 0, size.w + kBorder, size.h});
	footprint.push_back({-kBorder, size.h, size.w + kBorder, bounds.y1});
	// the corner that resizes reaches into the shadow, the other edges and
	// corners too: the window takes the mouse there
	if (const gfx::Rect corner = ResizeRect(); corner.x1 > corner.x0)
		footprint.push_back(corner);
	for (const ResizeArea& area : ResizeAreas())
		footprint.push_back(area.rect);
	return footprint;
}


WindowDecorator::Region
MacWindowDecorator::RegionAt(gfx::Point where) const
{
	if (!_HasBorder())
		return Region::None;
	for (const Region button : {Region::CloseButton, Region::MinimizeButton,
			Region::ZoomButton}) {
		if (ButtonRect(button).Contains(where))
			return button;
	}
	if (const gfx::Rect corner = ResizeRect(); corner.Contains(where))
		return Region::RightBottomCorner;
	if (TitleBarRect().Contains(where))
		return Region::TitleBar;

	const gfx::Rect bounds = _Frame();
	const gfx::Size size = ContentSize();
	if (!gfx::Rect{bounds.x0, bounds.y0, size.w + kBorder, bounds.y1}.Contains(where))
		return Region::None;
	const bool left = where.x < 0;
	const bool right = where.x >= size.w;
	const bool top = where.y < 0;
	const bool bottom = where.y >= size.h;
	if (bottom && left)
		return Region::LeftBottomCorner;
	if (bottom && right)
		return Region::RightBottomCorner;
	if (top && left)
		return Region::LeftTopCorner;
	if (top && right)
		return Region::RightTopCorner;
	if (left)
		return Region::LeftBorder;
	if (right)
		return Region::RightBorder;
	if (top)
		return Region::TopBorder;
	if (bottom)
		return Region::BottomBorder;
	return Region::None;
}


gfx::Rect
MacWindowDecorator::ButtonRect(Region button) const
{
	if (!_IsEnabled(button))
		return {0, 0, 0, 0};
	return _ButtonCircle(button);
}


gfx::Rect
MacWindowDecorator::TitleBarRect() const
{
	if (!_HasTitleBar())
		return {0, 0, 0, 0};
	return {-kBorder, -kTitleBarHeight - kBorder, _BarWidth() + kBorder, 0};
}


gfx::Rect
MacWindowDecorator::ResizeRect() const
{
	if (!_HasBorder() || !IsResizable())
		return {0, 0, 0, 0};
	const gfx::Size size = ContentSize();
	// at most a third of a small content, which keeps its middle
	const float insideX = std::min(kResizeInside, size.w / 3);
	const float insideY = std::min(kResizeInside, size.h / 3);
	return {size.w - insideX, size.h - insideY, size.w + kBorder + kResizeOutside,
		size.h + kBorder + kResizeOutside};
}


void
MacWindowDecorator::Draw(DrawContext& context)
{
	if (!_HasBorder())
		return;
	const Palette& palette = context.palette;
	gfx::Canvas& canvas = context.canvas;
	const gfx::Rect bounds = _Frame();
	const float radius = kCornerRadius;

	_DrawShadow(context);

	// the outline around the whole window, a ring rounded at every corner;
	// the content lies inside, cut to its rounded bottom corners
	// (ContentShape())
	const gfx::Paint outline{.color = kOutline.For(palette)};
	const gfx::Rect body = _BodyFrame();
	if (body.x1 >= bounds.x1) {
		canvas.FillRing({bounds, gfx::Radii::Uniform(radius)},
			{bounds.InsetByCopy(kBorder, kBorder), gfx::Radii::Uniform(radius - kBorder)}, outline);
	} else {
		// A window narrower than its buttons: the title bar reaches beyond
		// the content, the outline goes around both. The title bar's, its
		// bottom only beyond the content; the content's below it, from 1 pt
		// down, so that no point of the translucent line is drawn twice.
		const float inner = radius - kBorder;
		canvas.FillRing({{bounds.x0, bounds.y0, bounds.x1, kBorder}, {radius, radius, 0, 0}},
			{{bounds.x0 + kBorder, bounds.y0 + kBorder, bounds.x1 - kBorder, kBorder},
				{inner, inner, 0, 0}}, outline);
		canvas.FillRect({body.x1 - kBorder, 0, bounds.x1 - kBorder, kBorder}, outline);
		const gfx::Rect inside{body.x0 + kBorder, kBorder, body.x1 - kBorder,
			body.y1 - kBorder};
		const gfx::RRect outer{{body.x0, kBorder, body.x1, body.y1}, {0, 0, radius, radius}};
		if (!inside.IsEmpty())
			canvas.FillRing(outer, {inside, {0, 0, inner, inner}}, outline);
		else if (kBorder < body.y1)
			canvas.FillRRect(outer, outline);
	}
	if (!_HasTitleBar())
		return;

	// the title bar inside the outline, the separator its last point
	const gfx::Rect bar{0, bounds.y0 + kBorder, _BarWidth(), 0};
	const float inner = std::max(0.0f, radius - kBorder);
	if (palette.IsDark()) {
		canvas.FillRRect({bar, {inner, inner, 0, 0}}, {.color = kDarkTopEdge});
		canvas.FillRRect({{bar.x0, bar.y0 + 0.5f, bar.x1, bar.y1}, {inner, inner, 0, 0}},
			{.color = kDarkTopEdgeInner});
		canvas.FillRRect({{bar.x0, bar.y0 + 1, bar.x1, bar.y1}, {inner, inner, 0, 0}},
			{.color = kTitleBar.For(palette)});
	} else {
		canvas.FillRRect({bar, {inner, inner, 0, 0}}, {.color = kTitleBar.For(palette)});
	}
	canvas.FillRect({0, -1, _BarWidth(), 0}, {.color = kSeparator.For(palette)});

	for (const Region button : {Region::CloseButton, Region::MinimizeButton,
			Region::ZoomButton}) {
		_DrawButton(context, button);
	}
	_DrawTitle(context);
}


// The shadow around the frame: rings from the frame outwards, each wider by
// a sixteenth of the shadow's reach on every side and a little less opaque.
void
MacWindowDecorator::_DrawShadow(DrawContext& context) const
{
	// around the content's frame; a title bar reaching beyond it lies on
	// the shadow, not over a strip of it
	const gfx::Rect frame = _BodyFrame();
	const float opacity = context.palette.IsDark() ? kDarkShadowOpacity : kShadowOpacity;
	const auto level = [&frame](float u) {
		return gfx::RRect{{frame.x0 - kShadowSide * u, frame.y0 - kShadowTop * u,
			frame.x1 + kShadowSide * u, frame.y1 + kShadowBottom * u},
			gfx::Radii::Uniform(kCornerRadius + kShadowSide * u)};
	};
	for (int ring = 0; ring < kShadowRings; ring++) {
		const float inner = static_cast<float>(ring) / kShadowRings;
		const float outer = static_cast<float>(ring + 1) / kShadowRings;
		const float alpha = opacity * (1 - (inner + outer) / 2);
		context.canvas.FillRing(level(outer), level(inner), {.color = {0, 0, 0, alpha}});
	}
}


void
MacWindowDecorator::StateChanged(Change /*change*/)
{
	// The geometry follows from the state as it is asked for; nothing is
	// kept.
}


bool
MacWindowDecorator::_HasTitleBar() const
{
	const BWindowLook look = WindowLook();
	return look == BWindowLook::Titled || look == BWindowLook::Document
		|| look == BWindowLook::Floating;
}


float
MacWindowDecorator::_BarWidth() const
{
	return std::max(ContentSize().w, kMinTitleBarWidth);
}


bool
MacWindowDecorator::_HasBorder() const
{
	return WindowLook() != BWindowLook::NoBorder;
}


bool
MacWindowDecorator::_IsEnabled(Region button) const
{
	if (!_HasTitleBar())
		return false;
	switch (button) {
		case Region::CloseButton:
			return IsClosable();
		case Region::MinimizeButton:
			return IsMinimizable();
		case Region::ZoomButton:
			return IsZoomable();
		default:
			return false;
	}
}


gfx::Rect
MacWindowDecorator::_ButtonCircle(Region button) const
{
	float centerX = 0;
	switch (button) {
		case Region::CloseButton:
			centerX = kCloseCenterX;
			break;
		case Region::MinimizeButton:
			centerX = kMinimizeCenterX;
			break;
		case Region::ZoomButton:
			centerX = kZoomCenterX;
			break;
		default:
			return {0, 0, 0, 0};
	}
	const float centerY = -kTitleBarHeight + kButtonCenterY;
	const float half = kButtonSize / 2;
	return {centerX - half, centerY - half, centerX + half, centerY + half};
}


void
MacWindowDecorator::_DrawButton(DrawContext& context, Region button) const
{
	const gfx::Rect circle = _ButtonCircle(button);
	if (circle.IsEmpty())
		return;
	// colored in the active window, or in any while the mouse is over the
	// buttons; gray otherwise, and where the window does without the button
	const bool hover = IsButton(Hover());
	const bool enabled = _IsEnabled(button);
	ButtonColors colors = kGray;
	if (enabled && (IsFocus() || hover)) {
		colors = button == Region::CloseButton ? kClose
			: button == Region::MinimizeButton ? kMinimize : kZoom;
	}
	const Palette& palette = context.palette;
	gfx::Canvas& canvas = context.canvas;
	const float half = kButtonSize / 2;
	const gfx::Rect fill = circle.InsetByCopy(kButtonRing, kButtonRing);
	canvas.FillRing({circle, gfx::Radii::Uniform(half)},
		{fill, gfx::Radii::Uniform(half - kButtonRing)}, {.color = colors.ring.For(palette)});
	canvas.FillEllipse(fill, {.color = colors.fill.For(palette)});
	if (IsPressed(button))
		canvas.FillEllipse(circle, {.color = kPressedShade});

	if (!enabled || !hover)
		return;
	const float x = (circle.x0 + circle.x1) / 2;
	const float y = (circle.y0 + circle.y1) / 2;
	// opaque, so that the crossing strokes are no darker than the rest
	const gfx::Color color = colors.fill.For(palette);
	const float keep = (1 - kSymbolDarken) * (IsPressed(button) ? 1 - kPressedDarken : 1);
	const gfx::Paint symbol{.color = {color.r * keep, color.g * keep, color.b * keep, color.a},
		.strokeWidth = kSymbolWidth, .cap = gfx::Paint::Cap::Round};
	const float bar = kBarHalf;
	const float diagonal = kCrossHalf;
	switch (button) {
		case Region::CloseButton:
		{
			const gfx::Point first[] = {{x - diagonal, y - diagonal},
				{x + diagonal, y + diagonal}};
			const gfx::Point second[] = {{x - diagonal, y + diagonal},
				{x + diagonal, y - diagonal}};
			canvas.StrokePolyline(first, false, symbol);
			canvas.StrokePolyline(second, false, symbol);
			break;
		}
		case Region::MinimizeButton:
		{
			const gfx::Point line[] = {{x - bar, y}, {x + bar, y}};
			canvas.StrokePolyline(line, false, symbol);
			break;
		}
		default:
		{
			const gfx::Point across[] = {{x - bar, y}, {x + bar, y}};
			const gfx::Point down[] = {{x, y - bar}, {x, y + bar}};
			canvas.StrokePolyline(across, false, symbol);
			canvas.StrokePolyline(down, false, symbol);
			break;
		}
	}
}


void
MacWindowDecorator::_DrawTitle(DrawContext& context) const
{
	if (Title().empty())
		return;
	const TextSystem& text = context.text;
	const float width = _BarWidth() + kBorder - kTitleRightMargin - kTitleX;
	if (width <= 0)
		return;
	const std::string title = text.StringWidth(Title(), FontRole::Bold) <= width
		? Title() : text.Truncate(Title(), width, TruncationMode::End, FontRole::Bold);
	const float baseline = -kTitleBarHeight + kButtonCenterY
		+ kTitleBaseline * text.FontSize(FontRole::Bold);
	const Shade& color = IsFocus() ? kTitle : kTitleInactive;
	text.Shape(title, FontRole::Bold).Draw(context.canvas, {kTitleX, baseline},
		{.color = color.For(context.palette)});
}


} // namespace maclook
