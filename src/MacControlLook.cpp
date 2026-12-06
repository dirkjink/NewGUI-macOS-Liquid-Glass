/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


#include "MacControlLook.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numbers>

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
// A toolbar's buttons (ControlState::Flat; mac-reference/screenshots/
// desktop-toolbar.*.png and desktop-toolbar-gedrueckt.*.png, 2x): nothing
// without the mouse; under it a circle of 27 pt around the icon, black at
// 5 % (#F2F2F2 on white) or white at 9 % (#3A403F on #262C2B), pressed black
// at 10 % (#E6E6E6) or white at 15 % (#494F4E).
constexpr Shade kFlatButtonHover{Hex(0x000000, 0.05f), Hex(0xFFFFFF, 0.09f)};
constexpr Shade kFlatButtonPressed{Hex(0x000000, 0.1f), Hex(0xFFFFFF, 0.15f)};
constexpr gfx::Color kDefaultButtonText = Hex(0xFFFFFF);

// The accent colors come from the palette (MacPalette(), with the system's
// accent color): the default button BColorWhich::ControlHighlight (#007AFF),
// check box and radio button on BColorWhich::ControlMark (#0077F9 /
// #067DFF), the keyboard focus BColorWhich::KeyboardNavigation (#0067F4 /
// #1AA9FF) at half opacity. The ring (desktop-fokus-*.png, 2x, docs/mac-look-
// masse.md) is 3.5 pt wide: around a button 3 pt outside its bezel and 0.5 pt
// over it, around a text field 2 pt outside and 1.5 pt over its edge.
constexpr float kFocusRingOpacity = 0.5f;
constexpr float kButtonFocusInside = 0.5f;
constexpr float kSliderFocusOutside = 3.5f;
constexpr float kMarkFocusOutside = 3;
constexpr float kTextFieldFocusOutside = 2;
constexpr float kTextFieldFocusInside = 1.5f;
// An accent pressed: light 10 % darker, dark 10 % of the way towards white,
// as the push button gets darker or lighter (#EBEBEB to #D4D4D4, #303030 to
// #444444). Measured on the default button (button-default-pressed.*.2x.png):
// #007AFF gives #006EE6 light and #1987FF dark.
constexpr float kPressedAccent = 0.9f;
constexpr float kDarkPressedAccentLighten = 0.1f;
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
// Not measured: off and disabled (the off color at half opacity). Off and
// pressed (checkbox-off-pressed.*.2x.png): the grey 10 % darker, dark 10 %
// towards white. On, the accent, pressed as any accent (above; measured on
// checkbox-on-pressed.*.2x.png and radio-on-pressed.*.2x.png: #006BE1 /
// #1E8AFF).
constexpr Shade kMarkBoxOffDisabled{Hex(0xE6E6E6, 0.5f), Hex(0x343434, 0.5f)};
constexpr Shade kMarkBoxOffPressed{Hex(0xCFCFCF), Hex(0x484848)};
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
// Disabled (popup-disabled.*.2x.png): the surface the disabled button's, the
// arrow the control text at 30 % (#B6B6B6 on #F5F5F5, #5C5C5C on #262626)
constexpr float kDisabledArrowOpacity = 0.3f;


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


// The content of a tab view (mac-reference/tabs.*.2x.png): the group's
// surface, rounded 5 pt, with a soft edge of 1 pt (its outer half #ECECEC /
// #404040, its inner #F4F4F4 / #313131).
constexpr float kTabContentRadius = 5;
constexpr Shade kTabContentEdge{Hex(0xECECEC), Hex(0x404040)};
constexpr Shade kTabContentInnerEdge{Hex(0xF4F4F4), Hex(0x313131)};

// The scroll bar in the legacy style (mac-reference/scroller-*-legacy.*.1x.png;
// the 2x images hold the same drawing at 1x): 17 pt across, without arrows;
// the slot a band 11 pt thick, 3 pt in from the bar's sides and ends, with a
// 1-pt edge on either side, the darker one below a horizontal bar and left of
// a vertical one; the thumb a capsule 8 pt thick, 1 pt from the lighter edge
// (4 pt from the top of a horizontal bar, 5 from the left of a vertical
// one).
constexpr float kScrollBarWidth = 17;
constexpr Shade kScrollSlot{Hex(0xFAFAFA), Hex(0x2B2B2B)};
constexpr Shade kScrollSlotEdge{Hex(0xEFEFEF), Hex(0x2C2C2C)};
constexpr Shade kScrollSlotDarkEdge{Hex(0xEAEAEA), Hex(0x3B3B3B)};
constexpr Shade kScrollThumb{Hex(0x7D7D7D), Hex(0x959595)};
constexpr float kScrollSlotThickness = 11;
constexpr float kScrollThumbThickness = 8;
// dark mode: a darker rim of 1 pt around the thumb
constexpr gfx::Color kDarkScrollThumbRim = Hex(0x242424);

// The scroll bar over the content (NewGUI specification 18.15), measured in
// real windows (mac-reference/screenshots/overlay-scroller-idle.*.png
// without the mouse, menu.light.png and menu-dark.png under it, 2x): only
// the thumb, a capsule 6 pt thick, 2.5 pt from the bar's far side; under the
// mouse thumb and track widen to 11 pt, the track a capsule behind the
// thumb. Along the bar the track ends 3 pt from its ends, the thumb 3 pt in
// from the ends NewGUI gives. The look applies the opacity NewGUI gives
// while it fades.
constexpr float kOverlayThickness = 6;
constexpr float kOverlayHoverThickness = 11;
constexpr float kOverlayInset = 2.5f;
constexpr float kOverlayEndInset = 3;
constexpr Shade kOverlayThumb{Hex(0x808080), Hex(0x9D9E9E)};
constexpr Shade kOverlayHoverThumb{Hex(0x7A7A7A), Hex(0xA2A4A3)};
constexpr Shade kOverlayTrack{Hex(0xF3F3F3), Hex(0x313533)};

// The switch (mac-reference/switch-on.*.2x.png, NSSwitch): a capsule of
// 54 x 24 at 13 pt, on in the accent (ControlMark), off in the check box's
// grey; the knob a capsule 2 pt in from the track, a little more than half
// as wide, white (dark mode: white at 85 %, the accent shows through).
constexpr gfx::Size kSwitchSize{54, 24};
constexpr float kSwitchKnobInset = 2;
constexpr float kSwitchKnobWidth = 0.6f;
constexpr Shade kSwitchKnob{Hex(0xFFFFFF), Hex(0xFFFFFF, 0.85f)};
// the knob's soft shadow on the track, which macOS blurs: mostly below it,
// black at 3 % up to 2 pt down and wider, then 3 % up to 1 pt
constexpr ShadowRing kSwitchKnobShadow[] = {{2, 0.03f}, {1, 0.03f}};
// pressed (mac-reference/switch-pressed.*.2x.png, switch-off-pressed.*): on,
// the accent darker by kPressedAccent (light) or 9 % towards white (dark);
// off, the grey 8 % darker (light) or 10 % lighter (dark)
constexpr float kDarkPressedSwitchLighten = 0.09f;
constexpr Shade kSwitchOffPressed{Hex(0xD2D2D2), Hex(0x494949)};

// The stepper (mac-reference/stepper.*.2x.png, NSStepper): two halves of the
// push button's color, rounded 6 at the outer corners, a line of the pressed
// button's color between them, a chevron in the control text's color in
// each.
constexpr float kStepperRadius = 6;
// fitted to the reference: the line between the halves 0.5 pt, the chevrons
// 10 pt wide and 4 pt high in the middles of the halves, stroked as the
// popup button's
constexpr float kStepperLine = 0.5f;
constexpr float kStepperChevronHalfWidth = 5;
constexpr float kStepperChevronHalfHeight = 2;
// disabled (mac-reference/stepper-disabled.*.2x.png): the halves the disabled
// button's, the line lighter, the chevrons at 30 %
constexpr Shade kStepperLineDisabled{Hex(0xE3E3E3), Hex(0x363636)};
constexpr float kStepperDisabledChevronOpacity = 0.3f;

