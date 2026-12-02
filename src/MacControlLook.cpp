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


// The progress bar (mac-reference/progress.*.2x.png): a capsule 8 pt high in
// the middle of its frame, the track with a 0.5-pt edge, the fill (the bar's
// color, the accent) a capsule over it from the left, without edge.
constexpr float kProgressHeight = 8;
constexpr float kProgressEdge = 0.5f;
constexpr Shade kProgressTrack{Hex(0xF0F0F0), Hex(0x303030)};
constexpr Shade kProgressTrackEdge{Hex(0xDFDFDF), Hex(0x383838)};

// The slider (mac-reference/slider.*.2x.png): a track 6 pt thick, rounded,
// left of the thumb in the accent (BColorWhich::ControlMark), right of it
// grey; the thumb a capsule, white in light mode with a soft shadow,
// #DDDDDD in dark mode with a dark edge below. The thumb fills the frame
// BSlider gives it (18 x 14 at the bar's thickness 6; macOS's is 20 x 16).
constexpr Shade kSliderTrack{Hex(0xE6E6E6), Hex(0x343434)};
constexpr Shade kSliderThumb{Hex(0xFFFFFF), Hex(0xDDDDDD)};
// The shadow, which macOS blurs, as rings of falling opacity around the
// thumb (light: black at 3, 2 and 1.5 %, together about 7 % at the edge and
// 1.5 % 3 pt out, as measured), and in dark mode a darker edge below
struct ShadowRing {
	float	width;
	float	opacity;
};
constexpr ShadowRing kThumbShadow[] = {{0.5f, 0.03f}, {1.5f, 0.02f}, {3, 0.015f}};
constexpr gfx::Color kDarkThumbEdge = Hex(0x1B1B1B);


// The popup button (mac-reference/popup.*.2x.png, BMenuField): a bezel like
// the push button's, the double arrow at its right, its centre 13.75 pt from
// the right edge: two chevrons 6 pt wide and 3 pt high, 3.2 pt apart,
// stroked 1.4 pt round in the control text's color.
constexpr float kPopUpArrowInset = 13.75f;
constexpr float kChevronHalfWidth = 3;
constexpr float kChevronNear = 1.6f;
constexpr float kChevronFar = 4.6f;
constexpr float kChevronWidth = 1.4f;
// Disabled (not measured): the arrow at a quarter, as disabled text
constexpr float kDisabledArrowOpacity = 0.25f;


// The group box and the content of a tab view (mac-reference/box.*.2x.png):
// a filled area without outline, its title above it (NewGUI specification
// 18.11); a circular radius of 11.5 pt comes closest to macOS's continuous
// corners. The views in it lie on the surface.
constexpr Shade kGroupSurface{Hex(0xF7F7F7), Hex(0x252525)};
constexpr float kGroupRadius = 11.5f;
// Not measured: how far the box's content lies from its edge (NSBox's
// content margins). The look takes 6 pt, more than the corners need
// (3.4 pt), so that no view reaches out of them.
constexpr float kGroupInset = 6;

// The tab bar (mac-reference/tabs.*.2x.png): the tabs as a segmented
// control, centered on the top edge of the content's surface (TabBar(),
// NewGUI specification 18.12). The track is black at 8 % (dark mode: white)
// over what lies beneath, rounded 6 pt at its ends; the selected segment is
// the accent (BColorWhich::ControlMark), rounded 6 pt, its label white.
constexpr Shade kTabTrack{Hex(0x000000, 20 / 255.0f), Hex(0xFFFFFF, 20 / 255.0f)};
constexpr float kTabRadius = 6;
constexpr gfx::Color kSelectedTabText = Hex(0xFFFFFF);

// The separator (mac-reference/separator.*.2x.png) and the borders of the
// look: a line of 1 pt in the controls' border color
// (BColorWhich::ControlBorder, #E6E6E6 / #343434).
constexpr float kLineWidth = 1;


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


// \a rect as a capsule: rounded by half its smaller side.
gfx::RRect
Capsule(const gfx::Rect& rect)
{
	const float radius = std::max(0.0f, std::min(rect.x1 - rect.x0, rect.y1 - rect.y0) / 2);
	return {rect, gfx::Radii::Uniform(radius)};
}


