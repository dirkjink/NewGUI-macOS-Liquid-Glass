/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


#include "MacControlLook.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

#include <ngui/FlatLook.h>

#include <maclook/MacLook.h>

#include "MacColors.h"
#include "MacWindowDecorator.h"


using namespace ngui;
using maclook::Hex;
using maclook::Shade;


namespace {


// Push button (section 1): rounded 6 pt, no outline, one flat color per state.
constexpr float kButtonRadius = 6;
constexpr Shade kButton{Hex(0xEBEBEB), Hex(0x303030)};
constexpr Shade kButtonPressed{Hex(0xD4D4D4), Hex(0x444444)};
constexpr Shade kButtonDisabled{Hex(0xF5F5F5), Hex(0x262626)};
constexpr gfx::Color kDefaultButtonText = Hex(0xFFFFFF);

// The accent colors come from the palette (MacPalette(), with the system's
// accent color): the default button BColorWhich::ControlHighlight (#007AFF),
// check box and radio button on BColorWhich::ControlMark (#0077F9 /
// #067DFF), the keyboard focus BColorWhich::KeyboardNavigation (#0067F4 /
// #1AA9FF) at half opacity, in the frame around the control (its width is
// not measured; the look takes the frame's).
constexpr float kFocusRingOpacity = 0.5f;
// Not measured: an accent pressed, darkened by what the push button darkens
// (#EBEBEB to #D4D4D4, about 10 %; #007AFF gives #006EE6).
constexpr float kPressedAccent = 0.9f;
// An accent disabled: at 44 % over the window's background. Fitted to the
// check box on and disabled (checkbox-disabled.*.2x.png: #8FC2FB light,
// #154981 dark; the rule gives #8FC3FC and #134881).
constexpr float kDisabledAccentOpacity = 0.44f;

// Check box and radio button (sections 1 and 3): a box of 16 pt, the check
// box rounded, the radio button round, no outline; off a light grey, on (and
// mixed) the accent with a white mark. The radius and the marks are fitted
// to mac-reference/{checkbox,radio}-*.2x.png, in points of the 16-point box:
// a circular radius of 5.5 comes closest to macOS's continuous corners
// (measured 4.5 to 5 by a circle fit, section 1).
constexpr float kMarkBoxSize = 16;
constexpr float kCheckBoxRadius = 5.5f;
constexpr Shade kMarkBoxOff{Hex(0xE6E6E6), Hex(0x343434)};
// Not measured: off and disabled (the off color at half opacity), and off
// pressed (as the pressed push button). On, the accent (above).
constexpr Shade kMarkBoxOffDisabled{Hex(0xE6E6E6, 0.5f), Hex(0x343434, 0.5f)};
constexpr Shade kMarkBoxOffPressed{Hex(0xD4D4D4), Hex(0x444444)};
// The mark: white, at half opacity when disabled (measured on
// checkbox-disabled.*.2x.png)
constexpr gfx::Color kMark = Hex(0xFFFFFF);
constexpr gfx::Color kMarkDisabled = Hex(0xFFFFFF, 0.5f);
// The check mark: a hook through three points, stroked 2 pt round
constexpr gfx::Point kCheckMark[] = {{3.95f, 8.7f}, {6.95f, 12.05f}, {11.8f, 4.65f}};
constexpr float kCheckMarkWidth = 2;
// The mixed state: a bar of 6.5 x 2 pt in the middle, rounded 1 pt
constexpr gfx::Rect kMixedMark{4.75f, 7, 11.25f, 9};
// The radio button's dot: 5 pt across, in the middle
constexpr float kRadioDot = 5;


// The frame around a button, for the focus ring, at the plain font's size
// 12 (as Haiku's frame insets, scaled with the font)
constexpr float kButtonFrameInset = 2;


// An accent color pressed: darker by kPressedAccent.
gfx::Color
Pressed(const gfx::Color& accent)
{
	return {accent.r * kPressedAccent, accent.g * kPressedAccent, accent.b * kPressedAccent,
		accent.a};
}


// An accent color disabled: at kDisabledAccentOpacity over the window's
// background of \a palette, opaque.
gfx::Color
Disabled(const gfx::Color& accent, const Palette& palette)
{
	const gfx::Color background = palette.Get(BColorWhich::PanelBackground);
	const auto over = [](float color, float under) {
		return kDisabledAccentOpacity * color + (1 - kDisabledAccentOpacity) * under;
	};
	return {over(accent.r, background.r), over(accent.g, background.g),
		over(accent.b, background.b), 1};
}


// The keyboard focus of \a palette, at half opacity.
gfx::Color
FocusRing(const Palette& palette)
{
	return palette.Get(BColorWhich::KeyboardNavigation).WithAlpha(kFocusRingOpacity);
}


// The radii of a rounded rectangle whose sides not in \a borders join a
// neighbour: the corners on such a side are square.
gfx::Radii
CornerRadii(float leftTop, float rightTop, float leftBottom, float rightBottom,
	BorderFlags borders)
{
	const bool left = borders.Has(Border::Left);
	const bool right = borders.Has(Border::Right);
	const bool top = borders.Has(Border::Top);
	const bool bottom = borders.Has(Border::Bottom);
	return {left && top ? leftTop : 0, right && top ? rightTop : 0,
		right && bottom ? rightBottom : 0, left && bottom ? leftBottom : 0};
}


// \a rect shrunk by \a inset on the sides in \a borders.
gfx::Rect
Inset(const gfx::Rect& rect, float inset, BorderFlags borders)
{
	return {rect.x0 + (borders.Has(Border::Left) ? inset : 0),
		rect.y0 + (borders.Has(Border::Top) ? inset : 0),
		rect.x1 - (borders.Has(Border::Right) ? inset : 0),
		rect.y1 - (borders.Has(Border::Bottom) ? inset : 0)};
}


// The radii grown by \a inset, for the ring around them
gfx::Radii
Grown(const gfx::Radii& radii, float inset)
{
	const auto grow = [inset](float radius) { return radius > 0 ? radius + inset : 0; };
	return {grow(radii.tl), grow(radii.tr), grow(radii.br), grow(radii.bl)};
}


// The text color of a label: white on an enabled default button, otherwise
// as the caller asks.
const gfx::Color*
LabelColor(ControlStateFlags flags, const gfx::Color* textColor)
{
	if (flags.Has(ControlState::DefaultButton) && !flags.Has(ControlState::Disabled))
		return &kDefaultButtonText;
	return textColor;
}


} // namespace