// The menu (measured by hand, docs/mac-look-masse.md section 4): its corners
// rounded 13, its material where the platform has materials (NewGUI
// specification 18.20: macOS's own, blurring what is behind) with a tint
// over it, else opaque in the measured color; an edge; the selected row
// rounded 7, 5 pt in from the sides. The edge (mac-reference/screenshots/
// menu.light.png, menu-dark.png, desktop-glas2-nativ.*.png, 2x): a line of
// 0.5 pt, light black at 20 %, dark #060706, and inside it a highlight, light
// 0.5 pt white, dark 1 pt white at 28 % (#5D615F and #666C6A over #242726);
// what lies inside starts 1 pt in. The tint (desktop-glas2-nativ.*.png over
// NewGUI's window, against desktop-glas2-glass.*.png, macOS's glass without
// it): light black at 3 % (#FAFAFA becomes #F2F2F2; macOS's menu #F0F6FA to
// #F3F9FD over white), dark white at 4 % (#1D1D1D becomes #262626; macOS's
// #222629 to #262A2D over #1E1E1E).
constexpr float kMenuRadius = 13;
constexpr Shade kMenuEdge{Hex(0x000000, 0.2f), Hex(0x060706)};
constexpr float kMenuEdgeLine = 0.5f;
constexpr Shade kMenuHighlight{Hex(0xFFFFFF), Hex(0xFFFFFF, 0.28f)};
constexpr float kMenuHighlightWidth = 0.5f;
constexpr float kDarkMenuHighlightWidth = 1;
constexpr Shade kMenuMaterialTint{Hex(0x000000, 0.03f), Hex(0xFFFFFF, 0.04f)};
// The menu's shadow (mac-reference/screenshots/menu.light.png, menu-dark.png,
// 2x, measured on the window below it): black, at the menu's edge 9 % above,
// 13.5 % beside and 18 % below it (dark 10, 15 and 23 %), fading out over
// about 15 to 20 pt, light faster than linearly. Drawn as rings around the
// menu 3 pt smaller and 3 pt lower, 20 pt wide: they reach 14 pt above, 17
// beside and 20 below, their opacity falling with the square of the
// distance from 17 % (light: at the menu's edge 8, 12 and 17 %) or linearly
// from 21 % (dark: 15, 18 and 21 %); fitted to the screenshots.
constexpr float kMenuShadowShrink = 3;
constexpr float kMenuShadowDrop = 3;
constexpr float kMenuShadowReach = 20;
constexpr float kMenuShadowOpacity = 0.17f;
constexpr float kDarkMenuShadowOpacity = 0.21f;
// light, the opacity falls with the square of the distance, dark linearly
constexpr float kMenuShadowFalloff = 2;
constexpr float kDarkMenuShadowFalloff = 1;
constexpr int kMenuShadowRings = 16;
constexpr float kMenuSelectionInset = 5;
constexpr float kMenuSelectionRadius = 7;
// The menu's items (mac-reference/screenshots/menu.light.png, 2x, from the
// menu's outer edge): rows of 24 pt, the label 25.5 pt in; the check mark a
// stroke of 1.9 pt with round ends from (12, +1.2) through (14.65, +4.3) to
// (19.4, -2.7), y from the row's middle, in the label's color (fitted to the
// screenshot: 80 % of the pixels where either has ink agree).
constexpr float kMenuRowHeight = 24;
constexpr float kMenuLabelInset = 25.5f;
constexpr gfx::Point kMenuMarkStart{12.0f, 1.2f};
constexpr gfx::Point kMenuMarkValley{14.65f, 4.3f};
constexpr gfx::Point kMenuMarkEnd{19.4f, -2.7f};
constexpr float kMenuMarkStroke = 1.9f;

// The rows of lists (docs/mac-look-masse.md section 6; colors from
// mac-reference/table-inset*.2x.png, sRGB, the shapes from
// screenshots/listen-fokus-*.png): the selected row with the focus in the
// palette's selection color (#0064E1 / #0059D1), without it grey; in a list
// (a macOS table) 10 pt in from the sides and rounded 8.5, in an outline
// list and a list with columns across the whole row, square. Its text is
// white only with the focus.
constexpr Shade kUnfocusedSelection{Hex(0xDCDCDC), Hex(0x464646)};
constexpr float kListSelectionInset = 10;
constexpr float kListSelectionRadius = 8.5f;
// Two selected rows one below the other (table-inset-multi.*.2x.png): each
// rounded on its own, the last point of the upper one white at 10 % over its
// color (#1A74E4 on #0064E1, #1A6AD6 on #0059D1)
constexpr gfx::Color kJoinedRowsLine = Hex(0xFFFFFF, 0.1f);

// The rows are at least 24 pt high, in every kind of list; in a list (a
// macOS table) the text begins 19 pt from the left, 9 pt inside the
// selection (mac-reference/table-inset.*.2x.png).
constexpr float kListRowHeight = 24;
constexpr float kListTextInset = kListSelectionInset + 9;

// The titles of a column list (mac-reference/table-columns.*.2x.png, sRGB):
// a bar 28 pt high, the line below included, on the list's background
// (HeaderBackground, the panel's: #FFFFFF / #1E1E1E); after a title a line
// of 1 x 16 pt, 6 pt below the top, #E5E5E5 / #424242; below all a line of
// 1 pt, #E5E5E5 / #383838. The column sorted by first has a chevron of
// 7 x 4.5 pt, 7 pt left of the line after its title and 0.75 pt below the
// middle of the bar, pointing up when ascending, #7F7F7F / #9E9E9E, and its
// title is bold (macOS: semibold). A pressed title is darker (lighter in
// dark mode) by 6 % (not measured).
constexpr float kColumnTitleHeight = 28;
constexpr float kColumnSeparatorHeight = 16;
constexpr float kColumnSeparatorTop = 6;
constexpr Shade kColumnSeparator{Hex(0xE5E5E5), Hex(0x424242)};
constexpr Shade kColumnTitleLine{Hex(0xE5E5E5), Hex(0x383838)};
constexpr float kSortIndicatorWidth = 7;
constexpr float kSortIndicatorHeight = 4.5f;
constexpr float kSortIndicatorGap = 7;
constexpr float kSortIndicatorDrop = 0.75f;
constexpr float kSortIndicatorStroke = 1;
constexpr Shade kSortIndicator{Hex(0x7F7F7F), Hex(0x9E9E9E)};
constexpr float kPressedTitleShade = 0.06f;

// The latch of an outline list (mac-reference/outline-inset.*.2x.png): a
// chevron, its arms 3.5 pt from the tip to each side and 3.5 pt deep,
// stroked 1.5 pt with round ends, pointing right when collapsed and down
// when expanded, #7F7F7F / #9A9A9A.
constexpr float kDisclosureHalfSpan = 3.5f;
constexpr float kDisclosureDepth = 3.5f;
constexpr float kDisclosureStroke = 1.5f;
constexpr Shade kDisclosure{Hex(0x7F7F7F), Hex(0x9A9A9A)};

// The rows of an outline list (screenshots/listen-fokus-*.png, 2x, from the
// list's left edge): the chevron's middle 18 pt in when open, 19 when
// closed, 1.5 and 0.75 pt below the row's middle; the look puts both at
// 18.5 and 1 pt and lets a click take 14 pt square around it. The text of
// the top level begins its ink at 28 pt, each level 13 pt further, in a
// source list 12 pt (the docs once had 11: a misreading); SF's capitals
// begin about 1 pt right of the text's origin, so the item begins at 27.
constexpr float kOutlineLatchX = 18.5f;
constexpr float kOutlineLatchDrop = 1;
constexpr float kOutlineLatchSize = 14;
constexpr float kOutlineItemLeft = 27;
constexpr float kOutlineLevelIndent = 13;
constexpr float kSidebarLevelIndent = 12;

// The color well (docs/mac-look-masse.md section 6, colorwell-*.*.2x.png,
// sRGB): Default and Minimal 48 x 24, a capsule; Default with a ring of
// 3 pt, #E6E6E6 / #343434 (the screenshots' #3E403E is tinted), the color
// inside it a capsule of 42 x 18; Minimal only the color. Expanded 72 x 24:
// the color 47 wide, rounded 5, 1 pt of air, a button of 24 x 24, rounded 5,
// in the button's color, with a color wheel of 16 pt in its middle (the
// hue clockwise from red at the right, white in the middle). The color has
// an edge 1 pt wide 10 % darker. Measured (colorwell-*-{disabled,active}):
// disabled, everything at half opacity; open (Activated, the picker) the
// ring in the check box's accent (BColorWhich::ControlMark, #0077F9 /
// #067DFF), the expanded style's button #DFDFDF / #3A3A3A, the minimal style
// unchanged. Not measured (pressed holds the mouse, cacheDisplay draws no
// focus ring): pressed the ring and the button take the pressed button's
// color, focused an edge of 2 pt in the focus ring's color (not measured);
// the default style focused its ring in the accent, as when open
// (desktop-fokus3-farbfeld.*.png).
constexpr gfx::Size kColorWellSize{48, 24};
constexpr gfx::Size kExpandedColorWellSize{72, 24};
constexpr float kColorWellRingWidth = 3;
constexpr Shade kColorWellRing{Hex(0xE6E6E6), Hex(0x343434)};
constexpr float kExpandedGap = 1;
constexpr float kExpandedRadius = 5;
constexpr float kColorWheelDiameter = 16;
constexpr float kColorEdge = 1;
constexpr float kColorEdgeDarken = 0.1f;
constexpr float kColorWellFocusEdge = 2;
constexpr float kColorWellDisabledOpacity = 0.5f;
constexpr Shade kColorWellButtonOpen{Hex(0xDFDFDF), Hex(0x3A3A3A)};

// A list marked as a sidebar as macOS's source list (docs/mac-look-masse.md
// section 6): its whole area #E4E4E4 / #3A3A3A (outline-sourcelist.*.2x.png,
// sRGB; the screenshots show #E4E5E4 / #494B4A, tinted as their window's
// background); the selected row inset and rounded as in a table, with the
// focus #006FFB / #00A2FF (screenshots/listen-fokus-sourcelist.*.png,
// converted from Display P3: #006DF2 / #259FFF), with another system accent
// that one; without the focus #DADADA / #464646 (the screenshots'
// #DADBDA / #545655 on their tinted background, the same step from the
// list's background) with the text in the accent (#3478F6 in P3, #007AFF);
// the latches darker than an outline view's, #656565 / #C6C6C6.
constexpr Shade kSidebarBackground{Hex(0xE4E4E4), Hex(0x3A3A3A)};
constexpr Shade kSidebarSelection{Hex(0x006FFB), Hex(0x00A2FF)};
constexpr Shade kSidebarUnfocusedSelection{Hex(0xDADADA), Hex(0x464646)};
constexpr Shade kSidebarDisclosure{Hex(0x656565), Hex(0xC6C6C6)};
// macOS's blue accent (MacPalette()'s ControlHighlight); another one the
// system's
constexpr gfx::Color kBlueAccent = Hex(0x007AFF);