// A band \a thickness thick in the middle of \a rect, across \a orientation.
gfx::Rect
Band(const gfx::Rect& rect, float thickness, BOrientation orientation)
{
	if (orientation == BOrientation::Horizontal) {
		const float middle = (rect.y0 + rect.y1) / 2;
		const float half = std::min(thickness, rect.y1 - rect.y0) / 2;
		return {rect.x0, middle - half, rect.x1, middle + half};
	}
	const float middle = (rect.x0 + rect.x1) / 2;
	const float half = std::min(thickness, rect.x1 - rect.x0) / 2;
	return {middle - half, rect.y0, middle + half, rect.y1};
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


// The text color of a label: white on an enabled default button and on the
// selected tab (activated, but not a control: NewGUI specification 18.12),
// otherwise as the caller asks.
const gfx::Color*
LabelColor(ControlStateFlags flags, const gfx::Color* textColor)
{
	if (flags.Has(ControlState::Disabled))
		return textColor;
	if (flags.Has(ControlState::DefaultButton))
		return &kDefaultButtonText;
	if (flags.Has(ControlState::Activated) && !flags.Has(ControlState::IsControl))
		return &kSelectedTabText;
	return textColor;
}


// The segment of tab \a index (\a first to \a last) in \a rect, on the bar
// along \a side: without the pixel BTabView lets a tab share with the next,
// rounded at the ends of the bar.
gfx::RRect
TabSegment(gfx::Rect rect, Border side, std::int32_t index, std::int32_t first,
	std::int32_t last)
{
	const bool across = side == Border::Top || side == Border::Bottom;
	if (index != last) {
		if (across)
			rect.x1 -= 1;
		else
			rect.y1 -= 1;
	}
	gfx::Radii radii{0, 0, 0, 0};
	if (index == first) {
		radii.tl = kTabRadius;
		if (across)
			radii.bl = kTabRadius;
		else
			radii.tr = kTabRadius;
	}
	if (index == last) {
		radii.br = kTabRadius;
		if (across)
			radii.tr = kTabRadius;
		else
			radii.bl = kTabRadius;
	}
	return {rect, radii};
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
	const gfx::Color& /*base*/, const gfx::Color& /*background*/, ControlStateFlags flags,
	BorderFlags borders) const
{
	_DrawButtonFrame(context, rect, CornerRadii(kButtonRadius, kButtonRadius, kButtonRadius,
		kButtonRadius, borders), flags, borders);
}


void
MacControlLook::DrawMenuFieldFrame(DrawContext& context, gfx::Rect& rect, float radius,
	const gfx::Color& /*base*/, const gfx::Color& /*background*/, ControlStateFlags flags,
	BorderFlags borders) const
{
	_DrawButtonFrame(context, rect, CornerRadii(radius, radius, radius, radius, borders),
		flags, borders);
}


void
MacControlLook::DrawMenuFieldFrame(DrawContext& context, gfx::Rect& rect,
	float leftTopRadius, float rightTopRadius, float leftBottomRadius,
	float rightBottomRadius, const gfx::Color& /*base*/, const gfx::Color& /*background*/,
	ControlStateFlags flags, BorderFlags borders) const
{
	_DrawButtonFrame(context, rect, CornerRadii(leftTopRadius, rightTopRadius,
		leftBottomRadius, rightBottomRadius, borders), flags, borders);
}


void
MacControlLook::DrawMenuFieldBackground(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& /*base*/, bool popupIndicator, ControlStateFlags flags) const
{
	_DrawMenuFieldBackground(context, rect, gfx::Radii::Uniform(kButtonRadius),
		popupIndicator, flags);
}


void
MacControlLook::DrawMenuFieldBackground(DrawContext& context, gfx::Rect& rect,
	float radius, const gfx::Color& /*base*/, bool popupIndicator,
	ControlStateFlags flags) const
{
	_DrawMenuFieldBackground(context, rect, gfx::Radii::Uniform(radius), popupIndicator,
		flags);
}


void
MacControlLook::DrawMenuFieldBackground(DrawContext& context, gfx::Rect& rect,
	float leftTopRadius, float rightTopRadius, float leftBottomRadius,
	float rightBottomRadius, const gfx::Color& /*base*/, bool popupIndicator,
	ControlStateFlags flags) const
{
	_DrawMenuFieldBackground(context, rect, {leftTopRadius, rightTopRadius,
		rightBottomRadius, leftBottomRadius}, popupIndicator, flags);
}


void
MacControlLook::DrawMenuFieldBackground(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& /*base*/, ControlStateFlags flags, BorderFlags borders) const
{
	_DrawMenuFieldBackground(context, rect, CornerRadii(kButtonRadius, kButtonRadius,
		kButtonRadius, kButtonRadius, borders), false, flags);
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
	const gfx::Color& /*base*/, const gfx::Color& barColor, float progressPosition) const
{
	const Palette& palette = context.palette;
	gfx::Canvas& canvas = context.canvas;
	const gfx::Rect track = Band(rect, kProgressHeight, BOrientation::Horizontal);
	if (track.x0 >= track.x1 || track.y0 >= track.y1)
		return;
	const gfx::RRect outer = Capsule(track);
	const gfx::Rect inner{track.x0 + kProgressEdge, track.y0 + kProgressEdge,
		track.x1 - kProgressEdge, track.y1 - kProgressEdge};
	canvas.FillRRect(outer, {.color = kProgressTrackEdge.For(palette)});
	if (inner.x0 < inner.x1 && inner.y0 < inner.y1)
		canvas.FillRRect(Capsule(inner), {.color = kProgressTrack.For(palette)});

	// the fill: a capsule from the left to the position, at least round,
	// inside the track
	const float end = std::min(progressPosition, track.x1);
	if (end > track.x0) {
		const float height = track.y1 - track.y0;
		canvas.Save();
		canvas.ClipRect(track);
		canvas.FillRRect(Capsule({track.x0, track.y0, std::max(end, track.x0 + height),
			track.y1}), {.color = barColor});
		canvas.Restore();
	}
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
MacControlLook::SliderBarColor(const Palette& palette, const gfx::Color& /*base*/) const
{
	return kSliderTrack.For(palette);
}


void
MacControlLook::DrawSliderBar(DrawContext& context, gfx::Rect rect,
	const gfx::Color& /*base*/, gfx::Color leftFillColor, gfx::Color rightFillColor,
	float sliderScale, ControlStateFlags flags, BOrientation orientation) const
{
	// BSlider asks for a fill only with UseFillColor(); macOS always fills
	// the part before the thumb, in the accent
	if (leftFillColor == rightFillColor)
		leftFillColor = context.palette.Get(BColorWhich::ControlMark);
	if (flags.Has(ControlState::Disabled))
		leftFillColor = Disabled(leftFillColor, context.palette);
	gfx::Canvas& canvas = context.canvas;
	const gfx::RRect bar = Capsule(rect);
	if (rect.x0 >= rect.x1 || rect.y0 >= rect.y1)
		return;
	canvas.FillRRect(bar, {.color = rightFillColor});

	// before the thumb: left of it, or below it in a vertical slider
	const float scale = std::clamp(sliderScale, 0.0f, 1.0f);
	canvas.Save();
	if (orientation == BOrientation::Horizontal) {
		canvas.ClipRect({rect.x0, rect.y0, rect.x0 + (rect.x1 - rect.x0) * scale, rect.y1});
	} else {
		canvas.ClipRect({rect.x0, rect.y1 - (rect.y1 - rect.y0) * scale, rect.x1, rect.y1});
	}
	canvas.FillRRect(bar, {.color = leftFillColor});
	canvas.Restore();
}


void
MacControlLook::DrawSliderBar(DrawContext& context, gfx::Rect rect,
	const gfx::Color& /*base*/, gfx::Color fillColor, ControlStateFlags /*flags*/,
	BOrientation /*orientation*/) const
{
	if (rect.x0 < rect.x1 && rect.y0 < rect.y1)
		context.canvas.FillRRect(Capsule(rect), {.color = fillColor});
}


void
MacControlLook::DrawSliderThumb(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& /*base*/, ControlStateFlags flags, BOrientation /*orientation*/) const
{
	if (rect.x0 >= rect.x1 || rect.y0 >= rect.y1)
		return;
	const Palette& palette = context.palette;
	gfx::Canvas& canvas = context.canvas;
	const gfx::RRect thumb = Capsule(rect);
	if (palette.IsDark()) {
		canvas.FillRRect(Capsule({rect.x0, rect.y0 + 1, rect.x1, rect.y1 + 1}),
			{.color = kDarkThumbEdge});
	} else {
		for (const ShadowRing& ring : kThumbShadow) {
			const gfx::Rect grown{rect.x0 - ring.width, rect.y0 - ring.width,
				rect.x1 + ring.width, rect.y1 + ring.width};
			canvas.FillRing(Capsule(grown), thumb,
				{.color = Hex(0x000000, ring.opacity)});
		}
	}
	// disabled (not measured): half way to the window's background, opaque,
	// so that the bar does not show through
	gfx::Color color = kSliderThumb.For(palette);
	if (flags.Has(ControlState::Disabled)) {
		const gfx::Color background = palette.Get(BColorWhich::PanelBackground);
		color = {(color.r + background.r) / 2, (color.g + background.g) / 2,
			(color.b + background.b) / 2, 1};
	}
	canvas.FillRRect(thumb, {.color = color});
	if (flags.Has(ControlState::Focused) && !flags.Has(ControlState::Disabled))
		canvas.StrokeRRect(thumb, {.color = FocusRing(palette), .strokeWidth = 2});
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
	const gfx::Color& /*base*/, ControlStateFlags flags, BorderFlags /*borders*/, Border side,
	std::int32_t index, std::int32_t /*selected*/, std::int32_t first,
	std::int32_t last) const
{
	// the track goes on under the selected segment, which is rounded all
	// round
	const gfx::RRect segment = TabSegment(rect, side, index, first, last);
	if (segment.rect.x0 >= segment.rect.x1 || segment.rect.y0 >= segment.rect.y1)
		return;
	const Palette& palette = context.palette;
	context.canvas.FillRRect(segment, {.color = kTabTrack.For(palette)});
	gfx::Color accent = palette.Get(BColorWhich::ControlMark);
	if (flags.Has(ControlState::Disabled))
		accent = Disabled(accent, palette);
	context.canvas.FillRRect({segment.rect, gfx::Radii::Uniform(kTabRadius)},
		{.color = accent});
}


void
MacControlLook::DrawInactiveTab(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& /*base*/, ControlStateFlags /*flags*/, BorderFlags /*borders*/,
	Border side, std::int32_t index, std::int32_t /*selected*/, std::int32_t first,
	std::int32_t last) const
{
	const gfx::RRect segment = TabSegment(rect, side, index, first, last);
	if (segment.rect.x0 >= segment.rect.x1 || segment.rect.y0 >= segment.rect.y1)
		return;
	context.canvas.FillRRect(segment, {.color = kTabTrack.For(context.palette)});
}


void
MacControlLook::DrawSplitter(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, BOrientation orientation, ControlStateFlags flags,
	BorderFlags borders) const
{
	fBase->DrawSplitter(context, rect, base, orientation, flags, borders);
}


void
MacControlLook::DrawBorder(DrawContext& context, gfx::Rect& rect, const gfx::Color& /*base*/,
	BBorderStyle borderStyle, ControlStateFlags /*flags*/, BorderFlags borders) const
{
	// Plain and fancy alike: macOS has one kind of line (BSeparatorView,
	// the menu bar's bottom, a plain tab view)
	if (borderStyle == BBorderStyle::None)
		return;
	_DrawLines(context, rect, borders);
}


void
MacControlLook::DrawRaisedBorder(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BorderFlags borders) const
{
	fBase->DrawRaisedBorder(context, rect, base, flags, borders);
}


void
MacControlLook::DrawGroupFrame(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& /*base*/, BorderFlags borders) const
{
	// A box as a separator has one border (BBox: the top of a horizontal
	// one, the left of a vertical one): a line.
	if (borders == BorderFlags(Border::Top) || borders == BorderFlags(Border::Left)) {
		_DrawLines(context, rect, borders);
		return;
	}

	// A box, or the content of a tab view, whichever sides it has: the
	// surface, rounded at every corner. It has no frame, so the rectangle
	// stays (L6).
	if (rect.x0 >= rect.x1 || rect.y0 >= rect.y1)
		return;
	context.canvas.FillRRect({rect, gfx::Radii::Uniform(kGroupRadius)},
		{.color = kGroupSurface.For(context.palette)});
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
	// A box spaces its content by these from the surface (18.11).
	if (frameType == FrameType::Group)
		return {kGroupInset, kGroupInset, kGroupInset, kGroupInset};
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
MacControlLook::DrawTabFrame(DrawContext& /*context*/, gfx::Rect& /*rect*/,
	const gfx::Color& /*base*/, ControlStateFlags /*flags*/, BorderFlags /*borders*/,
	BBorderStyle /*borderStyle*/, Border /*side*/) const
{
	// The strip behind the tabs stays empty: the tabs are the segmented
	// control, over the content's surface (TabBar()).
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


// The popup button's surface, as the push button's (no outline, one color
// per state), with the double arrow at its right if \a popupIndicator.
void
MacControlLook::_DrawMenuFieldBackground(DrawContext& context, gfx::Rect& rect,
	const gfx::Radii& radii, bool popupIndicator, ControlStateFlags flags) const
{
	if (rect.x0 >= rect.x1 || rect.y0 >= rect.y1)
		return;
	const Palette& palette = context.palette;
	gfx::Canvas& canvas = context.canvas;
	const bool disabled = flags.Has(ControlState::Disabled);
	canvas.FillRRect({rect, radii},
		{.color = disabled ? kButtonDisabled.For(palette) : kButton.For(palette)});
	if (!popupIndicator)
		return;

	const float x = rect.x1 - kPopUpArrowInset;
	const float y = (rect.y0 + rect.y1) / 2;
	gfx::Color color = palette.Get(BColorWhich::ControlText);
	if (disabled)
		color = color.WithAlpha(kDisabledArrowOpacity);
	const gfx::Paint stroke{.color = color, .strokeWidth = kChevronWidth,
		.cap = gfx::Paint::Cap::Round, .join = gfx::Paint::Join::Round};
	const gfx::Point up[] = {{x - kChevronHalfWidth, y - kChevronNear}, {x, y - kChevronFar},
		{x + kChevronHalfWidth, y - kChevronNear}};
	const gfx::Point down[] = {{x - kChevronHalfWidth, y + kChevronNear},
		{x, y + kChevronFar}, {x + kChevronHalfWidth, y + kChevronNear}};
	canvas.StrokePolyline(up, false, stroke);
	canvas.StrokePolyline(down, false, stroke);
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


std::optional<gfx::Color>
MacControlLook::GroupBackground(const Palette& palette) const
{
	return kGroupSurface.For(palette);
}


TabBarLayout
MacControlLook::TabBar() const
{
	return {.centered = true, .overContent = true};
}


std::unique_ptr<WindowDecorator>
MacControlLook::CreateWindowDecorator(const TextSystem& text) const
{
	return std::make_unique<MacWindowDecorator>(text);
}


// A line of kLineWidth on each side of \a rect in \a borders, in the
// controls' border color; \a rect shrinks by them (L6).
void
MacControlLook::_DrawLines(DrawContext& context, gfx::Rect& rect, BorderFlags borders) const
{
	gfx::Canvas& canvas = context.canvas;
	const gfx::Paint paint{.color = context.palette.Get(BColorWhich::ControlBorder)};
	if (borders.Has(Border::Left)) {
		canvas.FillRect({rect.x0, rect.y0, rect.x0 + kLineWidth, rect.y1}, paint);
		rect.x0 += kLineWidth;
	}
	if (borders.Has(Border::Top)) {
		canvas.FillRect({rect.x0, rect.y0, rect.x1, rect.y0 + kLineWidth}, paint);
		rect.y0 += kLineWidth;
	}
	if (borders.Has(Border::Right)) {
		canvas.FillRect({rect.x1 - kLineWidth, rect.y0, rect.x1, rect.y1}, paint);
		rect.x1 -= kLineWidth;
	}
	if (borders.Has(Border::Bottom)) {
		canvas.FillRect({rect.x0, rect.y1 - kLineWidth, rect.x1, rect.y1}, paint);
		rect.y1 -= kLineWidth;
	}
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
