/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


#include "MacControlLook.h"

#include <cmath>
#include <cstdint>

#include <ngui/FlatLook.h>

#include <maclook/MacLook.h>


using namespace ngui;


namespace {


// The colors of docs/mac-look-masse.md (section 3), light and dark.
struct Shade {
	gfx::Color	light;
	gfx::Color	dark;

	gfx::Color For(const Palette& palette) const { return palette.IsDark() ? dark : light; }
};


constexpr gfx::Color
Hex(std::uint32_t rgb, float alpha = 1.0f)
{
	return gfx::Color::FromRgba8(static_cast<std::uint8_t>(rgb >> 16),
		static_cast<std::uint8_t>(rgb >> 8), static_cast<std::uint8_t>(rgb), 255)
		.WithAlpha(alpha);
}


// Push button (section 1): rounded 6 pt, no outline, one flat color per state.
constexpr float kButtonRadius = 6;
constexpr Shade kButton{Hex(0xEBEBEB), Hex(0x303030)};
constexpr Shade kButtonPressed{Hex(0xD4D4D4), Hex(0x444444)};
constexpr Shade kButtonDisabled{Hex(0xF5F5F5), Hex(0x262626)};
constexpr Shade kDefaultButton{Hex(0x007AFF), Hex(0x007AFF)};
// Not measured: the default button while pressed, the accent darkened by
// what the normal button darkens (#EBEBEB to #D4D4D4, about 10 %).
constexpr Shade kDefaultButtonPressed{Hex(0x006EE6), Hex(0x006EE6)};
constexpr gfx::Color kDefaultButtonText = Hex(0xFFFFFF);
// The keyboard focus (section 3): the accent at half opacity, in the frame
// around the button. Its width is not measured; the look takes the frame's.
constexpr Shade kFocusRing{Hex(0x0067F4, 0.5f), Hex(0x1AA9FF, 0.5f)};

// The frame around a button, for the focus ring, at the plain font's size
// 12 (as Haiku's frame insets, scaled with the font)
constexpr float kButtonFrameInset = 2;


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
	const gfx::Color& base, ControlStateFlags flags) const
{
	fBase->DrawCheckBox(context, rect, base, flags);
}


void
MacControlLook::DrawRadioButton(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags) const
{
	fBase->DrawRadioButton(context, rect, base, flags);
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
			{.color = kFocusRing.For(context.palette)});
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
		gfx::Color color = kButton.For(palette);
		if (flags.Has(ControlState::Disabled))
			color = kButtonDisabled.For(palette);
		else if (flags.Has(ControlState::DefaultButton))
			color = pressed ? kDefaultButtonPressed.For(palette) : kDefaultButton.For(palette);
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


float
MacControlLook::_ButtonFrameInset(const TextSystem& text) const
{
	return std::ceil(kButtonFrameInset * text.FontSize(FontRole::Plain) / 12.0f);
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