// The check box and radio button are 16 pt and the slider's thumb 20 x 16
// (upright 16 x 20) at macOS's font of 13 pt.
constexpr float kMarkBoxSide = 16;
constexpr gfx::Size kSliderThumbSize{20, 16};

// The text field (mac-reference/textfield.*.2x.png): rounded 6 pt, a ring
// of 1 pt (#E8E8E8 / #272727) around the document's color; the text lies
// 4 pt in from the sides and 3 pt from top and bottom (fitted to where macOS
// starts the selection), less where the font's line needs the room: the
// text view lies in the middle, at least the ring away from the edge.
constexpr float kTextFieldRadius = 6;
constexpr Shade kTextFieldRing{Hex(0xE8E8E8), Hex(0x272727)};
// Selected text in a field with the focus (docs/mac-look-masse.md section
// 1, textfield.*.2x.png): light blue, dark a muted blue; the text keeps its
// color
constexpr Shade kTextSelection{Hex(0xB3D7FF), Hex(0x3F638B)};
constexpr float kTextFieldSideInset = 4;
constexpr float kTextFieldInset = 3;
// What BTextView keeps above and below its line inside its rectangle
constexpr float kTextViewInset = 1;

// The slider's tick marks (mac-reference/slider-ticks.*.2x.png): squares
// 2 pt across, barely rounded (#BDBDBD inside, a lighter rim; the look takes
// the mean, #C1C1C1 / #525252), 4 pt beside the bar, where Haiku puts its
// lines.
constexpr float kTickSize = 2;
constexpr float kTickRadius = 0.5f;
constexpr float kTickDistance = 4;
constexpr Shade kTick{Hex(0xC1C1C1), Hex(0x525252)};

// The heights of macOS's controls at its system font of 13 pt (metrics.txt):
// the bezels of the push button and the popup button and the tab bar 24, the
// text field 22 inside a ring of 1 pt. The look scales them with the plain
// font; buttons and popup buttons add the frame for the focus ring.
constexpr float kMacFontSize = 13;
constexpr float kBezelHeight = 24;
constexpr float kTextFieldHeight = 24;
constexpr float kTabBarHeight = 24;


// The frame around a button, for the part of the focus ring outside its
// bezel, at macOS's font of 13 pt (scaled with the plain font)
constexpr float kButtonFrameInset = 3;


// Whether \a kind is a list marked as a sidebar.
bool
IsSidebar(ListKind kind)
{
	return kind == ListKind::SidebarList || kind == ListKind::SidebarOutline;
}


// The chevron of an outline list in the middle of \a rect, pointing down when
// \a expanded, else right, in \a color.
void
DrawChevron(DrawContext& context, gfx::Rect rect, bool expanded, const gfx::Color& color)
{
	if (!rect.IsFinite() || rect.x0 >= rect.x1 || rect.y0 >= rect.y1)
		return;
	const float x = (rect.x0 + rect.x1) / 2;
	const float y = (rect.y0 + rect.y1) / 2;
	const float span = kDisclosureHalfSpan;
	const float depth = kDisclosureDepth / 2;
	const std::array<gfx::Point, 3> chevron = expanded
		? std::array<gfx::Point, 3>{{{x - span, y - depth}, {x, y + depth}, {x + span, y - depth}}}
		: std::array<gfx::Point, 3>{{{x - depth, y - span}, {x + depth, y}, {x - depth, y + span}}};
	context.canvas.StrokePolyline(chevron, false, {.color = color,
		.strokeWidth = kDisclosureStroke, .cap = gfx::Paint::Cap::Round,
		.join = gfx::Paint::Join::Round});
}


// The color of \a hue (degrees) at full saturation and value.
gfx::Color
Hue(float hue)
{
	const float h = std::fmod(std::fmod(hue, 360.0f) + 360.0f, 360.0f) / 60.0f;
	const float x = 1 - std::fabs(std::fmod(h, 2.0f) - 1);
	switch (static_cast<int>(h)) {
		case 0: return {1, x, 0, 1};
		case 1: return {x, 1, 0, 1};
		case 2: return {0, 1, x, 1};
		case 3: return {0, x, 1, 1};
		case 4: return {x, 0, 1, 1};
		default: return {1, 0, x, 1};
	}
}


// The hue macOS's color wheel shows at \a angle (degrees clockwise from the
// right; colorwell-expanded.light.2x.png, every 45 degrees, linear between):
// not spread evenly, yellow and green take less of the circle, blue more.
float
WheelHue(float angle)
{
	constexpr std::array<float, 9> kHues{9, 42, 66, 93, 168, 213, 288, 324, 369};
	const float a = std::fmod(std::fmod(angle, 360.0f) + 360.0f, 360.0f) / 45.0f;
	const auto index = std::min(static_cast<std::size_t>(a), std::size_t{7});
	const float t = a - static_cast<float>(index);
	return kHues[index] + (kHues[index + 1] - kHues[index]) * t;
}


// macOS's color wheel in \a circle: the hue clockwise from red at the
// right (WheelHue()), in 72 wedges, white towards the middle (concentric
// disks of white whose layers make the white fall off linearly to the
// edge). With \a fade, the hues are covered by it before the white (a
// disabled wheel: macOS fades its colors, not its white middle).
void
DrawColorWheel(DrawContext& context, const gfx::Rect& circle,
	const std::optional<gfx::Color>& fade = std::nullopt)
{
	constexpr int kWedges = 72;
	constexpr int kRings = 16;
	const float cx = (circle.x0 + circle.x1) / 2;
	const float cy = (circle.y0 + circle.y1) / 2;
	const float radius = (circle.x1 - circle.x0) / 2;
	context.canvas.Save();
	context.canvas.ClipRRect({circle, gfx::Radii::Uniform(radius)});
	for (int wedge = 0; wedge < kWedges; wedge++) {
		// a little wider than its share, so that no seam shows
		const float from = (static_cast<float>(wedge) - 0.6f) * 360.0f / kWedges;
		const float to = (static_cast<float>(wedge) + 0.6f) * 360.0f / kWedges;
		const auto at = [&](float degrees) {
			const float radians = degrees * std::numbers::pi_v<float> / 180.0f;
			// y grows downwards: clockwise on the screen
			return gfx::Point{cx + 1.5f * radius * std::cos(radians),
				cy + 1.5f * radius * std::sin(radians)};
		};
		const std::array<gfx::Point, 3> points{{{cx, cy}, at(from), at(to)}};
		context.canvas.FillConvexPolygon(points,
			{.color = Hue(WheelHue(static_cast<float>(wedge) * 360.0f / kWedges))});
	}
	if (fade.has_value())
		context.canvas.FillEllipse(circle, {.color = *fade});
	// band j (from the outside) is white by (j - 0.5) / kRings towards the
	// middle: each disk adds what the band inside it lacks
	float white = 0;
	for (int ring = kRings; ring >= 1; ring--) {
		const float wanted = 1 - (static_cast<float>(ring) - 0.5f) / kRings;
		const float alpha = white >= 1 ? 0 : 1 - (1 - wanted) / (1 - white);
		white = wanted;
		const float r = radius * static_cast<float>(ring) / kRings;
		context.canvas.FillEllipse({cx - r, cy - r, cx + r, cy + r},
			{.color = {1, 1, 1, alpha}});
	}
	context.canvas.Restore();
}


// An accent color pressed: light darker by kPressedAccent, dark
// kDarkPressedAccentLighten of the way towards white.
gfx::Color
Pressed(const gfx::Color& accent, const Palette& palette)
{
	if (palette.IsDark()) {
		const auto towards = [](float color) {
			return color + (1 - color) * kDarkPressedAccentLighten;
		};
		return {towards(accent.r), towards(accent.g), towards(accent.b), accent.a};
	}
	return {accent.r * kPressedAccent, accent.g * kPressedAccent, accent.b * kPressedAccent,
		accent.a};
}