namespace maclook {


MacControlLook::MacControlLook()
	:
	fBase(CreateFlatLook())
{
}


LookInfo
MacControlLook::Info() const
{
	// C2 for the flat look's linear gradients, as long as it draws parts
	// of this look
	return {kMacLookId, "macOS", 1, ConformanceLevel::C2, {}};
}


BAlignment
MacControlLook::DefaultLabelAlignment() const
{
	return fBase->DefaultLabelAlignment();
}


float
MacControlLook::DefaultLabelSpacing(const TextSystem& text) const
{
	return fBase->DefaultLabelSpacing(text);
}


float
MacControlLook::DefaultItemSpacing(const TextSystem& text) const
{
	return fBase->DefaultItemSpacing(text);
}


void
MacControlLook::DrawButtonFrame(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& /*base*/, const gfx::Color& /*background*/, ControlStateFlags flags,
	BorderFlags borders) const
{
	_DrawButtonFrame(context, rect, CornerRadii(kButtonRadius, kButtonRadius, kButtonRadius,
		kButtonRadius, borders), flags, borders);
}


void
MacControlLook::DrawButtonFrame(DrawContext& context, gfx::Rect& rect, float radius,
	const gfx::Color& /*base*/, const gfx::Color& /*background*/, ControlStateFlags flags,
	BorderFlags borders) const
{
	_DrawButtonFrame(context, rect, CornerRadii(radius, radius, radius, radius, borders),
		flags, borders);
}


void
MacControlLook::DrawButtonFrame(DrawContext& context, gfx::Rect& rect,
	float leftTopRadius, float rightTopRadius, float leftBottomRadius,
	float rightBottomRadius, const gfx::Color& /*base*/, const gfx::Color& /*background*/,
	ControlStateFlags flags, BorderFlags borders) const
{
	_DrawButtonFrame(context, rect, CornerRadii(leftTopRadius, rightTopRadius,
		leftBottomRadius, rightBottomRadius, borders), flags, borders);
}


void
MacControlLook::DrawButtonBackground(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& /*base*/, ControlStateFlags flags, BorderFlags borders,
	BOrientation /*orientation*/) const
{
	_DrawButtonBackground(context, rect, CornerRadii(kButtonRadius, kButtonRadius,
		kButtonRadius, kButtonRadius, borders), flags, borders);
}


void
MacControlLook::DrawButtonBackground(DrawContext& context, gfx::Rect& rect, float radius,
	const gfx::Color& /*base*/, ControlStateFlags flags, BorderFlags borders,
	BOrientation /*orientation*/) const
{
	_DrawButtonBackground(context, rect, CornerRadii(radius, radius, radius, radius, borders),
		flags, borders);
}


void
MacControlLook::DrawButtonBackground(DrawContext& context, gfx::Rect& rect,
	float leftTopRadius, float rightTopRadius, float leftBottomRadius,
	float rightBottomRadius, const gfx::Color& /*base*/, ControlStateFlags flags,
	BorderFlags borders, BOrientation /*orientation*/) const
{
	_DrawButtonBackground(context, rect, CornerRadii(leftTopRadius, rightTopRadius,
		leftBottomRadius, rightBottomRadius, borders), flags, borders);
}


void
MacControlLook::DrawMenuBarBackground(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BorderFlags borders) const
{
	fBase->DrawMenuBarBackground(context, rect, base, flags, borders);
}


void
MacControlLook::DrawMenuFieldFrame(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, const gfx::Color& background, ControlStateFlags flags,
	BorderFlags borders) const
{
	fBase->DrawMenuFieldFrame(context, rect, base, background, flags, borders);
}


void
MacControlLook::DrawMenuFieldFrame(DrawContext& context, gfx::Rect& rect, float radius,
	const gfx::Color& base, const gfx::Color& background, ControlStateFlags flags,
	BorderFlags borders) const
{
	fBase->DrawMenuFieldFrame(context, rect, radius, base, background, flags, borders);
}


void
MacControlLook::DrawMenuFieldFrame(DrawContext& context, gfx::Rect& rect,
	float leftTopRadius, float rightTopRadius, float leftBottomRadius,
	float rightBottomRadius, const gfx::Color& base, const gfx::Color& background,
	ControlStateFlags flags, BorderFlags borders) const
{
	fBase->DrawMenuFieldFrame(context, rect, leftTopRadius, rightTopRadius,
		leftBottomRadius, rightBottomRadius, base, background, flags, borders);
}


void
MacControlLook::DrawMenuFieldBackground(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, bool popupIndicator, ControlStateFlags flags) const
{
	fBase->DrawMenuFieldBackground(context, rect, base, popupIndicator, flags);
}


void
MacControlLook::DrawMenuFieldBackground(DrawContext& context, gfx::Rect& rect,
	float radius, const gfx::Color& base, bool popupIndicator,
	ControlStateFlags flags) const
{
	fBase->DrawMenuFieldBackground(context, rect, radius, base, popupIndicator, flags);
}


void
MacControlLook::DrawMenuFieldBackground(DrawContext& context, gfx::Rect& rect,
	float leftTopRadius, float rightTopRadius, float leftBottomRadius,
	float rightBottomRadius, const gfx::Color& base, bool popupIndicator,
	ControlStateFlags flags) const
{
	fBase->DrawMenuFieldBackground(context, rect, leftTopRadius, rightTopRadius,
		leftBottomRadius, rightBottomRadius, base, popupIndicator, flags);
}


void
MacControlLook::DrawMenuFieldBackground(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BorderFlags borders) const
{
	fBase->DrawMenuFieldBackground(context, rect, base, flags, borders);
}


void
MacControlLook::DrawMenuBackground(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BorderFlags borders) const
{
	fBase->DrawMenuBackground(context, rect, base, flags, borders);
}


void
MacControlLook::DrawMenuItemBackground(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BorderFlags borders) const
{
	fBase->DrawMenuItemBackground(context, rect, base, flags, borders);
}


void
MacControlLook::DrawStatusBar(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, const gfx::Color& barColor, float progressPosition) const
{
	fBase->DrawStatusBar(context, rect, base, barColor, progressPosition);
}


void
MacControlLook::DrawCheckBox(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& /*base*/, ControlStateFlags flags) const
{
	const gfx::Rect box = _DrawMarkBox(context, rect, kCheckBoxRadius, flags);
	const float unit = (box.x1 - box.x0) / kMarkBoxSize;
	const gfx::Color mark = flags.Has(ControlState::Disabled) ? kMarkDisabled : kMark;
	const auto at = [&box, unit](gfx::Point point) {
		return gfx::Point{box.x0 + point.x * unit, box.y0 + point.y * unit};
	};
	if (flags.Has(ControlState::PartiallyActivated)) {
		const gfx::Point from = at({kMixedMark.x0, kMixedMark.y0});
		const gfx::Point to = at({kMixedMark.x1, kMixedMark.y1});
		context.canvas.FillRRect({{from.x, from.y, to.x, to.y}, gfx::Radii::Uniform(unit)},
			{.color = mark});
	} else if (flags.Has(ControlState::Activated)) {
		const gfx::Point points[] = {at(kCheckMark[0]), at(kCheckMark[1]), at(kCheckMark[2])};
		context.canvas.StrokePolyline(points, false, {.color = mark,
			.strokeWidth = kCheckMarkWidth * unit, .cap = gfx::Paint::Cap::Round,
			.join = gfx::Paint::Join::Round});
	}
	rect = box;
}


void
MacControlLook::DrawRadioButton(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& /*base*/, ControlStateFlags flags) const
{
	const gfx::Rect box = _DrawMarkBox(context, rect, kMarkBoxSize / 2, flags);
	if (flags.HasAny(ControlState::Activated | ControlState::PartiallyActivated)) {
		const float dot = kRadioDot * (box.x1 - box.x0) / kMarkBoxSize;
		const float x = (box.x0 + box.x1) / 2;
		const float y = (box.y0 + box.y1) / 2;
		context.canvas.FillEllipse({x - dot / 2, y - dot / 2, x + dot / 2, y + dot / 2},
			{.color = flags.Has(ControlState::Disabled) ? kMarkDisabled : kMark});
	}
	rect = box;
}


void
MacControlLook::DrawScrollBarBackground(DrawContext& context, gfx::Rect& rect1,
	gfx::Rect& rect2, const gfx::Color& base, ControlStateFlags flags,
	BOrientation orientation) const
{
	fBase->DrawScrollBarBackground(context, rect1, rect2, base, flags, orientation);
}


void
MacControlLook::DrawScrollBarBackground(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BOrientation orientation) const
{
	fBase->DrawScrollBarBackground(context, rect, base, flags, orientation);
}


void
MacControlLook::DrawScrollViewFrame(DrawContext& context, gfx::Rect& rect,
	gfx::Rect verticalScrollBarFrame, gfx::Rect horizontalScrollBarFrame,
	const gfx::Color& base, BBorderStyle borderStyle, ControlStateFlags flags,
	BorderFlags borders) const
{
	fBase->DrawScrollViewFrame(context, rect, verticalScrollBarFrame,
		horizontalScrollBarFrame, base, borderStyle, flags, borders);
}


void
MacControlLook::DrawArrowShape(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ArrowDirection direction, ControlStateFlags flags,
	float tint) const
{
	fBase->DrawArrowShape(context, rect, base, direction, flags, tint);
}


gfx::Color
MacControlLook::SliderBarColor(const Palette& palette, const gfx::Color& base) const
{
	return fBase->SliderBarColor(palette, base);
}


void
MacControlLook::DrawSliderBar(DrawContext& context, gfx::Rect rect,
	const gfx::Color& base, gfx::Color leftFillColor, gfx::Color rightFillColor,
	float sliderScale, ControlStateFlags flags, BOrientation orientation) const
{
	fBase->DrawSliderBar(context, rect, base, leftFillColor, rightFillColor, sliderScale,
		flags, orientation);
}


void
MacControlLook::DrawSliderBar(DrawContext& context, gfx::Rect rect,
	const gfx::Color& base, gfx::Color fillColor, ControlStateFlags flags,
	BOrientation orientation) const
{
	fBase->DrawSliderBar(context, rect, base, fillColor, flags, orientation);
}


void
MacControlLook::DrawSliderThumb(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BOrientation orientation) const
{
	fBase->DrawSliderThumb(context, rect, base, flags, orientation);
}


void
MacControlLook::DrawSliderTriangle(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BOrientation orientation) const
{
	fBase->DrawSliderTriangle(context, rect, base, flags, orientation);
}


void
MacControlLook::DrawSliderTriangle(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, const gfx::Color& fill, ControlStateFlags flags,
	BOrientation orientation) const
{
	fBase->DrawSliderTriangle(context, rect, base, fill, flags, orientation);
}


void
MacControlLook::DrawSliderHashMarks(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, std::int32_t count, BHashMarkLocation location,
	ControlStateFlags flags, BOrientation orientation) const
{
	fBase->DrawSliderHashMarks(context, rect, base, count, location, flags, orientation);
}


void
MacControlLook::DrawActiveTab(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BorderFlags borders, Border side,
	std::int32_t index, std::int32_t selected, std::int32_t first,
	std::int32_t last) const
{
	fBase->DrawActiveTab(context, rect, base, flags, borders, side, index, selected, first,
		last);
}


void
MacControlLook::DrawInactiveTab(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BorderFlags borders, Border side,
	std::int32_t index, std::int32_t selected, std::int32_t first,
	std::int32_t last) const
{
	fBase->DrawInactiveTab(context, rect, base, flags, borders, side, index, selected,
		first, last);
}


void
MacControlLook::DrawSplitter(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, BOrientation orientation, ControlStateFlags flags,
	BorderFlags borders) const
{
	fBase->DrawSplitter(context, rect, base, orientation, flags, borders);
}


void
MacControlLook::DrawBorder(DrawContext& context, gfx::Rect& rect, const gfx::Color& base,
	BBorderStyle borderStyle, ControlStateFlags flags, BorderFlags borders) const
{
	fBase->DrawBorder(context, rect, base, borderStyle, flags, borders);
}


void
MacControlLook::DrawRaisedBorder(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BorderFlags borders) const
{
	fBase->DrawRaisedBorder(context, rect, base, flags, borders);
}


void
MacControlLook::DrawGroupFrame(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, BorderFlags borders) const
{
	fBase->DrawGroupFrame(context, rect, base, borders);
}


void
MacControlLook::DrawTextControlBorder(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BorderFlags borders) const
{
	fBase->DrawTextControlBorder(context, rect, base, flags, borders);
}


void
MacControlLook::DrawLabel(DrawContext& context, std::string_view label, gfx::Rect rect,
	const gfx::Color& base, ControlStateFlags flags, const gfx::Color* textColor) const
{
	fBase->DrawLabel(context, label, rect, base, flags, LabelColor(flags, textColor));
}


void
MacControlLook::DrawLabel(DrawContext& context, std::string_view label, gfx::Rect rect,
	const gfx::Color& base, ControlStateFlags flags, const BAlignment& alignment,
	const gfx::Color* textColor) const
{
	fBase->DrawLabel(context, label, rect, base, flags, alignment,
		LabelColor(flags, textColor));
}


void
MacControlLook::DrawLabel(DrawContext& context, std::string_view label,
	const gfx::Color& base, ControlStateFlags flags, const gfx::Point& where,
	const gfx::Color* textColor) const
{
	fBase->DrawLabel(context, label, base, flags, where, LabelColor(flags, textColor));
}


void
MacControlLook::DrawLabel(DrawContext& context, std::string_view label,
	gfx::ImageHandle icon, gfx::Rect rect, const gfx::Color& base,
	ControlStateFlags flags, const BAlignment& alignment,
	const gfx::Color* textColor) const
{
	fBase->DrawLabel(context, label, icon, rect, base, flags, alignment,
		LabelColor(flags, textColor));
}


Insets
MacControlLook::FrameInsets(const TextSystem& text, FrameType frameType,
	ControlStateFlags flags) const
{
	// A default button is as large as any other: the accent color marks it,
	// not a wider frame as in Haiku's looks.
	if (frameType == FrameType::Button) {
		const float inset = _ButtonFrameInset(text);
		return {inset, inset, inset, inset};
	}
	return fBase->FrameInsets(text, frameType, flags);
}


Insets
MacControlLook::BackgroundInsets(const TextSystem& text, BackgroundType backgroundType,
	ControlStateFlags flags) const
{
	return fBase->BackgroundInsets(text, backgroundType, flags);
}


void
MacControlLook::DrawButtonWithPopUpBackground(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BorderFlags borders,
	BOrientation orientation) const
{
	fBase->DrawButtonWithPopUpBackground(context, rect, base, flags, borders, orientation);
}


void
MacControlLook::DrawButtonWithPopUpBackground(DrawContext& context, gfx::Rect& rect,
	float radius, const gfx::Color& base, ControlStateFlags flags, BorderFlags borders,
	BOrientation orientation) const
{
	fBase->DrawButtonWithPopUpBackground(context, rect, radius, base, flags, borders,
		orientation);
}


void
MacControlLook::DrawButtonWithPopUpBackground(DrawContext& context, gfx::Rect& rect,
	float leftTopRadius, float rightTopRadius, float leftBottomRadius,
	float rightBottomRadius, const gfx::Color& base, ControlStateFlags flags,
	BorderFlags borders, BOrientation orientation) const
{
	fBase->DrawButtonWithPopUpBackground(context, rect, leftTopRadius, rightTopRadius,
		leftBottomRadius, rightBottomRadius, base, flags, borders, orientation);
}


void
MacControlLook::DrawTabFrame(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BorderFlags borders,
	BBorderStyle borderStyle, Border side) const
{
	fBase->DrawTabFrame(context, rect, base, flags, borders, borderStyle, side);
}


void
MacControlLook::DrawScrollBarButton(DrawContext& context, gfx::Rect rect,
	const gfx::Color& base, const gfx::Color& text, ControlStateFlags flags,
	ArrowDirection direction, BOrientation orientation, bool down) const
{
	fBase->DrawScrollBarButton(context, rect, base, text, flags, direction, orientation,
		down);
}


void
MacControlLook::DrawScrollBarThumb(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BOrientation orientation,
	KnobStyle knobStyle) const
{
	fBase->DrawScrollBarThumb(context, rect, base, flags, orientation, knobStyle);
}


void
MacControlLook::DrawScrollBarBorder(DrawContext& context, gfx::Rect rect,
	const gfx::Color& base, ControlStateFlags flags, BOrientation orientation) const
{
	fBase->DrawScrollBarBorder(context, rect, base, flags, orientation);
}


float
MacControlLook::ScrollBarWidth(const TextSystem& text, BOrientation orientation) const
{
	return fBase->ScrollBarWidth(text, orientation);
}


ControlStateFlags
MacControlLook::Flags(const BControl& control) const
{
	return fBase->Flags(control);
}


void
MacControlLook::_DrawButtonFrame(DrawContext& context, gfx::Rect& rect,
	const gfx::Radii& radii, ControlStateFlags flags, BorderFlags borders) const
{
	// No outline (section 2): the frame holds only the focus ring.
	const gfx::Rect inner = Inset(rect, _ButtonFrameInset(context.text), borders);
	if (flags.Has(ControlState::Focused) && !flags.Has(ControlState::Disabled)
		&& inner.x0 < inner.x1 && inner.y0 < inner.y1) {
		const float inset = _ButtonFrameInset(context.text);
		context.canvas.FillRing({rect, Grown(radii, inset)}, {inner, radii},
			{.color = FocusRing(context.palette)});
	}
	rect = inner;
}


void
MacControlLook::_DrawButtonBackground(DrawContext& context, gfx::Rect& rect,
	const gfx::Radii& radii, ControlStateFlags flags, BorderFlags borders) const
{
	const bool pressed = flags.HasAny(ControlState::Clicked | ControlState::Activated
		| ControlState::PartiallyActivated);
	// A flat button (a toolbar's) shows its surface only under the mouse or
	// while it is pressed or on.
	const bool visible = !flags.Has(ControlState::Flat) || pressed
		|| (flags.Has(ControlState::Hover) && !flags.Has(ControlState::Disabled));
	if (visible) {
		const Palette& palette = context.palette;
		const gfx::Color accent = palette.Get(BColorWhich::ControlHighlight);
		gfx::Color color = kButton.For(palette);
		if (flags.Has(ControlState::Disabled))
			color = kButtonDisabled.For(palette);
		else if (flags.Has(ControlState::DefaultButton))
			color = pressed ? Pressed(accent) : accent;
		else if (pressed)
			color = kButtonPressed.For(palette);
		context.canvas.FillRRect({rect, radii}, {.color = color});
	}

	// The label's room, as in the flat look (BackgroundInsets())
	const Insets insets = BackgroundInsets(context.text, BackgroundType::Button, flags);
	rect.x0 += borders.Has(Border::Left) ? insets.left : 0;
	rect.y0 += borders.Has(Border::Top) ? insets.top : 0;
	rect.x1 -= borders.Has(Border::Right) ? insets.right : 0;
	rect.y1 -= borders.Has(Border::Bottom) ? insets.bottom : 0;
}


// The box of a check box or radio button: the largest square in the middle
// of \a rect, rounded by \a radiusPer16 at 16 pt, filled with the color of
// its state; with the keyboard focus, the ring takes the outer 2 pt of 16
// and the fill the rest, so that the box keeps its size. Gives the square.
gfx::Rect
MacControlLook::_DrawMarkBox(DrawContext& context, const gfx::Rect& rect, float radiusPer16,
	ControlStateFlags flags) const
{
	const float size = std::max(0.0f, std::min(rect.x1 - rect.x0, rect.y1 - rect.y0));
	const float x0 = rect.x0 + (rect.x1 - rect.x0 - size) / 2;
	const float y0 = rect.y0 + (rect.y1 - rect.y0 - size) / 2;
	const gfx::Rect box{x0, y0, x0 + size, y0 + size};
	if (size <= 0)
		return box;
	const float unit = size / kMarkBoxSize;

	const Palette& palette = context.palette;
	const bool on = flags.HasAny(ControlState::Activated | ControlState::PartiallyActivated);
	const bool disabled = flags.Has(ControlState::Disabled);
	const bool pressed = flags.Has(ControlState::Clicked) && !disabled;
	const gfx::Color accent = palette.Get(BColorWhich::ControlMark);
	gfx::Color color = on ? accent : kMarkBoxOff.For(palette);
	if (disabled)
		color = on ? Disabled(accent, palette) : kMarkBoxOffDisabled.For(palette);
	else if (pressed)
		color = on ? Pressed(accent) : kMarkBoxOffPressed.For(palette);

	gfx::Rect fill = box;
	float radius = radiusPer16 * unit;
	if (flags.Has(ControlState::Focused) && !disabled) {
		const float ring = std::max(1.0f, std::round(2 * unit));
		fill = {box.x0 + ring, box.y0 + ring, box.x1 - ring, box.y1 - ring};
		context.canvas.FillRing({box, gfx::Radii::Uniform(radius)},
			{fill, gfx::Radii::Uniform(std::max(0.0f, radius - ring))},
			{.color = FocusRing(palette)});
		radius = std::max(0.0f, radius - ring);
	}
	if (fill.x0 < fill.x1)
		context.canvas.FillRRect({fill, gfx::Radii::Uniform(radius)}, {.color = color});
	return box;
}


float
MacControlLook::_ButtonFrameInset(const TextSystem& text) const
{
	return std::ceil(kButtonFrameInset * text.FontSize(FontRole::Plain) / 12.0f);
}


std::optional<Palette>
MacControlLook::Colors(bool dark, const std::optional<gfx::Color>& accent) const
{
	return MacPalette(dark, accent);
}


std::unique_ptr<WindowDecorator>
MacControlLook::CreateWindowDecorator(const TextSystem& text) const
{
	return std::make_unique<MacWindowDecorator>(text);
}


std::shared_ptr<const ControlLook>
CreateMacLook()
{
	return std::make_shared<const MacControlLook>();
}


bool
RegisterMacLook(LookRegistry& registry)
{
	return registry.Register(std::string(kMacLookId), CreateMacLook);
}


} // namespace maclook
