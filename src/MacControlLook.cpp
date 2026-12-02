/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


#include "MacControlLook.h"

#include <ngui/FlatLook.h>

#include <maclook/MacLook.h>


using namespace ngui;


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
	const gfx::Color& base, const gfx::Color& background, ControlStateFlags flags,
	BorderFlags borders) const
{
	fBase->DrawButtonFrame(context, rect, base, background, flags, borders);
}


void
MacControlLook::DrawButtonFrame(DrawContext& context, gfx::Rect& rect, float radius,
	const gfx::Color& base, const gfx::Color& background, ControlStateFlags flags,
	BorderFlags borders) const
{
	fBase->DrawButtonFrame(context, rect, radius, base, background, flags, borders);
}


void
MacControlLook::DrawButtonFrame(DrawContext& context, gfx::Rect& rect,
	float leftTopRadius, float rightTopRadius, float leftBottomRadius,
	float rightBottomRadius, const gfx::Color& base, const gfx::Color& background,
	ControlStateFlags flags, BorderFlags borders) const
{
	fBase->DrawButtonFrame(context, rect, leftTopRadius, rightTopRadius, leftBottomRadius,
		rightBottomRadius, base, background, flags, borders);
}


void
MacControlLook::DrawButtonBackground(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BorderFlags borders,
	BOrientation orientation) const
{
	fBase->DrawButtonBackground(context, rect, base, flags, borders, orientation);
}


void
MacControlLook::DrawButtonBackground(DrawContext& context, gfx::Rect& rect, float radius,
	const gfx::Color& base, ControlStateFlags flags, BorderFlags borders,
	BOrientation orientation) const
{
	fBase->DrawButtonBackground(context, rect, radius, base, flags, borders, orientation);
}


void
MacControlLook::DrawButtonBackground(DrawContext& context, gfx::Rect& rect,
	float leftTopRadius, float rightTopRadius, float leftBottomRadius,
	float rightBottomRadius, const gfx::Color& base, ControlStateFlags flags,
	BorderFlags borders, BOrientation orientation) const
{
	fBase->DrawButtonBackground(context, rect, leftTopRadius, rightTopRadius,
		leftBottomRadius, rightBottomRadius, base, flags, borders, orientation);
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
	fBase->DrawLabel(context, label, rect, base, flags, textColor);
}


void
MacControlLook::DrawLabel(DrawContext& context, std::string_view label, gfx::Rect rect,
	const gfx::Color& base, ControlStateFlags flags, const BAlignment& alignment,
	const gfx::Color* textColor) const
{
	fBase->DrawLabel(context, label, rect, base, flags, alignment, textColor);
}


void
MacControlLook::DrawLabel(DrawContext& context, std::string_view label,
	const gfx::Color& base, ControlStateFlags flags, const gfx::Point& where,
	const gfx::Color* textColor) const
{
	fBase->DrawLabel(context, label, base, flags, where, textColor);
}


void
MacControlLook::DrawLabel(DrawContext& context, std::string_view label,
	gfx::ImageHandle icon, gfx::Rect rect, const gfx::Color& base,
	ControlStateFlags flags, const BAlignment& alignment,
	const gfx::Color* textColor) const
{
	fBase->DrawLabel(context, label, icon, rect, base, flags, alignment, textColor);
}


Insets
MacControlLook::FrameInsets(const TextSystem& text, FrameType frameType,
	ControlStateFlags flags) const
{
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