// An accent color pressed in dark mode: kDarkPressedSwitchLighten of the way
// towards white.
gfx::Color
Lightened(const gfx::Color& accent)
{
	const auto towards = [](float color) {
		return color + (1 - color) * kDarkPressedSwitchLighten;
	};
	return {towards(accent.r), towards(accent.g), towards(accent.b), accent.a};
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


// The height the text view of a text field needs: BTextView's line
// (ceil(ascent + descent + 1), with the leading) in the plain font and its
// room above and below it.
float
TextViewHeight(const TextSystem& text)
{
	const FontHeight height = text.Height(FontRole::Plain);
	return std::ceil(height.ascent + height.descent + height.leading + 1)
		+ 2 * kTextViewInset;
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
	const gfx::Color& /*base*/, ControlStateFlags /*flags*/, BorderFlags /*borders*/) const
{
	// the material, rounded, inside its edge; its corners are the popup's
	// (MenuCornerRadius()), what lies inside starts 1 pt in
	if (rect.x0 >= rect.x1 || rect.y0 >= rect.y1)
		return;
	const Palette& palette = context.palette;
	const gfx::RRect outer{rect, gfx::Radii::Uniform(kMenuRadius)};
	const gfx::Rect inside{rect.x0 + kLineWidth, rect.y0 + kLineWidth, rect.x1 - kLineWidth,
		rect.y1 - kLineWidth};
	const auto ring = [&rect](float in) {
		return gfx::RRect{{rect.x0 + in, rect.y0 + in, rect.x1 - in, rect.y1 - in},
			gfx::Radii::Uniform(kMenuRadius - in)};
	};
	const gfx::RRect middle = ring(kMenuEdgeLine);
	const float highlight = kMenuEdgeLine
		+ (palette.IsDark() ? kDarkMenuHighlightWidth : kMenuHighlightWidth);
	const gfx::RRect edge = ring(highlight);
	// over a material (18.20) only its tint; a menu too small for its edge
	// without it
	const bool edged = edge.rect.x0 < edge.rect.x1 && edge.rect.y0 < edge.rect.y1;
	const gfx::Color fill = context.materials ? kMenuMaterialTint.For(palette)
		: palette.Get(BColorWhich::MenuBackground);
	if (fill.a > 0)
		context.canvas.FillRRect(edged ? middle : outer, {.color = fill});
	// inside the line, which lies over what is behind the menu, as macOS's
	// (over the window below: #B2B2B2 over #DDDDDD); the highlight inside it
	if (edged) {
		context.canvas.FillRing(outer, middle, {.color = kMenuEdge.For(palette)});
		context.canvas.FillRing(middle, edge, {.color = kMenuHighlight.For(palette)});
	}
	rect = inside;
}


Insets
MacControlLook::MarkFocusInsets(const TextSystem& text) const
{
	// the focus ring's 3 pt outside the box at macOS's 13 pt, rounded up
	const float room = std::ceil(kMarkFocusOutside * text.FontSize(FontRole::Plain) / kMacFontSize);
	return {room, room, room, room};
}


std::optional<gfx::Color>
MacControlLook::MaterialTint(Material material, const Palette& palette) const
{
	// macOS's menus are its material (NewGUI specification 18.20)
	if (material == Material::Menu)
		return kMenuMaterialTint.For(palette);
	return std::nullopt;
}


void
MacControlLook::DrawMenuItemBackground(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& /*base*/, ControlStateFlags flags, BorderFlags /*borders*/) const
{
	// the selected row: rounded, 5 pt in from the menu's sides
	if (!flags.Has(ControlState::Activated))
		return;
	const gfx::Rect row{rect.x0 + kMenuSelectionInset, rect.y0, rect.x1 - kMenuSelectionInset,
		rect.y1};
	if (row.x0 >= row.x1 || row.y0 >= row.y1)
		return;
	context.canvas.FillRRect({row, gfx::Radii::Uniform(kMenuSelectionRadius)},
		{.color = context.palette.Get(BColorWhich::MenuSelectedBackground)});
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
	// the slot runs under the thumb, from the first part to the second
	gfx::Rect slot{std::min(rect1.x0, rect2.x0), std::min(rect1.y0, rect2.y0),
		std::max(rect1.x1, rect2.x1), std::max(rect1.y1, rect2.y1)};
	DrawScrollBarBackground(context, slot, base, flags, orientation);
}


void
MacControlLook::DrawScrollBarBackground(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& /*base*/, ControlStateFlags /*flags*/, BOrientation orientation) const
{
	// \a rect is the bar inside BScrollBar's border of 1: the slot is 2 in
	// from its sides and ends
	const bool horizontal = orientation == BOrientation::Horizontal;
	const float across0 = (horizontal ? rect.y0 : rect.x0) + 2;
	const float across1 = across0 + kScrollSlotThickness;
	const float along0 = (horizontal ? rect.x0 : rect.y0) + 2;
	const float along1 = (horizontal ? rect.x1 : rect.y1) - 2;
	if (along0 >= along1)
		return;
	const auto band = [horizontal, along0, along1](float from, float to) {
		return horizontal ? gfx::Rect{along0, from, along1, to}
			: gfx::Rect{from, along0, to, along1};
	};
	const Palette& palette = context.palette;
	gfx::Canvas& canvas = context.canvas;
	const Shade& first = horizontal ? kScrollSlotEdge : kScrollSlotDarkEdge;
	const Shade& second = horizontal ? kScrollSlotDarkEdge : kScrollSlotEdge;
	canvas.FillRect(band(across0, across0 + kLineWidth), {.color = first.For(palette)});
	canvas.FillRect(band(across0 + kLineWidth, across1 - kLineWidth),
		{.color = kScrollSlot.For(palette)});
	canvas.FillRect(band(across1 - kLineWidth, across1), {.color = second.For(palette)});
}


void
MacControlLook::DrawScrollViewFrame(DrawContext& context, gfx::Rect& rect,
	gfx::Rect /*verticalScrollBarFrame*/, gfx::Rect /*horizontalScrollBarFrame*/,
	const gfx::Color& /*base*/, BBorderStyle borderStyle, ControlStateFlags /*flags*/,
	BorderFlags borders) const
{
	// A line of 1 pt around the scroll view (#E5E5E5 / #353535 measured, the
	// controls' border color within 1), plain or fancy alike
	if (borderStyle == BBorderStyle::None)
		return;
	_DrawLines(context, rect, borders);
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
	// focused, the focus ring around it, 3.5 pt outside it
	// (desktop-fokus3-slider.*.png)
	if (flags.Has(ControlState::Focused) && !flags.Has(ControlState::Disabled)) {
		const gfx::Rect r = thumb.rect;
		const float out = kSliderFocusOutside;
		canvas.FillRing({{r.x0 - out, r.y0 - out, r.x1 + out, r.y1 + out}, Grown(thumb.radii, out)},
			thumb, {.color = FocusRing(palette)});
	}
}


void
MacControlLook::DrawSliderTriangle(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, ControlStateFlags flags, BOrientation orientation) const
{
	// macOS has one thumb; Haiku's triangle is drawn as it, in the frame the
	// slider gives
	DrawSliderThumb(context, rect, base, flags, orientation);
}


void
MacControlLook::DrawSliderTriangle(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& base, const gfx::Color& /*fill*/, ControlStateFlags flags,
	BOrientation orientation) const
{
	DrawSliderThumb(context, rect, base, flags, orientation);
}


void
MacControlLook::DrawSliderHashMarks(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& /*base*/, std::int32_t count, BHashMarkLocation location,
	ControlStateFlags flags, BOrientation orientation) const
{
	// Dots where Haiku draws its lines: \a rect is the bar with 6 on either
	// side; spaced as Haiku spaces them, at least the two ends, at most as
	// many as fit side by side (a dot's width apart): more could not be told
	// apart, and a count from the application (BSlider::SetHashMarkCount())
	// is unbounded
	const bool horizontal = orientation == BOrientation::Horizontal;
	const float start = (horizontal ? rect.x0 : rect.y0) + 2;
	const float length = (horizontal ? rect.x1 - rect.x0 : rect.y1 - rect.y0) - 3;
	if (!(length > 0) || !std::isfinite(length))
		return;
	const float fit = std::floor(length / kTickSize) + 1;
	const std::int32_t most = fit < static_cast<float>(std::numeric_limits<std::int32_t>::max())
		? std::max(static_cast<std::int32_t>(fit), std::int32_t{2})
		: std::numeric_limits<std::int32_t>::max();
	const std::int32_t marks = std::clamp(count, std::int32_t{2}, most);
	const float step = length / static_cast<float>(marks - 1);
	gfx::Color color = kTick.For(context.palette);
	if (flags.Has(ControlState::Disabled))
		color = color.WithAlpha(0.5f);
	const float half = kTickSize / 2;
	const auto dots = [&](float across) {
		for (std::int32_t i = 0; i < marks; i++) {
			const float along = start + static_cast<float>(i) * step;
			const gfx::Point center = horizontal ? gfx::Point{along, across}
				: gfx::Point{across, along};
			context.canvas.FillRRect({{center.x - half, center.y - half, center.x + half,
				center.y + half}, gfx::Radii::Uniform(kTickRadius)}, {.color = color});
		}
	};
	const float before = (horizontal ? rect.y0 : rect.x0) + 6 - kTickDistance;
	const float after = (horizontal ? rect.y1 : rect.x1) - 6 + kTickDistance;
	if ((static_cast<std::uint32_t>(location)
			& static_cast<std::uint32_t>(BHashMarkLocation::TopOrLeft)) != 0) {
		dots(before);
	}
	if ((static_cast<std::uint32_t>(location)
			& static_cast<std::uint32_t>(BHashMarkLocation::BottomOrRight)) != 0) {
		dots(after);
	}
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
	const gfx::Color& base, BOrientation orientation, ControlStateFlags /*flags*/,
	BorderFlags /*borders*/) const
{
	// macOS's thin divider (NSSplitView): the background and a line of 1 pt
	// in the middle, across the split view's orientation, in the color of
	// the look's other lines; pressed alike. The flat look's light edges
	// became white on a dark background.
	if (rect.x0 >= rect.x1 || rect.y0 >= rect.y1)
		return;
	gfx::Canvas& canvas = context.canvas;
	canvas.FillRect(rect, {.color = base});
	const gfx::Paint line{.color = context.palette.Get(BColorWhich::ControlBorder)};
	if (orientation == BOrientation::Horizontal) {
		const float x = std::floor((rect.x0 + rect.x1 - kLineWidth) / 2);
		canvas.FillRect({x, rect.y0, x + kLineWidth, rect.y1}, line);
	} else {
		const float y = std::floor((rect.y0 + rect.y1 - kLineWidth) / 2);
		canvas.FillRect({rect.x0, y, rect.x1, y + kLineWidth}, line);
	}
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
	const gfx::Color& /*base*/, ControlStateFlags flags, BorderFlags /*borders*/) const
{
	if (rect.x0 >= rect.x1 || rect.y0 >= rect.y1)
		return;
	// the field 2 pt in from the rectangle, which holds the focus ring
	// outside it: its ring, the document's color inside; with the keyboard
	// focus the focus ring over its edge and the room around it
	const Palette& palette = context.palette;
	gfx::Canvas& canvas = context.canvas;
	const bool focused = flags.Has(ControlState::Focused) && !flags.Has(ControlState::Disabled);
	const auto shape = [&rect](float in) {
		return gfx::RRect{{rect.x0 + in, rect.y0 + in, rect.x1 - in, rect.y1 - in},
			gfx::Radii::Uniform(std::max(0.0f, kTextFieldRadius + kTextFieldFocusOutside - in))};
	};
	const gfx::RRect field = shape(kTextFieldFocusOutside);
	const gfx::RRect inner = shape(kTextFieldFocusOutside + kLineWidth);
	const gfx::RRect focus = shape(kTextFieldFocusOutside + kTextFieldFocusInside);
	if (focus.rect.x0 < focus.rect.x1 && focus.rect.y0 < focus.rect.y1) {
		canvas.FillRing(field, inner, {.color = kTextFieldRing.For(palette)});
		canvas.FillRRect(inner, {.color = palette.Get(BColorWhich::DocumentBackground)});
		if (focused)
			canvas.FillRing(shape(0), focus, {.color = FocusRing(palette)});
	}
	rect = inner.rect;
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
	const gfx::Color& /*base*/, ControlStateFlags flags, BorderFlags borders,
	BOrientation /*orientation*/) const
{
	_DrawPullDownBackground(context, rect, gfx::Radii::Uniform(kButtonRadius), flags, borders);
}


void
MacControlLook::DrawButtonWithPopUpBackground(DrawContext& context, gfx::Rect& rect,
	float /*radius*/, const gfx::Color& /*base*/, ControlStateFlags flags,
	BorderFlags borders, BOrientation /*orientation*/) const
{
	_DrawPullDownBackground(context, rect, gfx::Radii::Uniform(kButtonRadius), flags, borders);
}


void
MacControlLook::DrawButtonWithPopUpBackground(DrawContext& context, gfx::Rect& rect,
	float leftTopRadius, float rightTopRadius, float leftBottomRadius,
	float rightBottomRadius, const gfx::Color& /*base*/, ControlStateFlags flags,
	BorderFlags borders, BOrientation /*orientation*/) const
{
	// as the push button's radii: square where the caller joins buttons
	const auto radius = [](float given) { return given > 0 ? kButtonRadius : 0.0f; };
	_DrawPullDownBackground(context, rect, {radius(leftTopRadius), radius(rightTopRadius),
		radius(rightBottomRadius), radius(leftBottomRadius)}, flags, borders);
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
	const gfx::Color& /*base*/, ControlStateFlags flags, BOrientation orientation,
	KnobStyle /*knobStyle*/) const
{
	// Nothing to scroll: an empty slot. \a rect lies inside BScrollBar's
	// border of 1, as the slot's: the thumb 1 from the slot's lighter edge
	// and 3 in from either end, so that it starts 1 into the slot.
	if (flags.Has(ControlState::Disabled))
		return;
	const bool horizontal = orientation == BOrientation::Horizontal;
	const float across0 = horizontal ? rect.y0 + 3 : rect.x0 + 4;
	const float across1 = across0 + kScrollThumbThickness;
	const float along0 = (horizontal ? rect.x0 : rect.y0) + 3;
	const float along1 = (horizontal ? rect.x1 : rect.y1) - 3;
	if (along0 >= along1)
		return;
	const gfx::Rect thumb = horizontal ? gfx::Rect{along0, across0, along1, across1}
		: gfx::Rect{across0, along0, across1, along1};
	if (context.palette.IsDark()) {
		context.canvas.FillRRect(Capsule({thumb.x0 - kLineWidth, thumb.y0 - kLineWidth,
			thumb.x1 + kLineWidth, thumb.y1 + kLineWidth}), {.color = kDarkScrollThumbRim});
	}
	context.canvas.FillRRect(Capsule(thumb), {.color = kScrollThumb.For(context.palette)});
}


void
MacControlLook::DrawScrollBarBorder(DrawContext& /*context*/, gfx::Rect /*rect*/,
	const gfx::Color& /*base*/, ControlStateFlags /*flags*/,
	BOrientation /*orientation*/) const
{
	// macOS's scroll bar has no border; the slot lies on the window's color.
}


float
MacControlLook::ScrollBarWidth(const TextSystem& /*text*/, BOrientation /*orientation*/) const
{
	// Haiku's measure, one less than the pixel count
	return kScrollBarWidth - 1;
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
	// A flat button (a toolbar's) shows only under the mouse or while it is
	// pressed or on: a capsule (around an icon a circle) darkening or
	// lightening what lies below (desktop-toolbar*.png)
	if (flags.Has(ControlState::Flat)) {
		const bool hover = flags.Has(ControlState::Hover) && !flags.Has(ControlState::Disabled);
		if ((pressed || hover) && rect.x0 < rect.x1 && rect.y0 < rect.y1) {
			const Shade& tint = pressed ? kFlatButtonPressed : kFlatButtonHover;
			context.canvas.FillRRect(Capsule(rect), {.color = tint.For(context.palette)});
		}
	} else {
		const Palette& palette = context.palette;
		const gfx::Color accent = palette.Get(BColorWhich::ControlHighlight);
		gfx::Color color = kButton.For(palette);
		if (flags.Has(ControlState::Disabled))
			color = kButtonDisabled.For(palette);
		else if (flags.Has(ControlState::DefaultButton))
			color = pressed ? Pressed(accent, palette) : accent;
		else if (pressed)
			color = kButtonPressed.For(palette);
		context.canvas.FillRRect({rect, radii}, {.color = color});
	}
	// the focus ring's part over the bezel (the frame drew the rest)
	if (flags.Has(ControlState::Focused) && !flags.Has(ControlState::Disabled)) {
		const float in = kButtonFocusInside;
		const gfx::Rect inner{rect.x0 + in, rect.y0 + in, rect.x1 - in, rect.y1 - in};
		const auto less = [in](float radius) { return std::max(0.0f, radius - in); };
		if (inner.x0 < inner.x1 && inner.y0 < inner.y1) {
			context.canvas.FillRing({rect, radii}, {inner, {less(radii.tl), less(radii.tr),
				less(radii.br), less(radii.bl)}}, {.color = FocusRing(context.palette)});
		}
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
// its state; with the keyboard focus, the focus ring 3 pt outside it (in the
// room MarkFocusInsets() keeps) and 0.5 pt over it, at 16 pt, as at a button
// (desktop-fokus3-checkbox.*.png, -radio). Gives the square.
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
		color = on ? Pressed(accent, palette) : kMarkBoxOffPressed.For(palette);

	const float radius = radiusPer16 * unit;
	context.canvas.FillRRect({box, gfx::Radii::Uniform(radius)}, {.color = color});
	if (flags.Has(ControlState::Focused) && !disabled) {
		const float out = kMarkFocusOutside * unit;
		const float in = kButtonFocusInside * unit;
		const gfx::Rect outer{box.x0 - out, box.y0 - out, box.x1 + out, box.y1 + out};
		const gfx::Rect inner{box.x0 + in, box.y0 + in, box.x1 - in, box.y1 - in};
		if (inner.x0 < inner.x1) {
			context.canvas.FillRing({outer, gfx::Radii::Uniform(radius + out)},
				{inner, gfx::Radii::Uniform(std::max(0.0f, radius - in))},
				{.color = FocusRing(palette)});
		}
	}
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
	return std::ceil(kButtonFrameInset * text.FontSize(FontRole::Plain) / kMacFontSize);
}


// A button with a menu (BButton with BBehavior::PopUp, a pull-down button):
// the push button's bezel with a chevron down where the popup button has its
// double arrow (not measured; macOS's pull-down button shows one chevron).
void
MacControlLook::_DrawPullDownBackground(DrawContext& context, gfx::Rect& rect,
	const gfx::Radii& radii, ControlStateFlags flags, BorderFlags borders) const
{
	const gfx::Rect bezel = rect;
	_DrawButtonBackground(context, rect, radii, flags, borders);
	if (bezel.x0 >= bezel.x1 || bezel.y0 >= bezel.y1)
		return;
	const float x = bezel.x1 - kPopUpArrowInset;
	const float y = (bezel.y0 + bezel.y1) / 2;
	gfx::Color color = context.palette.Get(BColorWhich::ControlText);
	if (flags.Has(ControlState::Disabled))
		color = color.WithAlpha(kDisabledArrowOpacity);
	else if (flags.Has(ControlState::DefaultButton))
		color = kDefaultButtonText;
	const float half = (kChevronFar - kChevronNear) / 2;
	const gfx::Point down[] = {{x - kChevronHalfWidth, y - half}, {x, y + half},
		{x + kChevronHalfWidth, y - half}};
	context.canvas.StrokePolyline(down, false, {.color = color, .strokeWidth = kChevronWidth,
		.cap = gfx::Paint::Cap::Round, .join = gfx::Paint::Join::Round});
}


std::optional<float>
MacControlLook::ControlHeight(ControlKind kind, const TextSystem& text) const
{
	const float scale = text.FontSize(FontRole::Plain) / kMacFontSize;
	const auto scaled = [scale](float height) { return std::round(height * scale); };
	switch (kind) {
		case ControlKind::Button:
		case ControlKind::MenuField:
			// the bezel, and the frame for the focus ring around it
			return scaled(kBezelHeight) + 2 * _ButtonFrameInset(text);
		case ControlKind::TextControl:
			// at least its text view and the ring, so that no line is cut,
			// and the room for the focus ring around it
			return std::max(scaled(kTextFieldHeight), TextViewHeight(text) + 2 * kLineWidth)
				+ 2 * kTextFieldFocusOutside;
		case ControlKind::TabBar:
			return scaled(kTabBarHeight);
		case ControlKind::CheckBox:
		case ControlKind::RadioButton:
			return scaled(kMarkBoxSide);
	}
	return std::nullopt;
}


std::optional<gfx::Size>
MacControlLook::SliderThumbSize(const TextSystem& text, BOrientation orientation) const
{
	const float scale = text.FontSize(FontRole::Plain) / kMacFontSize;
	const float along = std::round(kSliderThumbSize.w * scale);
	const float across = std::round(kSliderThumbSize.h * scale);
	if (orientation == BOrientation::Horizontal)
		return gfx::Size{along, across};
	return gfx::Size{across, along};
}


gfx::Size
MacControlLook::SwitchSize(const TextSystem& text) const
{
	const float scale = text.FontSize(FontRole::Plain) / kMacFontSize;
	return {std::round(kSwitchSize.w * scale), std::round(kSwitchSize.h * scale)};
}


void
MacControlLook::DrawSwitch(DrawContext& context, gfx::Rect& rect, const gfx::Color& /*base*/,
	ControlStateFlags flags) const
{
	// the track, the knob at the end it is switched to
	if (rect.x0 >= rect.x1 || rect.y0 >= rect.y1)
		return;
	const Palette& palette = context.palette;
	const bool on = flags.Has(ControlState::Activated);
	const bool disabled = flags.Has(ControlState::Disabled);
	const bool pressed = !disabled && flags.Has(ControlState::Clicked);
	gfx::Color track = pressed ? kSwitchOffPressed.For(palette) : kMarkBoxOff.For(palette);
	if (on) {
		const gfx::Color accent = palette.Get(BColorWhich::ControlMark);
		track = accent;
		if (disabled)
			track = Disabled(accent, palette);
		else if (pressed && palette.IsDark())
			track = Lightened(accent);
		else if (pressed)
			track = Pressed(accent, palette);
	} else if (disabled)
		track = kMarkBoxOffDisabled.For(palette);
	context.canvas.FillRRect(Capsule(rect), {.color = track});
	const float knobWidth = std::round((rect.x1 - rect.x0) * kSwitchKnobWidth);
	const gfx::Rect knob = on
		? gfx::Rect{rect.x1 - kSwitchKnobInset - knobWidth, rect.y0 + kSwitchKnobInset,
			rect.x1 - kSwitchKnobInset, rect.y1 - kSwitchKnobInset}
		: gfx::Rect{rect.x0 + kSwitchKnobInset, rect.y0 + kSwitchKnobInset,
			rect.x0 + kSwitchKnobInset + knobWidth, rect.y1 - kSwitchKnobInset};
	// disabled, only the track is paler (mac-reference/switch-disabled-*)
	for (const ShadowRing& ring : kSwitchKnobShadow) {
		context.canvas.FillRRect(Capsule({knob.x0 - ring.width, knob.y0 + ring.width,
			knob.x1 + ring.width, knob.y1 + ring.width}), {.color = {0, 0, 0, ring.opacity}});
	}
	context.canvas.FillRRect(Capsule(knob), {.color = kSwitchKnob.For(palette)});
}


bool
MacControlLook::HasStepper() const
{
	return true;
}


void
MacControlLook::DrawStepperButton(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& /*base*/, ControlStateFlags flags, ArrowDirection direction) const
{
	// one half: the push button's color, rounded at the outer corners; the
	// lower half begins with the line between them; a chevron in the middle
	if (rect.x0 >= rect.x1 || rect.y0 >= rect.y1)
		return;
	const Palette& palette = context.palette;
	gfx::Canvas& canvas = context.canvas;
	const bool up = direction == ArrowDirection::Up;
	const bool disabled = flags.Has(ControlState::Disabled);
	gfx::Color fill = kButton.For(palette);
	if (disabled)
		fill = kButtonDisabled.For(palette);
	else if (flags.Has(ControlState::Activated))
		fill = kButtonPressed.For(palette);
	const float r = kStepperRadius;
	canvas.FillRRect({rect, up ? gfx::Radii{r, r, 0, 0} : gfx::Radii{0, 0, r, r}},
		{.color = fill});
	if (!up) {
		canvas.FillRect({rect.x0, rect.y0, rect.x1, rect.y0 + kStepperLine},
			{.color = disabled ? kStepperLineDisabled.For(palette) : kButtonPressed.For(palette)});
	}
	const float x = (rect.x0 + rect.x1) / 2;
	const float y = (rect.y0 + rect.y1) / 2;
	const float half = kStepperChevronHalfHeight;
	gfx::Color color = palette.Get(BColorWhich::ControlText);
	if (disabled)
		color = color.WithAlpha(color.a * kStepperDisabledChevronOpacity);
	const float wide = kStepperChevronHalfWidth;
	const gfx::Point chevron[] = {{x - wide, up ? y + half : y - half},
		{x, up ? y - half : y + half}, {x + wide, up ? y + half : y - half}};
	canvas.StrokePolyline(chevron, false, {.color = color, .strokeWidth = kChevronWidth,
		.cap = gfx::Paint::Cap::Round, .join = gfx::Paint::Join::Round});
}


bool
MacControlLook::ScrollBarsOverlay() const
{
	return true;
}


void
MacControlLook::DrawOverlayScrollBar(DrawContext& context, gfx::Rect bar, gfx::Rect thumb,
	const gfx::Color& /*base*/, ControlStateFlags flags, BOrientation orientation,
	float opacity) const
{
	if (opacity <= 0)
		return;
	const Palette& palette = context.palette;
	const bool horizontal = orientation == BOrientation::Horizontal;
	const bool hover = flags.Has(ControlState::Hover);
	// across: 6 pt (under the mouse 11), 2.5 pt from the bar's far side
	const float across1 = (horizontal ? bar.y1 : bar.x1) - kOverlayInset;
	const float across0 = across1 - (hover ? kOverlayHoverThickness : kOverlayThickness);
	const auto band = [&](float from, float to) {
		return horizontal ? gfx::Rect{from, across0, to, across1}
			: gfx::Rect{across0, from, across1, to};
	};
	const auto faded = [opacity](gfx::Color color) { return color.WithAlpha(color.a * opacity); };
	const float barStart = (horizontal ? bar.x0 : bar.y0) + kOverlayEndInset;
	const float barEnd = (horizontal ? bar.x1 : bar.y1) - kOverlayEndInset;
	if (hover && barStart < barEnd) {
		context.canvas.FillRRect(Capsule(band(barStart, barEnd)),
			{.color = faded(kOverlayTrack.For(palette))});
	}
	const float thumbStart = (horizontal ? thumb.x0 : thumb.y0) + kOverlayEndInset;
	const float thumbEnd = (horizontal ? thumb.x1 : thumb.y1) - kOverlayEndInset;
	if (thumbStart >= thumbEnd)
		return;
	const Shade& color = hover ? kOverlayHoverThumb : kOverlayThumb;
	context.canvas.FillRRect(Capsule(band(thumbStart, thumbEnd)),
		{.color = faded(color.For(palette))});
}


float
MacControlLook::MenuCornerRadius() const
{
	return kMenuRadius;
}


bool
MacControlLook::ListRowsByLook() const
{
	return true;
}


void
MacControlLook::DrawListRow(DrawContext& context, gfx::Rect row, const gfx::Color& /*base*/,
	ControlStateFlags flags, ListKind kind) const
{
	// only a selected row has a background of its own
	if (!flags.Has(ControlState::Activated) || !row.IsFinite() || row.x0 >= row.x1
		|| row.y0 >= row.y1)
		return;
	const Palette& palette = context.palette;
	gfx::Color color = flags.Has(ControlState::Focused)
		? palette.Get(BColorWhich::ListSelectedBackground) : kUnfocusedSelection.For(palette);
	if (IsSidebar(kind)) {
		const gfx::Color accent = palette.Get(BColorWhich::ControlHighlight);
		if (!flags.Has(ControlState::Focused))
			color = kSidebarUnfocusedSelection.For(palette);
		else
			color = accent == kBlueAccent ? kSidebarSelection.For(palette) : accent;
	}
	if (kind != ListKind::List && !IsSidebar(kind)) {
		context.canvas.FillRect(row, {.color = color});
		return;
	}
	gfx::Rect inset{row.x0 + kListSelectionInset, row.y0, row.x1 - kListSelectionInset, row.y1};
	if (inset.x0 >= inset.x1)
		inset = row;
	const float radius = std::min({kListSelectionRadius, (inset.x1 - inset.x0) / 2,
		(inset.y1 - inset.y0) / 2});
	context.canvas.FillRRect({inset, gfx::Radii::Uniform(radius)}, {.color = color});
	// the next row selected too: the joint between them, the last point of
	// this one lighter, between the rounded corners
	if (flags.Has(ControlState::SelectedBelow) && inset.x0 + radius < inset.x1 - radius) {
		context.canvas.FillRect({inset.x0 + radius, inset.y1 - kLineWidth, inset.x1 - radius,
			inset.y1}, {.color = kJoinedRowsLine});
	}
}


void
MacControlLook::DrawListRowBackground(DrawContext& context, gfx::Rect row,
	const gfx::Color& base, ControlStateFlags flags) const
{
	DrawListRow(context, row, base, flags, ListKind::List);
}


gfx::Color
MacControlLook::ListRowTextColor(const Palette& palette, ControlStateFlags flags) const
{
	// white on the accent only; without the focus the selection is grey and
	// the text as in the other rows
	if (flags.Has(ControlState::Activated) && flags.Has(ControlState::Focused))
		return palette.Get(BColorWhich::ListSelectedItemText);
	return palette.Get(BColorWhich::ListItemText);
}


void
MacControlLook::DrawDisclosure(DrawContext& context, gfx::Rect rect, const gfx::Color& /*base*/,
	bool expanded, ControlStateFlags /*flags*/) const
{
	// the chevron in the middle of the latch's rectangle; pressed it stays
	// as it is (not measured)
	DrawChevron(context, rect, expanded, kDisclosure.For(context.palette));
}


float
MacControlLook::ListRowHeight(float height) const
{
	return std::isfinite(height) ? std::max(height, kListRowHeight) : kListRowHeight;
}


float
MacControlLook::ListRowTextInset(const TextSystem& text, ListKind kind) const
{
	// in an outline list the item begins where its text does (OutlineRow());
	// a column list's fields have their own margins
	if (kind == ListKind::List || kind == ListKind::SidebarList)
		return kListTextInset;
	if (kind == ListKind::Outline || kind == ListKind::SidebarOutline)
		return 0;
	return DefaultLabelSpacing(text);
}


float
MacControlLook::ColumnTitleHeight(float height) const
{
	return std::isfinite(height) ? std::max(height, kColumnTitleHeight) : kColumnTitleHeight;
}


void
MacControlLook::DrawColumnTitleBackground(DrawContext& context, gfx::Rect rect,
	const gfx::Color& base, ControlStateFlags flags) const
{
	// the list's background, no button
	if (!rect.IsFinite() || rect.x0 >= rect.x1 || rect.y0 >= rect.y1)
		return;
	context.canvas.FillRect(rect, {.color = base});
	if (flags.Has(ControlState::Clicked)) {
		const gfx::Color shade = context.palette.IsDark()
			? gfx::Color{1, 1, 1, kPressedTitleShade} : gfx::Color{0, 0, 0, kPressedTitleShade};
		context.canvas.FillRect(rect, {.color = shade});
	}
}


void
MacControlLook::DrawColumnTitleSeparator(DrawContext& context, gfx::Rect rect,
	const gfx::Color& /*line*/, const gfx::Color& /*light*/, BOrientation orientation) const
{
	if (!rect.IsFinite() || rect.x0 >= rect.x1 || rect.y0 >= rect.y1)
		return;
	if (orientation == BOrientation::Horizontal) {
		context.canvas.FillRect({rect.x0, rect.y1 - 1, rect.x1, rect.y1},
			{.color = kColumnTitleLine.For(context.palette)});
		return;
	}

	// short, in the middle of the bar above the line below it; before the
	// column, as macOS draws one before the first and none after the last
	// (table-columns.*.2x.png: at 21 and 146, the titles from 22 and 147)
	const float bar = rect.y1 - 1 - rect.y0;
	const float height = std::min(kColumnSeparatorHeight, bar);
	const float top = rect.y0 + std::min(kColumnSeparatorTop, bar - height);
	context.canvas.FillRect({rect.x0 - 1, top, rect.x0, top + height},
		{.color = kColumnSeparator.For(context.palette)});
}


gfx::Rect
MacControlLook::SortIndicatorFrame(gfx::Rect title) const
{
	// left of the line after the title, with room for some text before it
	constexpr float kRight = 1 + kSortIndicatorGap;
	if (!title.IsFinite() || title.Width() < kRight + kSortIndicatorWidth + kListTextInset)
		return {};
	const float x1 = title.x1 - kRight;
	const float middle = title.y0 + (title.Height() - 1) / 2 + kSortIndicatorDrop;
	return {x1 - kSortIndicatorWidth, middle - kSortIndicatorHeight / 2, x1,
		middle + kSortIndicatorHeight / 2};
}


void
MacControlLook::DrawSortIndicator(DrawContext& context, gfx::Rect rect,
	const gfx::Color& /*base*/, bool ascending, bool primary) const
{
	// macOS shows the order of the first sort column only
	if (!primary || !rect.IsFinite() || rect.x0 >= rect.x1 || rect.y0 >= rect.y1)
		return;
	const float x = (rect.x0 + rect.x1) / 2;
	const float y = (rect.y0 + rect.y1) / 2;
	const float span = std::max((rect.Width() - kSortIndicatorStroke) / 2, 0.0f);
	const float depth = std::max((rect.Height() - kSortIndicatorStroke) / 2, 0.0f);
	const float tip = ascending ? -depth : depth;
	const std::array<gfx::Point, 3> chevron{{{x - span, y - tip}, {x, y + tip},
		{x + span, y - tip}}};
	context.canvas.StrokePolyline(chevron, false, {.color = kSortIndicator.For(context.palette),
		.strokeWidth = kSortIndicatorStroke, .cap = gfx::Paint::Cap::Round,
		.join = gfx::Paint::Join::Round});
}


bool
MacControlLook::BoldSortedColumnTitle() const
{
	return true;
}


std::optional<gfx::Color>
MacControlLook::TextSelectionBackground(const Palette& palette,
	ControlStateFlags /*flags*/) const
{
	return kTextSelection.For(palette);
}


bool
MacControlLook::HighlightsMenuFieldLabel() const
{
	// macOS leaves a popup button's label as it is while its menu is open
	return false;
}


std::optional<gfx::Color>
MacControlLook::ListBackground(const Palette& palette, ListKind kind) const
{
	// a source list is tinted, the other lists lie on the window's color
	if (IsSidebar(kind))
		return kSidebarBackground.For(palette);
	return std::nullopt;
}


gfx::Color
MacControlLook::ListItemTextColor(const Palette& palette, ControlStateFlags flags,
	ListKind kind) const
{
	// in a source list a selected row without the focus has its text in the
	// accent
	if (IsSidebar(kind) && flags.Has(ControlState::Activated)
		&& !flags.Has(ControlState::Focused))
		return palette.Get(BColorWhich::ControlHighlight);
	return ListRowTextColor(palette, flags);
}


OutlineRowLayout
MacControlLook::OutlineRow(const TextSystem& /*text*/, gfx::Rect row, std::int32_t level,
	ListKind kind) const
{
	const float indent = (kind == ListKind::SidebarOutline ? kSidebarLevelIndent
		: kOutlineLevelIndent) * static_cast<float>(std::max(level, std::int32_t{0}));
	const float x = row.x0 + indent + kOutlineLatchX;
	// halves first, so that a huge row does not overflow
	const float y = row.y0 / 2 + row.y1 / 2 + kOutlineLatchDrop;
	const float half = kOutlineLatchSize / 2;
	return {{x - half, y - half, x + half, y + half}, row.x0 + indent + kOutlineItemLeft};
}


gfx::Size
MacControlLook::ColorWellSize(const TextSystem& /*text*/, ColorWellStyle style) const
{
	return style == ColorWellStyle::Expanded ? kExpandedColorWellSize : kColorWellSize;
}


void
MacControlLook::DrawColorWell(DrawContext& context, gfx::Rect rect, const gfx::Color& /*base*/,
	const gfx::Color& color, ColorWellStyle style, ControlStateFlags flags) const
{
	if (!rect.IsFinite() || !(rect.x1 > rect.x0) || !(rect.y1 > rect.y0))
		return;
	const Palette& palette = context.palette;
	gfx::Canvas& canvas = context.canvas;
	const bool disabled = flags.Has(ControlState::Disabled);
	const bool pressed = flags.Has(ControlState::Clicked) && !disabled;
	const bool open = flags.Has(ControlState::Activated) && !disabled;
	const bool focused = flags.Has(ControlState::Focused) && !disabled;
	// disabled, the whole well at half opacity
	const float opacity = disabled ? kColorWellDisabledOpacity : 1;
	const gfx::Color shown = color.WithAlpha(opacity);

	// the color in \a shape with its darker edge
	const auto fill = [&](const gfx::RRect& shape) {
		canvas.FillRRect(shape, {.color = shown});
		// StrokeRRect() strokes inside the shape
		const gfx::Rect r = shape.rect;
		if (r.x1 - r.x0 > kColorEdge && r.y1 - r.y0 > kColorEdge) {
			canvas.StrokeRRect(shape, {.color = {0, 0, 0, kColorEdgeDarken * opacity},
				.strokeWidth = kColorEdge});
		}
	};
	// focused, an edge of 2 pt inside \a shape
	const auto edge = [&](const gfx::RRect& shape) {
		if (!focused)
			return;
		const gfx::Rect r = shape.rect;
		if (r.x1 - r.x0 <= kColorWellFocusEdge || r.y1 - r.y0 <= kColorWellFocusEdge)
			return;
		canvas.StrokeRRect(shape,
			{.color = FocusRing(palette), .strokeWidth = kColorWellFocusEdge});
	};

	if (style == ColorWellStyle::Expanded) {
		const float height = rect.y1 - rect.y0;
		const float button = std::min(height, rect.x1 - rect.x0);
		const float swatchRight = std::max(rect.x0, rect.x1 - button - kExpandedGap);
		const float radius = std::min(kExpandedRadius, height / 2);
		const gfx::RRect swatch{{rect.x0, rect.y0, swatchRight, rect.y1},
			gfx::Radii::Uniform(std::min(radius, (swatchRight - rect.x0) / 2))};
		if (swatchRight > rect.x0) {
			fill(swatch);
			edge(swatch);
		}
		const gfx::RRect knob{{rect.x1 - button, rect.y0, rect.x1, rect.y1},
			gfx::Radii::Uniform(std::min(radius, button / 2))};
		gfx::Color face = kButton.For(palette);
		if (pressed)
			face = kButtonPressed.For(palette);
		else if (open)
			face = kColorWellButtonOpen.For(palette);
		canvas.FillRRect(knob, {.color = face.WithAlpha(face.a * opacity)});
		const float diameter = std::min(kColorWheelDiameter, button - 2);
		if (diameter > 0) {
			const float cx = (knob.rect.x0 + knob.rect.x1) / 2;
			const float cy = (knob.rect.y0 + knob.rect.y1) / 2;
			const gfx::Rect wheel{cx - diameter / 2, cy - diameter / 2, cx + diameter / 2,
				cy + diameter / 2};
			// disabled, the hues faded into the disabled button (on the
			// window's background as opaque as the button at half opacity)
			const gfx::Color faded = kButtonDisabled.For(palette)
				.WithAlpha(1 - kColorWellDisabledOpacity);
			DrawColorWheel(context, wheel, disabled ? std::optional(faded) : std::nullopt);
		}
		return;
	}

	const gfx::RRect capsule = Capsule(rect);
	if (style == ColorWellStyle::Minimal) {
		fill(capsule);
		if (pressed)
			canvas.FillRRect(capsule, {.color = {0, 0, 0, kColorEdgeDarken}});
		edge(capsule);
		return;
	}

	// Default: the ring, the color inside it
	gfx::Color ring = kColorWellRing.For(palette);
	if (open)
		ring = palette.Get(BColorWhich::ControlMark);
	else if (pressed)
		ring = kButtonPressed.For(palette);
	else if (focused)
		ring = palette.Get(BColorWhich::ControlMark);
	canvas.FillRRect(capsule, {.color = ring.WithAlpha(ring.a * opacity)});
	const gfx::Rect inner{rect.x0 + kColorWellRingWidth, rect.y0 + kColorWellRingWidth,
		rect.x1 - kColorWellRingWidth, rect.y1 - kColorWellRingWidth};
	if (inner.x1 > inner.x0 && inner.y1 > inner.y0)
		fill(Capsule(inner));
}


void
MacControlLook::DrawListLatch(DrawContext& context, gfx::Rect rect, const gfx::Color& base,
	bool expanded, ControlStateFlags flags, ListKind kind) const
{
	if (!IsSidebar(kind)) {
		DrawDisclosure(context, rect, base, expanded, flags);
		return;
	}
	DrawChevron(context, rect, expanded, kSidebarDisclosure.For(context.palette));
}


bool
MacControlLook::ColumnRowDividers() const
{
	// macOS's tables have no lines between their rows
	// (table-columns.*.2x.png: the background throughout)
	return false;
}


Insets
MacControlLook::MenuItemMargins(const TextSystem& text) const
{
	// the label 25.5 pt in, rows of 24 pt: the menu's row is its font's line,
	// the margins and a point between the rows (Haiku's inclusive bounds)
	const Insets base = fBase->MenuItemMargins(text);
	const FontHeight height = text.Height(FontRole::Plain);
	const float line = std::ceil(height.ascent + height.descent + height.leading);
	const float room = std::max(0.0f, kMenuRowHeight - 1 - line);
	const float top = std::floor(room / 2);
	return {kMenuLabelInset, top, base.right, room - top};
}


void
MacControlLook::DrawMenuItemMark(DrawContext& context, const gfx::Rect& margin,
	const gfx::Color& color, ControlStateFlags /*flags*/) const
{
	// macOS's check mark: from the margin's left, around the row's middle
	const float middle = (margin.y0 + margin.y1) / 2;
	const auto at = [&margin, middle](gfx::Point point) {
		return gfx::Point{margin.x0 + point.x, middle + point.y};
	};
	const std::array<gfx::Point, 3> mark = {at(kMenuMarkStart), at(kMenuMarkValley),
		at(kMenuMarkEnd)};
	context.canvas.StrokePolyline(mark, false, {.color = color,
		.strokeWidth = kMenuMarkStroke, .cap = gfx::Paint::Cap::Round,
		.join = gfx::Paint::Join::Round});
}


Insets
MacControlLook::MenuShadowInsets() const
{
	const float side = kMenuShadowReach - kMenuShadowShrink;
	return {side, side - kMenuShadowDrop, side, side + kMenuShadowDrop};
}


void
MacControlLook::DrawMenuShadow(DrawContext& context, gfx::Rect menu) const
{
	// rings from the smaller, lower rectangle outwards, each wider by a
	// sixteenth of the reach and a little less opaque; the menu covers the
	// inner ones. Over a material (DrawContext::materials, NewGUI
	// specification 18.20) they would show through it: each ring is then
	// the smallest rounded rectangle around it and the menu, so that they
	// lie beside the menu as before and never on it.
	if (!menu.IsFinite() || menu.x0 >= menu.x1 || menu.y0 >= menu.y1)
		return;
	const bool dark = context.palette.IsDark();
	const float opacity = dark ? kDarkMenuShadowOpacity : kMenuShadowOpacity;
	const float falloff = dark ? kDarkMenuShadowFalloff : kMenuShadowFalloff;
	const gfx::Rect base{menu.x0 + kMenuShadowShrink, menu.y0 + kMenuShadowShrink + kMenuShadowDrop,
		menu.x1 - kMenuShadowShrink, menu.y1 - kMenuShadowShrink + kMenuShadowDrop};
	const auto level = [&base](float u) {
		const float grow = kMenuShadowReach * u;
		return gfx::RRect{{base.x0 - grow, base.y0 - grow, base.x1 + grow, base.y1 + grow},
			gfx::Radii::Uniform(std::max(0.0f, kMenuRadius - kMenuShadowShrink + grow))};
	};
	// around the menu too: rounded by the menu's radius and by as much more
	// as it reaches least beyond the menu, so that each lies inside the next
	const auto around = [&menu, &level](float u) {
		const gfx::Rect ring = level(u).rect;
		const gfx::Rect rect{std::min(ring.x0, menu.x0), std::min(ring.y0, menu.y0),
			std::max(ring.x1, menu.x1), std::max(ring.y1, menu.y1)};
		const float least = std::min({menu.x0 - rect.x0, menu.y0 - rect.y0, rect.x1 - menu.x1,
			rect.y1 - menu.y1});
		return gfx::RRect{rect, gfx::Radii::Uniform(kMenuRadius + least)};
	};
	for (int ring = 0; ring < kMenuShadowRings; ring++) {
		const float inner = static_cast<float>(ring) / kMenuShadowRings;
		const float outer = static_cast<float>(ring + 1) / kMenuShadowRings;
		const float alpha = opacity * std::pow(1 - (inner + outer) / 2, falloff);
		if (context.materials) {
			context.canvas.FillRing(around(outer), around(inner), {.color = {0, 0, 0, alpha}});
			continue;
		}
		// a menu narrower than the shrinking has no inner ring
		const gfx::RRect in = level(inner);
		if (in.rect.x0 < in.rect.x1 && in.rect.y0 < in.rect.y1)
			context.canvas.FillRing(level(outer), in, {.color = {0, 0, 0, alpha}});
		else
			context.canvas.FillRRect(level(outer), {.color = {0, 0, 0, alpha}});
	}
}


Insets
MacControlLook::TextControlInsets(const TextSystem& text) const
{
	// the text view in the middle of the field: 3 pt from top and bottom,
	// less for a taller line, never into the ring; the field lies inside the
	// room for the focus ring
	const float field = ControlHeight(ControlKind::TextControl, text).value_or(0)
		- 2 * kTextFieldFocusOutside;
	const float room = std::floor((field - TextViewHeight(text)) / 2);
	const float inset = std::clamp(room, kLineWidth, kTextFieldInset) + kTextFieldFocusOutside;
	const float side = kTextFieldSideInset + kTextFieldFocusOutside;
	return {side, inset, side, inset};
}


bool
MacControlLook::HasScrollBarArrows() const
{
	return false;
}


void
MacControlLook::DrawTabContentFrame(DrawContext& context, gfx::Rect& rect,
	const gfx::Color& /*base*/, BorderFlags /*borders*/) const
{
	// the surface, rounded less than a box's, with a soft edge of 1 pt in two
	// halves; it has no frame, so the rectangle stays (L6)
	if (rect.x0 >= rect.x1 || rect.y0 >= rect.y1)
		return;
	const Palette& palette = context.palette;
	gfx::Canvas& canvas = context.canvas;
	const auto inset = [&rect](float by) {
		return gfx::RRect{{rect.x0 + by, rect.y0 + by, rect.x1 - by, rect.y1 - by},
			gfx::Radii::Uniform(std::max(0.0f, kTabContentRadius - by))};
	};
	const float half = kLineWidth / 2;
	canvas.FillRRect(inset(0), {.color = kTabContentEdge.For(palette)});
	canvas.FillRRect(inset(half), {.color = kTabContentInnerEdge.For(palette)});
	canvas.FillRRect(inset(kLineWidth), {.color = kGroupSurface.For(palette)});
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
