// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

#include <libmaclook/private/mac_control_look.hpp>

#include <libmaclook/mac_look.hpp>
#include <libmaclook/private/mac_colors.hpp>
#include <libmaclook/private/mac_window_decorator.hpp>

#include <libngui/ControlLook.hpp>
#include <libngui/FlatLook.hpp>
#include <libngui/LookRegistry.hpp>
#include <libngui/Palette.hpp>
#include <libngui/TextSystem.hpp>
#include <libngui/WindowDecorator.hpp>
#include <libngui/gfx/Color.hpp>
#include <libngui/gfx/GlyphRun.hpp>
#include <libngui/gfx/Paint.hpp>
#include <libngui/gfx/Point.hpp>
#include <libngui/gfx/RRect.hpp>
#include <libngui/gfx/Rect.hpp>
#include <libngui/gfx/Size.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <numbers>
#include <optional>
#include <string>
#include <string_view>

using namespace ngui;

namespace maclook::details {

namespace {

// Push button (docs/mac-look-measurements.md section 1): rounded 6 pt, no
// outline, one flat color per state.
constexpr float button_radius = 6;
constexpr Shade button_shade{.light = hex(0xEBEBEB), .dark = hex(0x303030)};
constexpr Shade button_pressed{.light = hex(0xD4D4D4), .dark = hex(0x444444)};
constexpr Shade button_disabled{.light = hex(0xF5F5F5), .dark = hex(0x262626)};
// A toolbar's buttons (ControlState::Flat; mac-reference/screenshots/
// desktop-toolbar.*.png and desktop-toolbar-gedrueckt.*.png, 2x): nothing
// without the mouse; under it a circle of 27 pt around the icon, black at
// 5 % (#F2F2F2 on white) or white at 9 % (#3A403F on #262C2B), pressed black
// at 10 % (#E6E6E6) or white at 15 % (#494F4E).
constexpr Shade flat_button_hover{.light = hex(0x000000, 0.05F),
                                  .dark = hex(0xFFFFFF, 0.09F)};
constexpr Shade flat_button_pressed{.light = hex(0x000000, 0.1F),
                                    .dark = hex(0xFFFFFF, 0.15F)};
constexpr gfx::Color default_button_text = hex(0xFFFFFF);

// The accent colors come from the palette (mac_palette(), with the system's
// accent color): the default button BColorWhich::ControlHighlight (#007AFF),
// check box and radio button on BColorWhich::ControlMark (#0077F9 /
// #067DFF), the keyboard focus BColorWhich::KeyboardNavigation (#0067F4 /
// #1AA9FF) at half opacity. The ring (desktop-fokus-*.png, 2x, docs/mac-look-
// measurements.md) is 3.5 pt wide: around a button 3 pt outside its bezel and
// 0.5 pt over it, around a text field 2 pt outside and 1.5 pt over its edge.
constexpr float focus_ring_opacity = 0.5F;
constexpr float button_focus_inside = 0.5F;
constexpr float slider_focus_outside = 3.5F;
constexpr float mark_focus_outside = 3;
constexpr float text_field_focus_outside = 2;
constexpr float text_field_focus_inside = 1.5F;
// An accent pressed: light 10 % darker, dark 10 % of the way towards white,
// as the push button gets darker or lighter (#EBEBEB to #D4D4D4, #303030 to
// #444444). Measured on the default button (button-default-pressed.*.2x.png):
// #007AFF gives #006EE6 light and #1987FF dark.
constexpr float pressed_accent_factor = 0.9F;
constexpr float dark_pressed_accent_lighten = 0.1F;
// An accent disabled: at 44 % over the window's background. Fitted to the
// check box on and disabled (checkbox-disabled.*.2x.png, docs/mac-look-
// measurements.md section 3).
constexpr float disabled_accent_opacity = 0.44F;

// Check box and radio button (docs/mac-look-measurements.md sections 1 and 3):
// a box of 16 pt at macOS's font of 13 pt (ControlHeight() scales it with the
// plain font), the check box rounded, the radio button round, no outline; off a
// light gray, on (and mixed) the accent with a white mark. The radius and the
// marks are fitted to mac-reference/{checkbox,radio}-*.2x.png, in points of the
// 16-point box: a circular radius of 5.5 comes closest to macOS's continuous
// corners (measured 4.5 to 5 by a circle fit, docs/mac-look-measurements.md
// section 1).
constexpr float mark_box_size = 16;
constexpr float check_box_radius = 5.5F;
constexpr Shade mark_box_off{.light = hex(0xE6E6E6), .dark = hex(0x343434)};
// Not measured: off and disabled (the off color at half opacity). Off and
// pressed (checkbox-off-pressed.*.2x.png): the gray 10 % darker, dark 10 %
// towards white. On, the accent, pressed as any accent (above; measured on
// checkbox-on-pressed.*.2x.png and radio-on-pressed.*.2x.png: #006BE1 /
// #1E8AFF).
constexpr Shade mark_box_off_disabled{.light = hex(0xE6E6E6, 0.5F),
                                      .dark = hex(0x343434, 0.5F)};
constexpr Shade mark_box_off_pressed{.light = hex(0xCFCFCF),
                                     .dark = hex(0x484848)};
// The mark: white, at half opacity when disabled (measured on
// checkbox-disabled.*.2x.png)
constexpr gfx::Color mark_color = hex(0xFFFFFF);
constexpr gfx::Color mark_disabled = hex(0xFFFFFF, 0.5F);
// The check mark: a hook through three points, stroked 2 pt round
constexpr auto check_mark =
    std::to_array<gfx::Point>({{.x = 3.95F, .y = 8.7F},
                               {.x = 6.95F, .y = 12.05F},
                               {.x = 11.8F, .y = 4.65F}});
constexpr float check_mark_width = 2;
// The mixed state: a bar of 6.5 x 2 pt in the middle, rounded 1 pt
constexpr gfx::Rect mixed_mark{.x0 = 4.75F, .y0 = 7, .x1 = 11.25F, .y1 = 9};
// The radio button's dot: 5 pt across, in the middle
constexpr float radio_dot = 5;

// The progress bar (mac-reference/progress.*.2x.png): a capsule 8 pt high in
// the middle of its frame, the track with a 0.5-pt edge, the fill (the bar's
// color, the accent) a capsule over it from the left, without edge.
constexpr float progress_height = 8;
constexpr float progress_edge = 0.5F;
constexpr Shade progress_track{.light = hex(0xF0F0F0), .dark = hex(0x303030)};
constexpr Shade progress_track_edge{.light = hex(0xDFDFDF),
                                    .dark = hex(0x383838)};

// The slider (mac-reference/slider.*.2x.png): a track 6 pt thick, rounded,
// left of the thumb in the accent (BColorWhich::ControlMark), right of it
// gray; the thumb a capsule, white in light mode with a soft shadow,
// #DDDDDD in dark mode with a dark edge below. The thumb fills the frame
// BSlider gives it, macOS's 20 x 16 at 13 pt (SliderThumbSize()).
constexpr Shade slider_track{.light = hex(0xE6E6E6), .dark = hex(0x343434)};
constexpr Shade slider_thumb{.light = hex(0xFFFFFF), .dark = hex(0xDDDDDD)};
// The shadow, which macOS blurs, as rings of falling opacity around the
// thumb (light: black at 3, 2 and 1.5 %, together about 7 % at the edge and
// 1.5 % 3 pt out, as measured), and in dark mode a darker edge below
struct ShadowRing {
  float width;
  float opacity;
};
constexpr auto thumb_shadow =
    std::to_array<ShadowRing>({{.width = 0.5F, .opacity = 0.03F},
                               {.width = 1.5F, .opacity = 0.02F},
                               {.width = 3, .opacity = 0.015F}});
constexpr gfx::Color dark_thumb_edge = hex(0x1B1B1B);

// The popup button (mac-reference/popup.*.2x.png, BMenuField): a bezel like
// the push button's, the double arrow at its right, its center 13.75 pt from
// the right edge: two chevrons 6 pt wide and 3 pt high, 3.2 pt apart,
// stroked 1.4 pt round in the control text's color.
constexpr float pop_up_arrow_inset = 13.75F;
constexpr float chevron_half_width = 3;
constexpr float chevron_near = 1.6F;
constexpr float chevron_far = 4.6F;
constexpr float chevron_width = 1.4F;
// Disabled (popup-disabled.*.2x.png): the surface the disabled button's, the
// arrow the control text at 30 % (#B6B6B6 on #F5F5F5, #5C5C5C on #262626)
constexpr float disabled_arrow_opacity = 0.3F;

// The group box and the content of a tab view (mac-reference/box.*.2x.png):
// a filled area without outline, its title above it (NewGUI specification
// 18.11); a circular radius of 11.5 pt comes closest to macOS's continuous
// corners. The views in it lie on the surface.
constexpr Shade group_surface{.light = hex(0xF7F7F7), .dark = hex(0x252525)};
constexpr float group_radius = 11.5F;
// Not measured: how far the box's content lies from its edge (NSBox's
// content margins). The look takes 6 pt, more than the corners need
// (3.4 pt), so that no view reaches out of them.
constexpr float group_inset = 6;

// The tab bar (mac-reference/tabs.*.2x.png): the tabs as a segmented
// control, centered on the top edge of the content's surface (TabBar(),
// NewGUI specification 18.12). The track is black at 8 % (dark mode: white)
// over what lies beneath, rounded 6 pt at its ends; the selected segment is
// the accent (BColorWhich::ControlMark), rounded 6 pt, its label white.
constexpr Shade tab_track{.light = hex(0x000000, 20 / 255.0F),
                          .dark = hex(0xFFFFFF, 20 / 255.0F)};
constexpr float tab_radius = 6;
constexpr gfx::Color selected_tab_text = hex(0xFFFFFF);

// The separator (mac-reference/separator.*.2x.png) and the borders of the
// look: a line of 1 pt in the controls' border color
// (BColorWhich::ControlBorder, #E6E6E6 / #343434).
constexpr float line_width = 1;

// The content of a tab view (mac-reference/tabs.*.2x.png): the group's
// surface, rounded 5 pt, with a soft edge of 1 pt (its outer half #ECECEC /
// #404040, its inner #F4F4F4 / #313131).
constexpr float tab_content_radius = 5;
constexpr Shade tab_content_edge{.light = hex(0xECECEC), .dark = hex(0x404040)};
constexpr Shade tab_content_inner_edge{.light = hex(0xF4F4F4),
                                       .dark = hex(0x313131)};

// The scroll bar in the legacy style (mac-reference/scroller-*-legacy.*.1x.png;
// the 2x images hold the same drawing at 1x): 17 pt across, without arrows;
// the slot a band 11 pt thick, 3 pt in from the bar's sides and ends, with a
// 1-pt edge on either side, the darker one below a horizontal bar and left of
// a vertical one; the thumb a capsule 8 pt thick, 1 pt from the lighter edge
// (4 pt from the top of a horizontal bar, 5 from the left of a vertical
// one).
constexpr float scroll_bar_width = 17;
constexpr Shade scroll_slot{.light = hex(0xFAFAFA), .dark = hex(0x2B2B2B)};
constexpr Shade scroll_slot_edge{.light = hex(0xEFEFEF), .dark = hex(0x2C2C2C)};
constexpr Shade scroll_slot_dark_edge{.light = hex(0xEAEAEA),
                                      .dark = hex(0x3B3B3B)};
constexpr Shade scroll_thumb{.light = hex(0x7D7D7D), .dark = hex(0x959595)};
constexpr float scroll_slot_thickness = 11;
constexpr float scroll_thumb_thickness = 8;
// dark mode: a darker rim of 1 pt around the thumb
constexpr gfx::Color dark_scroll_thumb_rim = hex(0x242424);

// The scroll bar over the content (NewGUI specification 18.15), measured in
// real windows (mac-reference/screenshots/overlay-scroller-idle.*.png
// without the mouse, menu.light.png and menu-dark.png under it, 2x): only
// the thumb, a capsule 6 pt thick, 2.5 pt from the bar's far side; under the
// mouse thumb and track widen to 11 pt, the track a capsule behind the
// thumb. Along the bar the track ends 3 pt from its ends, the thumb 3 pt in
// from the ends NewGUI gives. The look applies the opacity NewGUI gives
// while it fades.
constexpr float overlay_thickness = 6;
constexpr float overlay_hover_thickness = 11;
constexpr float overlay_inset = 2.5F;
constexpr float overlay_end_inset = 3;
constexpr Shade overlay_thumb{.light = hex(0x808080), .dark = hex(0x9D9E9E)};
constexpr Shade overlay_hover_thumb{.light = hex(0x7A7A7A),
                                    .dark = hex(0xA2A4A3)};
constexpr Shade overlay_track{.light = hex(0xF3F3F3), .dark = hex(0x313533)};

// The switch (mac-reference/switch-on.*.2x.png, NSSwitch): a capsule of
// 54 x 24 at 13 pt, on in the accent (ControlMark), off in the check box's
// gray; the knob a capsule 2 pt in from the track, a little more than half
// as wide, white (dark mode: white at 85 %, the accent shows through).
constexpr gfx::Size switch_size{.w = 54, .h = 24};
constexpr float switch_knob_inset = 2;
constexpr float switch_knob_width = 0.6F;
constexpr Shade switch_knob{.light = hex(0xFFFFFF),
                            .dark = hex(0xFFFFFF, 0.85F)};
// the knob's soft shadow on the track, which macOS blurs: mostly below it,
// black at 3 % up to 2 pt down and wider, then 3 % up to 1 pt
constexpr auto switch_knob_shadow = std::to_array<ShadowRing>(
    {{.width = 2, .opacity = 0.03F}, {.width = 1, .opacity = 0.03F}});
// pressed (mac-reference/switch-pressed.*.2x.png, switch-off-pressed.*): on,
// the accent darker by pressed_accent_factor (light) or 9 % towards white
// (dark); off, the gray 8 % darker (light) or 10 % lighter (dark)
constexpr float dark_pressed_switch_lighten = 0.09F;
constexpr Shade switch_off_pressed{.light = hex(0xD2D2D2),
                                   .dark = hex(0x494949)};

// The stepper (mac-reference/stepper.*.2x.png, NSStepper): two halves of the
// push button's color, rounded 6 at the outer corners, a line of the pressed
// button's color between them, a chevron in the control text's color in
// each.
constexpr float stepper_radius = 6;
// fitted to the reference: the line between the halves 0.5 pt, the chevrons
// 10 pt wide and 4 pt high in the middles of the halves, stroked as the
// popup button's
constexpr float stepper_line = 0.5F;
constexpr float stepper_chevron_half_width = 5;
constexpr float stepper_chevron_half_height = 2;
// disabled (mac-reference/stepper-disabled.*.2x.png): the halves the disabled
// button's, the line lighter, the chevrons at 30 %
constexpr Shade stepper_line_disabled{.light = hex(0xE3E3E3),
                                      .dark = hex(0x363636)};
constexpr float stepper_disabled_chevron_opacity = 0.3F;

// The menu (measured by hand, docs/mac-look-measurements.md section 4): its
// corners rounded 13, its material where the platform has materials (NewGUI
// specification 18.20: macOS's own, blurring what is behind) with a tint
// over it, else opaque in the measured color; an edge; the selected row
// rounded 7, 5 pt in from the sides. The edge (mac-reference/screenshots/
// menu.light.png, menu-dark.png, desktop-glas2-nativ.*.png, 2x): a line of
// 0.5 pt, light black at 20 %, dark #060706, and inside it a highlight, light
// 0.5 pt white, dark 1 pt white at 28 %; what lies inside starts 1 pt in. The
// tint (desktop-glas2-nativ.*.png over NewGUI's window, against
// desktop-glas2-glass.*.png, macOS's glass without it): light black at 3 %,
// dark white at 4 %. How the values follow from the screenshots:
// docs/mac-look-measurements.md section 4.
constexpr float menu_radius = 13;
constexpr Shade menu_edge{.light = hex(0x000000, 0.2F), .dark = hex(0x060706)};
constexpr float menu_edge_line = 0.5F;
constexpr Shade menu_highlight{.light = hex(0xFFFFFF),
                               .dark = hex(0xFFFFFF, 0.28F)};
constexpr float menu_highlight_width = 0.5F;
constexpr float dark_menu_highlight_width = 1;
constexpr Shade menu_material_tint{.light = hex(0x000000, 0.03F),
                                   .dark = hex(0xFFFFFF, 0.04F)};
// The menu's shadow (mac-reference/screenshots/menu.light.png, menu-dark.png,
// 2x, measured on the window below it): black, at the menu's edge 9 % above,
// 13.5 % beside and 18 % below it (dark 10, 15 and 23 %), fading out over
// about 15 to 20 pt, light faster than linearly. Drawn as rings around the
// menu 3 pt smaller and 3 pt lower, 20 pt wide: they reach 14 pt above, 17
// beside and 20 below, their opacity falling with the square of the
// distance from 17 % (light: at the menu's edge 8, 12 and 17 %) or linearly
// from 21 % (dark: 15, 18 and 21 %); fitted to the screenshots.
constexpr float menu_shadow_shrink = 3;
constexpr float menu_shadow_drop = 3;
constexpr float menu_shadow_reach = 20;
constexpr float menu_shadow_opacity = 0.17F;
constexpr float dark_menu_shadow_opacity = 0.21F;
// light, the opacity falls with the square of the distance, dark linearly
constexpr float menu_shadow_falloff = 2;
constexpr float dark_menu_shadow_falloff = 1;
constexpr int menu_shadow_rings = 16;
constexpr float menu_selection_inset = 5;
constexpr float menu_selection_radius = 7;
// The menu's items (mac-reference/screenshots/menu.light.png, 2x, from the
// menu's outer edge): rows of 24 pt, the label 25.5 pt in; the check mark a
// stroke of 1.9 pt with round ends from (12, +1.2) through (14.65, +4.3) to
// (19.4, -2.7), y from the row's middle, in the label's color (fitted to the
// screenshot, docs/mac-look-measurements.md section 4).
constexpr float menu_row_height = 24;
constexpr float menu_label_inset = 25.5F;
constexpr gfx::Point menu_mark_start{.x = 12.0F, .y = 1.2F};
constexpr gfx::Point menu_mark_valley{.x = 14.65F, .y = 4.3F};
constexpr gfx::Point menu_mark_end{.x = 19.4F, .y = -2.7F};
constexpr float menu_mark_stroke = 1.9F;

// The rows of lists (docs/mac-look-measurements.md section 6; colors from
// mac-reference/table-inset*.2x.png, sRGB, the shapes from
// screenshots/listen-fokus-*.png): the selected row with the focus in the
// palette's selection color (#0064E1 / #0059D1), without it gray; in a list
// (a macOS table) 10 pt in from the sides and rounded 8.5, in an outline
// list and a list with columns across the whole row, square. Its text is
// white only with the focus.
constexpr Shade unfocused_selection{.light = hex(0xDCDCDC),
                                    .dark = hex(0x464646)};
constexpr float list_selection_inset = 10;
constexpr float list_selection_radius = 8.5F;
// Two selected rows one below the other (table-inset-multi.*.2x.png): each
// rounded on its own, the last point of the upper one white at 10 % over its
// color (docs/mac-look-measurements.md section 6)
constexpr gfx::Color joined_rows_line = hex(0xFFFFFF, 0.1F);

// The rows are at least 24 pt high, in every kind of list; in a list (a
// macOS table) the text begins 19 pt from the left, 9 pt inside the
// selection (mac-reference/table-inset.*.2x.png).
constexpr float list_row_height = 24;
constexpr float list_text_inset = list_selection_inset + 9;

// The titles of a column list (mac-reference/table-columns.*.2x.png, sRGB):
// a bar 28 pt high, the line below included, on the list's background
// (HeaderBackground, the panel's: #FFFFFF / #1E1E1E); after a title a line
// of 1 x 16 pt, 6 pt below the top, #E5E5E5 / #424242; below all a line of
// 1 pt, #E5E5E5 / #383838. The column sorted by first has a chevron of
// 7 x 4.5 pt, 7 pt left of the line after its title and 0.75 pt below the
// middle of the bar, pointing up when ascending, #7F7F7F / #9E9E9E, and its
// title is bold (macOS: semibold). A pressed title is darker (lighter in
// dark mode) by 6 % (not measured).
constexpr float column_title_height = 28;
constexpr float column_separator_height = 16;
constexpr float column_separator_top = 6;
constexpr Shade column_separator{.light = hex(0xE5E5E5), .dark = hex(0x424242)};
constexpr Shade column_title_line{.light = hex(0xE5E5E5),
                                  .dark = hex(0x383838)};
constexpr float sort_indicator_width = 7;
constexpr float sort_indicator_height = 4.5F;
constexpr float sort_indicator_gap = 7;
constexpr float sort_indicator_drop = 0.75F;
constexpr float sort_indicator_stroke = 1;
constexpr Shade sort_indicator{.light = hex(0x7F7F7F), .dark = hex(0x9E9E9E)};
constexpr float pressed_title_shade = 0.06F;

// The latch of an outline list (mac-reference/outline-inset.*.2x.png): a
// chevron, its arms 3.5 pt from the tip to each side and 3.5 pt deep,
// stroked 1.5 pt with round ends, pointing right when collapsed and down
// when expanded, #7F7F7F / #9A9A9A.
constexpr float disclosure_half_span = 3.5F;
constexpr float disclosure_depth = 3.5F;
constexpr float disclosure_stroke = 1.5F;
constexpr Shade disclosure{.light = hex(0x7F7F7F), .dark = hex(0x9A9A9A)};

// The rows of an outline list (screenshots/listen-fokus-*.png, 2x, from the
// list's left edge): the chevron's middle 18 pt in when open, 19 when
// closed, 1.5 and 0.75 pt below the row's middle; the look puts both at
// 18.5 and 1 pt and lets a click take 14 pt square around it. The text of
// the top level begins its ink at 28 pt, each level 13 pt further, in a
// source list 12 pt (the docs once had 11: a misreading); SF's capitals
// begin about 1 pt right of the text's origin, so the item begins at 27.
constexpr float outline_latch_x = 18.5F;
constexpr float outline_latch_drop = 1;
constexpr float outline_latch_size = 14;
constexpr float outline_item_left = 27;
constexpr float outline_level_indent = 13;
constexpr float sidebar_level_indent = 12;

// The color well (docs/mac-look-measurements.md section 6,
// colorwell-*.*.2x.png, sRGB): Default and Minimal 48 x 24, a capsule; Default
// with a ring of 3 pt, #E6E6E6 / #343434 (the screenshots are tinted), the
// color inside it a capsule of 42 x 18; Minimal only the color. Expanded 72 x
// 24: the color 47 wide, rounded 5, 1 pt of air, a button of 24 x 24, rounded
// 5, in the button's color, with a color wheel of 16 pt in its middle (the hue
// clockwise from red at the right, white in the middle). The color has an edge
// 1 pt wide 10 % darker. Measured (colorwell-*-{disabled,active}): disabled,
// everything at half opacity; open (Activated, the picker) the ring in the
// check box's accent (BColorWhich::ControlMark, #0077F9 / #067DFF), the
// expanded style's button #DFDFDF / #3A3A3A, the minimal style unchanged; the
// default style focused its ring in the accent, as when open
// (desktop-fokus3-farbfeld.*.png). Not measured (pressed holds the mouse,
// cacheDisplay draws no focus ring): pressed the ring and the button take
// the pressed button's color; the minimal and expanded styles focused an
// edge of 2 pt in the focus ring's color.
constexpr gfx::Size color_well_size{.w = 48, .h = 24};
constexpr gfx::Size expanded_color_well_size{.w = 72, .h = 24};
constexpr float color_well_ring_width = 3;
constexpr Shade color_well_ring{.light = hex(0xE6E6E6), .dark = hex(0x343434)};
constexpr float expanded_gap = 1;
constexpr float expanded_radius = 5;
constexpr float color_wheel_diameter = 16;
constexpr float color_edge = 1;
constexpr float color_edge_darken = 0.1F;
constexpr float color_well_focus_edge = 2;
constexpr float color_well_disabled_opacity = 0.5F;
constexpr Shade color_well_button_open{.light = hex(0xDFDFDF),
                                       .dark = hex(0x3A3A3A)};

// A list marked as a sidebar as macOS's source list
// (docs/mac-look-measurements.md section 6, where the screenshots' tinted and
// Display-P3 values are converted): its whole area #E4E4E4 / #3A3A3A
// (outline-sourcelist.*.2x.png, sRGB); the selected row inset and rounded as in
// a table, with the focus #006FFB / #00A2FF
// (screenshots/listen-fokus-sourcelist.*.png), with another system accent that
// one; without the focus #DADADA / #464646 with the text in the accent
// (#007AFF); the latches darker than an outline view's, #656565 / #C6C6C6.
constexpr Shade sidebar_background{.light = hex(0xE4E4E4),
                                   .dark = hex(0x3A3A3A)};
constexpr Shade sidebar_selection{.light = hex(0x006FFB),
                                  .dark = hex(0x00A2FF)};
constexpr Shade sidebar_unfocused_selection{.light = hex(0xDADADA),
                                            .dark = hex(0x464646)};
constexpr Shade sidebar_disclosure{.light = hex(0x656565),
                                   .dark = hex(0xC6C6C6)};

// The slider's thumb is 20 x 16 (upright 16 x 20) at macOS's font of 13 pt;
// the check box and radio button mark_box_size.
constexpr gfx::Size slider_thumb_size{.w = 20, .h = 16};

// The text field (mac-reference/textfield.*.2x.png): rounded 6 pt, a ring
// of 1 pt (#E8E8E8 / #272727) around the document's color; the text lies
// 4 pt in from the sides and 3 pt from top and bottom (fitted to where macOS
// starts the selection), less where the font's line needs the room: the
// text view lies in the middle, at least the ring away from the edge.
constexpr float text_field_radius = 6;
constexpr Shade text_field_ring{.light = hex(0xE8E8E8), .dark = hex(0x272727)};
constexpr float text_field_side_inset = 4;
constexpr float text_field_inset = 3;
// What BTextView keeps above and below its line inside its rectangle
constexpr float text_view_inset = 1;

// The slider's tick marks (mac-reference/slider-ticks.*.2x.png): squares
// 2 pt across, barely rounded (#BDBDBD inside, a lighter rim; the look takes
// the mean, #C1C1C1 / #525252), 4 pt beside the bar, where Haiku puts its
// lines.
constexpr float tick_size = 2;
constexpr float tick_radius = 0.5F;
constexpr float tick_distance = 4;
constexpr Shade tick_shade{.light = hex(0xC1C1C1), .dark = hex(0x525252)};

// The heights of macOS's controls at its system font of 13 pt (metrics.txt):
// the bezels of the push button and the popup button and the tab bar 24, the
// text field 22 inside a ring of 1 pt. The look scales them with the plain
// font; each kind adds the room for its focus ring (ControlHeight()).
constexpr float mac_font_size = 13;
constexpr float bezel_height = 24;
constexpr float text_field_height = 24;
constexpr float tab_bar_height = 24;

// The frame around a button, for the part of the focus ring outside its
// bezel, at macOS's font of 13 pt (scaled with the plain font)
constexpr float base_button_frame_inset = 3;

// Whether \a kind is a list marked as a sidebar.
bool is_sidebar(ListKind kind) {
  return kind == ListKind::SidebarList || kind == ListKind::SidebarOutline;
}

// The chevron of an outline list in the middle of \a rect, pointing down when
// \a expanded, else right, in \a color.
void draw_chevron(DrawContext& context, gfx::Rect rect, bool expanded,
                  const gfx::Color& color) {
  if (!rect.IsFinite() || rect.IsEmpty()) {
    return;
  }
  const float x = (rect.x0 + rect.x1) / 2;
  const float y = (rect.y0 + rect.y1) / 2;
  const float span = disclosure_half_span;
  const float depth = disclosure_depth / 2;
  const std::array<gfx::Point, 3> chevron =
      expanded ? std::array<gfx::Point, 3>{{{.x = x - span, .y = y - depth},
                                            {.x = x, .y = y + depth},
                                            {.x = x + span, .y = y - depth}}}
               : std::array<gfx::Point, 3>{{{.x = x - depth, .y = y - span},
                                            {.x = x + depth, .y = y},
                                            {.x = x - depth, .y = y + span}}};
  context.canvas.StrokePolyline(chevron, false,
                                {.color = color,
                                 .strokeWidth = disclosure_stroke,
                                 .cap = gfx::Paint::Cap::Round,
                                 .join = gfx::Paint::Join::Round});
}

// The color of \a hue (degrees) at full saturation and value.
gfx::Color hue(float hue) {
  const float h = std::fmod(std::fmod(hue, 360.0F) + 360.0F, 360.0F) / 60.0F;
  const float x = 1 - std::fabs(std::fmod(h, 2.0F) - 1);
  switch (static_cast<int>(h)) {
    case 0:
      return {.r = 1, .g = x, .b = 0, .a = 1};
    case 1:
      return {.r = x, .g = 1, .b = 0, .a = 1};
    case 2:
      return {.r = 0, .g = 1, .b = x, .a = 1};
    case 3:
      return {.r = 0, .g = x, .b = 1, .a = 1};
    case 4:
      return {.r = x, .g = 0, .b = 1, .a = 1};
    default:
      return {.r = 1, .g = 0, .b = x, .a = 1};
  }
}

// The hue macOS's color wheel shows at \a angle (degrees clockwise from the
// right; colorwell-expanded.light.2x.png, every 45 degrees, linear between):
// not spread evenly, yellow and green take less of the circle, blue more.
float wheel_hue(float angle) {
  constexpr std::array<float, 9> wheel_hues{9,   42,  66,  93, 168,
                                            213, 288, 324, 369};
  const float a = std::fmod(std::fmod(angle, 360.0F) + 360.0F, 360.0F) / 45.0F;
  const auto index = std::min(static_cast<std::size_t>(a), std::size_t{7});
  const float t = a - static_cast<float>(index);
  return wheel_hues.at(index) +
         ((wheel_hues.at(index + 1) - wheel_hues.at(index)) * t);
}

// macOS's color wheel in \a circle: the hue clockwise from red at the
// right (wheel_hue()), in 72 wedges, white towards the middle (concentric
// disks of white whose layers make the white fall off linearly to the
// edge). With \a fade, the hues are covered by it before the white (a
// disabled wheel: macOS fades its colors, not its white middle).
void draw_color_wheel(DrawContext& context, const gfx::Rect& circle,
                      const std::optional<gfx::Color>& fade = std::nullopt) {
  constexpr int wedge_count = 72;
  constexpr int ring_count = 16;
  const float cx = (circle.x0 + circle.x1) / 2;
  const float cy = (circle.y0 + circle.y1) / 2;
  const float radius = (circle.x1 - circle.x0) / 2;
  context.canvas.Save();
  context.canvas.ClipRRect(
      {.rect = circle, .radii = gfx::Radii::Uniform(radius)});
  for (int wedge = 0; wedge < wedge_count; wedge++) {
    // a little wider than its share, so that no seam shows
    const float from =
        (static_cast<float>(wedge) - 0.6F) * 360.0F / wedge_count;
    const float to = (static_cast<float>(wedge) + 0.6F) * 360.0F / wedge_count;
    const auto at = [&](float degrees) {
      const float radians = degrees * std::numbers::pi_v<float> / 180.0F;
      // y grows downwards: clockwise on the screen
      return gfx::Point{.x = cx + (1.5F * radius * std::cos(radians)),
                        .y = cy + (1.5F * radius * std::sin(radians))};
    };
    const std::array<gfx::Point, 3> points{
        {{.x = cx, .y = cy}, at(from), at(to)}};
    context.canvas.FillConvexPolygon(
        points, {.color = hue(wheel_hue(static_cast<float>(wedge) * 360.0F /
                                        wedge_count))});
  }
  if (fade.has_value()) {
    context.canvas.FillEllipse(circle, {.color = *fade});
  }
  // band j (from the outside) is white by (j - 0.5) / ring_count towards the
  // middle: each disk adds what the band inside it lacks
  float white = 0;
  for (int ring = ring_count; ring >= 1; ring--) {
    const float wanted = 1 - ((static_cast<float>(ring) - 0.5F) / ring_count);
    const float alpha = white >= 1 ? 0 : 1 - ((1 - wanted) / (1 - white));
    white = wanted;
    const float r = radius * static_cast<float>(ring) / ring_count;
    context.canvas.FillEllipse(
        {.x0 = cx - r, .y0 = cy - r, .x1 = cx + r, .y1 = cy + r},
        {.color = {.r = 1, .g = 1, .b = 1, .a = alpha}});
  }
  context.canvas.Restore();
}

// An accent color pressed: light darker by pressed_accent, dark
// dark_pressed_accent_lighten of the way towards white.
gfx::Color pressed_accent(const gfx::Color& accent, const Palette& palette) {
  if (palette.IsDark()) {
    const auto towards = [](float color) {
      return color + ((1 - color) * dark_pressed_accent_lighten);
    };
    return {.r = towards(accent.r),
            .g = towards(accent.g),
            .b = towards(accent.b),
            .a = accent.a};
  }
  return {.r = accent.r * pressed_accent_factor,
          .g = accent.g * pressed_accent_factor,
          .b = accent.b * pressed_accent_factor,
          .a = accent.a};
}

// An accent color pressed in dark mode: dark_pressed_switch_lighten of the way
// towards white.
gfx::Color lightened_accent(const gfx::Color& accent) {
  const auto towards = [](float color) {
    return color + ((1 - color) * dark_pressed_switch_lighten);
  };
  return {.r = towards(accent.r),
          .g = towards(accent.g),
          .b = towards(accent.b),
          .a = accent.a};
}

// An accent color disabled: at disabled_accent_opacity over the window's
// background of \a palette, opaque.
gfx::Color disabled_accent(const gfx::Color& accent, const Palette& palette) {
  const gfx::Color background = palette.Get(BColorWhich::PanelBackground);
  const auto over = [](float color, float under) {
    return (disabled_accent_opacity * color) +
           ((1 - disabled_accent_opacity) * under);
  };
  return {.r = over(accent.r, background.r),
          .g = over(accent.g, background.g),
          .b = over(accent.b, background.b),
          .a = 1};
}

// The keyboard focus of \a palette, at half opacity.
gfx::Color focus_ring(const Palette& palette) {
  return palette.Get(BColorWhich::KeyboardNavigation)
      .WithAlpha(focus_ring_opacity);
}

// \a rect as a capsule: rounded by half its smaller side.
gfx::RRect capsule_of(const gfx::Rect& rect) {
  const float radius =
      std::max(0.0F, std::min(rect.x1 - rect.x0, rect.y1 - rect.y0) / 2);
  return {.rect = rect, .radii = gfx::Radii::Uniform(radius)};
}

// A band \a thickness thick in the middle of \a rect, across \a orientation.
gfx::Rect band(const gfx::Rect& rect, float thickness,
               BOrientation orientation) {
  if (orientation == BOrientation::Horizontal) {
    const float middle = (rect.y0 + rect.y1) / 2;
    const float half = std::min(thickness, rect.y1 - rect.y0) / 2;
    return {
        .x0 = rect.x0, .y0 = middle - half, .x1 = rect.x1, .y1 = middle + half};
  }
  const float middle = (rect.x0 + rect.x1) / 2;
  const float half = std::min(thickness, rect.x1 - rect.x0) / 2;
  return {
      .x0 = middle - half, .y0 = rect.y0, .x1 = middle + half, .y1 = rect.y1};
}

// The radii of a rounded rectangle whose sides not in \a borders join a
// neighbor: the corners on such a side are square.
gfx::Radii corner_radii(float left_top, float right_top, float left_bottom,
                        float right_bottom, BorderFlags borders) {
  const bool left = borders.Has(Border::Left);
  const bool right = borders.Has(Border::Right);
  const bool top = borders.Has(Border::Top);
  const bool bottom = borders.Has(Border::Bottom);
  return {.tl = left && top ? left_top : 0,
          .tr = right && top ? right_top : 0,
          .br = right && bottom ? right_bottom : 0,
          .bl = left && bottom ? left_bottom : 0};
}

// \a rect shrunk by \a inset on the sides in \a borders.
gfx::Rect inset(const gfx::Rect& rect, float inset, BorderFlags borders) {
  return {.x0 = rect.x0 + (borders.Has(Border::Left) ? inset : 0),
          .y0 = rect.y0 + (borders.Has(Border::Top) ? inset : 0),
          .x1 = rect.x1 - (borders.Has(Border::Right) ? inset : 0),
          .y1 = rect.y1 - (borders.Has(Border::Bottom) ? inset : 0)};
}

// The radii grown by \a inset, for the ring around them
gfx::Radii grown(const gfx::Radii& radii, float inset) {
  const auto grow = [inset](float radius) {
    return radius > 0 ? radius + inset : 0;
  };
  return {.tl = grow(radii.tl),
          .tr = grow(radii.tr),
          .br = grow(radii.br),
          .bl = grow(radii.bl)};
}

// The text color of a label: white on an enabled default button and on the
// selected tab (activated, but not a control: NewGUI specification 18.12),
// otherwise as the caller asks.
const gfx::Color* label_color(ControlStateFlags flags,
                              const gfx::Color* text_color) {
  if (flags.Has(ControlState::Disabled)) {
    return text_color;
  }
  if (flags.Has(ControlState::DefaultButton)) {
    return &default_button_text;
  }
  if (flags.Has(ControlState::Activated) &&
      !flags.Has(ControlState::IsControl)) {
    return &selected_tab_text;
  }
  return text_color;
}

// The segment of tab \a index (\a first to \a last) in \a rect, on the bar
// along \a side: without the pixel BTabView lets a tab share with the next,
// rounded at the ends of the bar.
gfx::RRect tab_segment(gfx::Rect rect, Border side, std::int32_t index,
                       std::int32_t first, std::int32_t last) {
  const bool across = side == Border::Top || side == Border::Bottom;
  if (index != last) {
    if (across) {
      rect.x1 -= 1;
    } else {
      rect.y1 -= 1;
    }
  }
  gfx::Radii radii{.tl = 0, .tr = 0, .br = 0, .bl = 0};
  if (index == first) {
    radii.tl = tab_radius;
    if (across) {
      radii.bl = tab_radius;
    } else {
      radii.tr = tab_radius;
    }
  }
  if (index == last) {
    radii.br = tab_radius;
    if (across) {
      radii.tr = tab_radius;
    } else {
      radii.bl = tab_radius;
    }
  }
  return {.rect = rect, .radii = radii};
}

// The height the text view of a text field needs: BTextView's line
// (ceil(ascent + descent + 1), with the leading) in the plain font and its
// room above and below it.
float text_view_height(const TextSystem& text) {
  const FontHeight height = text.Height(FontRole::Plain);
  return std::ceil(height.ascent + height.descent + height.leading + 1) +
         (2 * text_view_inset);
}

}  // namespace

MacControlLook::MacControlLook() : base_(CreateFlatLook()) {}

LookInfo MacControlLook::Info() const {
  // C2 for the flat look's linear gradients, as long as it draws parts
  // of this look
  return {.id = mac_look_id,
          .displayName = "macOS Liquid Glass",
          .version = 1,
          .required = ConformanceLevel::C2,
          .extendedCaps = {}};
}

BAlignment MacControlLook::DefaultLabelAlignment() const {
  return base_->DefaultLabelAlignment();
}

float MacControlLook::DefaultLabelSpacing(const TextSystem& text) const {
  return base_->DefaultLabelSpacing(text);
}

float MacControlLook::DefaultItemSpacing(const TextSystem& text) const {
  return base_->DefaultItemSpacing(text);
}

void MacControlLook::DrawButtonFrame(DrawContext& context, gfx::Rect& rect,
                                     const gfx::Color& /*base*/,
                                     const gfx::Color& /*background*/,
                                     ControlStateFlags flags,
                                     BorderFlags borders) const {
  draw_button_frame(context, rect,
                    corner_radii(button_radius, button_radius, button_radius,
                                 button_radius, borders),
                    flags, borders);
}

void MacControlLook::DrawButtonFrame(DrawContext& context, gfx::Rect& rect,
                                     float radius, const gfx::Color& /*base*/,
                                     const gfx::Color& /*background*/,
                                     ControlStateFlags flags,
                                     BorderFlags borders) const {
  draw_button_frame(context, rect,
                    corner_radii(radius, radius, radius, radius, borders),
                    flags, borders);
}

void MacControlLook::DrawButtonFrame(
    DrawContext& context, gfx::Rect& rect, float left_top_radius,
    float right_top_radius, float left_bottom_radius, float right_bottom_radius,
    const gfx::Color& /*base*/, const gfx::Color& /*background*/,
    ControlStateFlags flags, BorderFlags borders) const {
  draw_button_frame(
      context, rect,
      corner_radii(left_top_radius, right_top_radius, left_bottom_radius,
                   right_bottom_radius, borders),
      flags, borders);
}

void MacControlLook::DrawButtonBackground(DrawContext& context, gfx::Rect& rect,
                                          const gfx::Color& /*base*/,
                                          ControlStateFlags flags,
                                          BorderFlags borders,
                                          BOrientation /*orientation*/) const {
  draw_button_background(context, rect,
                         corner_radii(button_radius, button_radius,
                                      button_radius, button_radius, borders),
                         flags, borders);
}

void MacControlLook::DrawButtonBackground(DrawContext& context, gfx::Rect& rect,
                                          float radius,
                                          const gfx::Color& /*base*/,
                                          ControlStateFlags flags,
                                          BorderFlags borders,
                                          BOrientation /*orientation*/) const {
  draw_button_background(context, rect,
                         corner_radii(radius, radius, radius, radius, borders),
                         flags, borders);
}

void MacControlLook::DrawButtonBackground(
    DrawContext& context, gfx::Rect& rect, float left_top_radius,
    float right_top_radius, float left_bottom_radius, float right_bottom_radius,
    const gfx::Color& /*base*/, ControlStateFlags flags, BorderFlags borders,
    BOrientation /*orientation*/) const {
  draw_button_background(
      context, rect,
      corner_radii(left_top_radius, right_top_radius, left_bottom_radius,
                   right_bottom_radius, borders),
      flags, borders);
}

void MacControlLook::DrawMenuBarBackground(DrawContext& context,
                                           gfx::Rect& rect,
                                           const gfx::Color& base,
                                           ControlStateFlags flags,
                                           BorderFlags borders) const {
  base_->DrawMenuBarBackground(context, rect, base, flags, borders);
}

void MacControlLook::DrawMenuFieldFrame(DrawContext& context, gfx::Rect& rect,
                                        const gfx::Color& /*base*/,
                                        const gfx::Color& /*background*/,
                                        ControlStateFlags flags,
                                        BorderFlags borders) const {
  draw_button_frame(context, rect,
                    corner_radii(button_radius, button_radius, button_radius,
                                 button_radius, borders),
                    flags, borders);
}

void MacControlLook::DrawMenuFieldFrame(DrawContext& context, gfx::Rect& rect,
                                        float radius,
                                        const gfx::Color& /*base*/,
                                        const gfx::Color& /*background*/,
                                        ControlStateFlags flags,
                                        BorderFlags borders) const {
  draw_button_frame(context, rect,
                    corner_radii(radius, radius, radius, radius, borders),
                    flags, borders);
}

void MacControlLook::DrawMenuFieldFrame(
    DrawContext& context, gfx::Rect& rect, float left_top_radius,
    float right_top_radius, float left_bottom_radius, float right_bottom_radius,
    const gfx::Color& /*base*/, const gfx::Color& /*background*/,
    ControlStateFlags flags, BorderFlags borders) const {
  draw_button_frame(
      context, rect,
      corner_radii(left_top_radius, right_top_radius, left_bottom_radius,
                   right_bottom_radius, borders),
      flags, borders);
}

void MacControlLook::DrawMenuFieldBackground(DrawContext& context,
                                             gfx::Rect& rect,
                                             const gfx::Color& /*base*/,
                                             bool popup_indicator,
                                             ControlStateFlags flags) const {
  draw_menu_field_background(context, rect, gfx::Radii::Uniform(button_radius),
                             popup_indicator, flags);
}

void MacControlLook::DrawMenuFieldBackground(DrawContext& context,
                                             gfx::Rect& rect, float radius,
                                             const gfx::Color& /*base*/,
                                             bool popup_indicator,
                                             ControlStateFlags flags) const {
  draw_menu_field_background(context, rect, gfx::Radii::Uniform(radius),
                             popup_indicator, flags);
}

void MacControlLook::DrawMenuFieldBackground(
    DrawContext& context, gfx::Rect& rect, float left_top_radius,
    float right_top_radius, float left_bottom_radius, float right_bottom_radius,
    const gfx::Color& /*base*/, bool popup_indicator,
    ControlStateFlags flags) const {
  draw_menu_field_background(context, rect,
                             {.tl = left_top_radius,
                              .tr = right_top_radius,
                              .br = right_bottom_radius,
                              .bl = left_bottom_radius},
                             popup_indicator, flags);
}

void MacControlLook::DrawMenuFieldBackground(DrawContext& context,
                                             gfx::Rect& rect,
                                             const gfx::Color& /*base*/,
                                             ControlStateFlags flags,
                                             BorderFlags borders) const {
  draw_menu_field_background(
      context, rect,
      corner_radii(button_radius, button_radius, button_radius, button_radius,
                   borders),
      false, flags);
}

void MacControlLook::DrawMenuBackground(DrawContext& context, gfx::Rect& rect,
                                        const gfx::Color& /*base*/,
                                        ControlStateFlags /*flags*/,
                                        BorderFlags /*borders*/) const {
  // the material, rounded, inside its edge; its corners are the popup's
  // (MenuCornerRadius()), what lies inside starts 1 pt in
  if (rect.IsEmpty()) {
    return;
  }
  const Palette& palette = context.palette;
  const gfx::RRect outer{.rect = rect,
                         .radii = gfx::Radii::Uniform(menu_radius)};
  const gfx::Rect inside = rect.InsetByCopy(line_width, line_width);
  const auto ring = [&rect](float in) {
    return gfx::RRect{.rect = rect.InsetByCopy(in, in),
                      .radii = gfx::Radii::Uniform(menu_radius - in)};
  };
  const gfx::RRect middle = ring(menu_edge_line);
  const float highlight =
      menu_edge_line +
      (palette.IsDark() ? dark_menu_highlight_width : menu_highlight_width);
  const gfx::RRect edge = ring(highlight);
  // over a material (18.20) only its tint; a menu too small for its edge
  // without it
  const bool edged = !edge.rect.IsEmpty();
  const gfx::Color fill = context.materials
                              ? menu_material_tint.for_palette(palette)
                              : palette.Get(BColorWhich::MenuBackground);
  if (fill.a > 0) {
    context.canvas.FillRRect(edged ? middle : outer, {.color = fill});
  }
  // inside the line, which lies over what is behind the menu, as macOS's;
  // the highlight inside it
  if (edged) {
    context.canvas.FillRing(outer, middle,
                            {.color = menu_edge.for_palette(palette)});
    context.canvas.FillRing(middle, edge,
                            {.color = menu_highlight.for_palette(palette)});
  }
  rect = inside;
}

Insets MacControlLook::MarkFocusInsets(const TextSystem& text) const {
  // the focus ring's 3 pt outside the box at macOS's 13 pt, rounded up
  const float room = std::ceil(mark_focus_outside *
                               text.FontSize(FontRole::Plain) / mac_font_size);
  return {.left = room, .top = room, .right = room, .bottom = room};
}

std::optional<gfx::Color> MacControlLook::MaterialTint(
    Material material, const Palette& palette) const {
  // macOS's menus are its material (NewGUI specification 18.20)
  if (material == Material::Menu) {
    return menu_material_tint.for_palette(palette);
  }
  return std::nullopt;
}

void MacControlLook::DrawMenuItemBackground(DrawContext& context,
                                            gfx::Rect& rect,
                                            const gfx::Color& /*base*/,
                                            ControlStateFlags flags,
                                            BorderFlags /*borders*/) const {
  // the selected row: rounded, 5 pt in from the menu's sides
  if (!flags.Has(ControlState::Activated)) {
    return;
  }
  const gfx::Rect row{.x0 = rect.x0 + menu_selection_inset,
                      .y0 = rect.y0,
                      .x1 = rect.x1 - menu_selection_inset,
                      .y1 = rect.y1};
  if (row.IsEmpty()) {
    return;
  }
  context.canvas.FillRRect(
      {.rect = row, .radii = gfx::Radii::Uniform(menu_selection_radius)},
      {.color = context.palette.Get(BColorWhich::MenuSelectedBackground)});
}

void MacControlLook::DrawStatusBar(DrawContext& context, gfx::Rect& rect,
                                   const gfx::Color& /*base*/,
                                   const gfx::Color& bar_color,
                                   float progress_position) const {
  const Palette& palette = context.palette;
  gfx::Canvas& canvas = context.canvas;
  const gfx::Rect track = band(rect, progress_height, BOrientation::Horizontal);
  if (track.IsEmpty()) {
    return;
  }
  const gfx::RRect outer = capsule_of(track);
  const gfx::Rect inner = track.InsetByCopy(progress_edge, progress_edge);
  canvas.FillRRect(outer, {.color = progress_track_edge.for_palette(palette)});
  if (!inner.IsEmpty()) {
    canvas.FillRRect(capsule_of(inner),
                     {.color = progress_track.for_palette(palette)});
  }

  // the fill: a capsule from the left to the position, at least round,
  // inside the track
  const float end = std::min(progress_position, track.x1);
  if (end > track.x0) {
    const float height = track.y1 - track.y0;
    canvas.Save();
    canvas.ClipRect(track);
    canvas.FillRRect(capsule_of({.x0 = track.x0,
                                 .y0 = track.y0,
                                 .x1 = std::max(end, track.x0 + height),
                                 .y1 = track.y1}),
                     {.color = bar_color});
    canvas.Restore();
  }
}

void MacControlLook::DrawCheckBox(DrawContext& context, gfx::Rect& rect,
                                  const gfx::Color& /*base*/,
                                  ControlStateFlags flags) const {
  const gfx::Rect box = draw_mark_box(context, rect, check_box_radius, flags);
  if (box.IsEmpty()) {
    rect = box;
    return;
  }
  const float unit = (box.x1 - box.x0) / mark_box_size;
  const gfx::Color mark =
      flags.Has(ControlState::Disabled) ? mark_disabled : mark_color;
  const auto at = [&box, unit](gfx::Point point) {
    return gfx::Point{.x = box.x0 + (point.x * unit),
                      .y = box.y0 + (point.y * unit)};
  };
  if (flags.Has(ControlState::PartiallyActivated)) {
    const gfx::Point from = at({.x = mixed_mark.x0, .y = mixed_mark.y0});
    const gfx::Point to = at({.x = mixed_mark.x1, .y = mixed_mark.y1});
    context.canvas.FillRRect(
        {.rect = {.x0 = from.x, .y0 = from.y, .x1 = to.x, .y1 = to.y},
         .radii = gfx::Radii::Uniform(unit)},
        {.color = mark});
  } else if (flags.Has(ControlState::Activated)) {
    const auto points = std::to_array<gfx::Point>(
        {at(check_mark[0]), at(check_mark[1]), at(check_mark[2])});
    context.canvas.StrokePolyline(points, false,
                                  {.color = mark,
                                   .strokeWidth = check_mark_width * unit,
                                   .cap = gfx::Paint::Cap::Round,
                                   .join = gfx::Paint::Join::Round});
  }
  rect = box;
}

void MacControlLook::DrawRadioButton(DrawContext& context, gfx::Rect& rect,
                                     const gfx::Color& /*base*/,
                                     ControlStateFlags flags) const {
  const gfx::Rect box = draw_mark_box(context, rect, mark_box_size / 2, flags);
  if (box.IsEmpty()) {
    rect = box;
    return;
  }
  if (flags.HasAny(ControlState::Activated |
                   ControlState::PartiallyActivated)) {
    const float dot = radio_dot * (box.x1 - box.x0) / mark_box_size;
    const float x = (box.x0 + box.x1) / 2;
    const float y = (box.y0 + box.y1) / 2;
    context.canvas.FillEllipse(
        {.x0 = x - (dot / 2),
         .y0 = y - (dot / 2),
         .x1 = x + (dot / 2),
         .y1 = y + (dot / 2)},
        {.color =
             flags.Has(ControlState::Disabled) ? mark_disabled : mark_color});
  }
  rect = box;
}

void MacControlLook::DrawScrollBarBackground(DrawContext& context,
                                             gfx::Rect& rect1, gfx::Rect& rect2,
                                             const gfx::Color& base,
                                             ControlStateFlags flags,
                                             BOrientation orientation) const {
  // the slot runs under the thumb, from the first part to the second
  gfx::Rect slot{.x0 = std::min(rect1.x0, rect2.x0),
                 .y0 = std::min(rect1.y0, rect2.y0),
                 .x1 = std::max(rect1.x1, rect2.x1),
                 .y1 = std::max(rect1.y1, rect2.y1)};
  DrawScrollBarBackground(context, slot, base, flags, orientation);
}

void MacControlLook::DrawScrollBarBackground(DrawContext& context,
                                             gfx::Rect& rect,
                                             const gfx::Color& /*base*/,
                                             ControlStateFlags /*flags*/,
                                             BOrientation orientation) const {
  // \a rect is the bar inside BScrollBar's border of 1: the slot is 2 in
  // from its sides and ends
  const bool horizontal = orientation == BOrientation::Horizontal;
  const float across0 = (horizontal ? rect.y0 : rect.x0) + 2;
  const float across1 = across0 + scroll_slot_thickness;
  const float along0 = (horizontal ? rect.x0 : rect.y0) + 2;
  const float along1 = (horizontal ? rect.x1 : rect.y1) - 2;
  if (rect.IsEmpty() || !(along0 < along1)) {
    return;
  }
  const auto band = [horizontal, along0, along1](float from, float to) {
    return horizontal
               ? gfx::Rect{.x0 = along0, .y0 = from, .x1 = along1, .y1 = to}
               : gfx::Rect{.x0 = from, .y0 = along0, .x1 = to, .y1 = along1};
  };
  const Palette& palette = context.palette;
  gfx::Canvas& canvas = context.canvas;
  const Shade& first = horizontal ? scroll_slot_edge : scroll_slot_dark_edge;
  const Shade& second = horizontal ? scroll_slot_dark_edge : scroll_slot_edge;
  canvas.FillRect(band(across0, across0 + line_width),
                  {.color = first.for_palette(palette)});
  canvas.FillRect(band(across0 + line_width, across1 - line_width),
                  {.color = scroll_slot.for_palette(palette)});
  canvas.FillRect(band(across1 - line_width, across1),
                  {.color = second.for_palette(palette)});
}

void MacControlLook::DrawScrollViewFrame(
    DrawContext& context, gfx::Rect& rect,
    gfx::Rect /*vertical_scroll_bar_frame*/,
    gfx::Rect /*horizontalScrollBarFrame*/, const gfx::Color& /*base*/,
    BBorderStyle border_style, ControlStateFlags /*flags*/,
    BorderFlags borders) const {
  // A line of 1 pt around the scroll view (#E5E5E5 / #353535 measured, the
  // controls' border color within 1), plain or fancy alike
  if (border_style == BBorderStyle::None) {
    return;
  }
  draw_lines(context, rect, borders);
}

void MacControlLook::DrawArrowShape(DrawContext& context, gfx::Rect& rect,
                                    const gfx::Color& base,
                                    ArrowDirection direction,
                                    ControlStateFlags flags, float tint) const {
  base_->DrawArrowShape(context, rect, base, direction, flags, tint);
}

gfx::Color MacControlLook::SliderBarColor(const Palette& palette,
                                          const gfx::Color& /*base*/) const {
  return slider_track.for_palette(palette);
}

void MacControlLook::DrawSliderBar(DrawContext& context, gfx::Rect rect,
                                   const gfx::Color& /*base*/,
                                   gfx::Color left_fill_color,
                                   gfx::Color right_fill_color,
                                   float slider_scale, ControlStateFlags flags,
                                   BOrientation orientation) const {
  // BSlider asks for a fill only with UseFillColor(); macOS always fills
  // the part before the thumb, in the accent
  if (left_fill_color == right_fill_color) {
    left_fill_color = context.palette.Get(BColorWhich::ControlMark);
  }
  if (flags.Has(ControlState::Disabled)) {
    left_fill_color = disabled_accent(left_fill_color, context.palette);
  }
  gfx::Canvas& canvas = context.canvas;
  const gfx::RRect bar = capsule_of(rect);
  if (rect.IsEmpty()) {
    return;
  }
  canvas.FillRRect(bar, {.color = right_fill_color});

  // before the thumb: left of it, or below it in a vertical slider
  const float scale = std::clamp(slider_scale, 0.0F, 1.0F);
  canvas.Save();
  if (orientation == BOrientation::Horizontal) {
    canvas.ClipRect({.x0 = rect.x0,
                     .y0 = rect.y0,
                     .x1 = rect.x0 + ((rect.x1 - rect.x0) * scale),
                     .y1 = rect.y1});
  } else {
    canvas.ClipRect({.x0 = rect.x0,
                     .y0 = rect.y1 - ((rect.y1 - rect.y0) * scale),
                     .x1 = rect.x1,
                     .y1 = rect.y1});
  }
  canvas.FillRRect(bar, {.color = left_fill_color});
  canvas.Restore();
}

void MacControlLook::DrawSliderBar(DrawContext& context, gfx::Rect rect,
                                   const gfx::Color& /*base*/,
                                   gfx::Color fill_color,
                                   ControlStateFlags /*flags*/,
                                   BOrientation /*orientation*/) const {
  if (!rect.IsEmpty()) {
    context.canvas.FillRRect(capsule_of(rect), {.color = fill_color});
  }
}

void MacControlLook::DrawSliderThumb(DrawContext& context, gfx::Rect& rect,
                                     const gfx::Color& /*base*/,
                                     ControlStateFlags flags,
                                     BOrientation /*orientation*/) const {
  if (rect.IsEmpty()) {
    return;
  }
  const Palette& palette = context.palette;
  gfx::Canvas& canvas = context.canvas;
  const gfx::RRect thumb = capsule_of(rect);
  if (palette.IsDark()) {
    canvas.FillRRect(capsule_of({.x0 = rect.x0,
                                 .y0 = rect.y0 + 1,
                                 .x1 = rect.x1,
                                 .y1 = rect.y1 + 1}),
                     {.color = dark_thumb_edge});
  } else {
    for (const ShadowRing& ring : thumb_shadow) {
      const gfx::Rect grown = rect.InsetByCopy(-ring.width, -ring.width);
      canvas.FillRing(capsule_of(grown), thumb,
                      {.color = hex(0x000000, ring.opacity)});
    }
  }
  // disabled (not measured): half way to the window's background, opaque,
  // so that the bar does not show through
  gfx::Color color = slider_thumb.for_palette(palette);
  if (flags.Has(ControlState::Disabled)) {
    const gfx::Color background = palette.Get(BColorWhich::PanelBackground);
    color = {.r = (color.r + background.r) / 2,
             .g = (color.g + background.g) / 2,
             .b = (color.b + background.b) / 2,
             .a = 1};
  }
  canvas.FillRRect(thumb, {.color = color});
  // focused, the focus ring around it, 3.5 pt outside it
  // (desktop-fokus3-slider.*.png)
  if (flags.Has(ControlState::Focused) && !flags.Has(ControlState::Disabled)) {
    const float out = slider_focus_outside;
    canvas.FillRing({.rect = thumb.rect.InsetByCopy(-out, -out),
                     .radii = grown(thumb.radii, out)},
                    thumb, {.color = focus_ring(palette)});
  }
}

void MacControlLook::DrawSliderTriangle(DrawContext& context, gfx::Rect& rect,
                                        const gfx::Color& base,
                                        ControlStateFlags flags,
                                        BOrientation orientation) const {
  // macOS has one thumb; Haiku's triangle is drawn as it, in the frame the
  // slider gives
  DrawSliderThumb(context, rect, base, flags, orientation);
}

void MacControlLook::DrawSliderTriangle(DrawContext& context, gfx::Rect& rect,
                                        const gfx::Color& base,
                                        const gfx::Color& /*fill*/,
                                        ControlStateFlags flags,
                                        BOrientation orientation) const {
  DrawSliderThumb(context, rect, base, flags, orientation);
}

void MacControlLook::DrawSliderHashMarks(DrawContext& context, gfx::Rect& rect,
                                         const gfx::Color& /*base*/,
                                         std::int32_t count,
                                         BHashMarkLocation location,
                                         ControlStateFlags flags,
                                         BOrientation orientation) const {
  // Dots where Haiku draws its lines: \a rect is the bar with 6 on either
  // side; spaced as Haiku spaces them, at least the two ends, at most as
  // many as fit side by side (a dot's width apart): more could not be told
  // apart, and a count from the application (BSlider::SetHashMarkCount())
  // is unbounded
  const bool horizontal = orientation == BOrientation::Horizontal;
  const float start = (horizontal ? rect.x0 : rect.y0) + 2;
  const float length = (horizontal ? rect.x1 - rect.x0 : rect.y1 - rect.y0) - 3;
  if (!(length > 0) || !std::isfinite(length)) {
    return;
  }
  const float fit = std::floor(length / tick_size) + 1;
  const std::int32_t most =
      fit < static_cast<float>(std::numeric_limits<std::int32_t>::max())
          ? std::max(static_cast<std::int32_t>(fit), std::int32_t{2})
          : std::numeric_limits<std::int32_t>::max();
  const std::int32_t marks = std::clamp(count, std::int32_t{2}, most);
  const float step = length / static_cast<float>(marks - 1);
  gfx::Color color = tick_shade.for_palette(context.palette);
  if (flags.Has(ControlState::Disabled)) {
    color = color.WithAlpha(0.5F);
  }
  const float half = tick_size / 2;
  const auto dots = [&](float across) {
    for (std::int32_t i = 0; i < marks; i++) {
      const float along = start + (static_cast<float>(i) * step);
      const gfx::Point center = horizontal
                                    ? gfx::Point{.x = along, .y = across}
                                    : gfx::Point{.x = across, .y = along};
      context.canvas.FillRRect({.rect = {.x0 = center.x - half,
                                         .y0 = center.y - half,
                                         .x1 = center.x + half,
                                         .y1 = center.y + half},
                                .radii = gfx::Radii::Uniform(tick_radius)},
                               {.color = color});
    }
  };
  const float before = (horizontal ? rect.y0 : rect.x0) + 6 - tick_distance;
  const float after = (horizontal ? rect.y1 : rect.x1) - 6 + tick_distance;
  if ((static_cast<std::uint32_t>(location) &
       static_cast<std::uint32_t>(BHashMarkLocation::TopOrLeft)) != 0) {
    dots(before);
  }
  if ((static_cast<std::uint32_t>(location) &
       static_cast<std::uint32_t>(BHashMarkLocation::BottomOrRight)) != 0) {
    dots(after);
  }
}

void MacControlLook::DrawActiveTab(
    DrawContext& context, gfx::Rect& rect, const gfx::Color& /*base*/,
    ControlStateFlags flags, BorderFlags /*borders*/, Border side,
    std::int32_t index, std::int32_t /*selected*/, std::int32_t first,
    std::int32_t last) const {
  // the track goes on under the selected segment, which is rounded all
  // round
  const gfx::RRect segment = tab_segment(rect, side, index, first, last);
  if (segment.rect.IsEmpty()) {
    return;
  }
  const Palette& palette = context.palette;
  context.canvas.FillRRect(segment, {.color = tab_track.for_palette(palette)});
  gfx::Color accent = palette.Get(BColorWhich::ControlMark);
  if (flags.Has(ControlState::Disabled)) {
    accent = disabled_accent(accent, palette);
  }
  context.canvas.FillRRect(
      {.rect = segment.rect, .radii = gfx::Radii::Uniform(tab_radius)},
      {.color = accent});
}

void MacControlLook::DrawInactiveTab(
    DrawContext& context, gfx::Rect& rect, const gfx::Color& /*base*/,
    ControlStateFlags /*flags*/, BorderFlags /*borders*/, Border side,
    std::int32_t index, std::int32_t /*selected*/, std::int32_t first,
    std::int32_t last) const {
  const gfx::RRect segment = tab_segment(rect, side, index, first, last);
  if (segment.rect.IsEmpty()) {
    return;
  }
  context.canvas.FillRRect(segment,
                           {.color = tab_track.for_palette(context.palette)});
}

void MacControlLook::DrawSplitter(DrawContext& context, gfx::Rect& rect,
                                  const gfx::Color& base,
                                  BOrientation orientation,
                                  ControlStateFlags /*flags*/,
                                  BorderFlags /*borders*/) const {
  // macOS's thin divider (NSSplitView): the background and a line of 1 pt
  // in the middle, across the split view's orientation, in the color of
  // the look's other lines; pressed alike. The flat look's light edges
  // became white on a dark background.
  if (rect.IsEmpty()) {
    return;
  }
  gfx::Canvas& canvas = context.canvas;
  canvas.FillRect(rect, {.color = base});
  const gfx::Paint line{.color =
                            context.palette.Get(BColorWhich::ControlBorder)};
  if (orientation == BOrientation::Horizontal) {
    const float x = std::floor((rect.x0 + rect.x1 - line_width) / 2);
    canvas.FillRect(
        {.x0 = x, .y0 = rect.y0, .x1 = x + line_width, .y1 = rect.y1}, line);
  } else {
    const float y = std::floor((rect.y0 + rect.y1 - line_width) / 2);
    canvas.FillRect(
        {.x0 = rect.x0, .y0 = y, .x1 = rect.x1, .y1 = y + line_width}, line);
  }
}

void MacControlLook::DrawBorder(DrawContext& context, gfx::Rect& rect,
                                const gfx::Color& /*base*/,
                                BBorderStyle border_style,
                                ControlStateFlags /*flags*/,
                                BorderFlags borders) const {
  // Plain and fancy alike: macOS has one kind of line (BSeparatorView,
  // the menu bar's bottom, a plain tab view)
  if (border_style == BBorderStyle::None) {
    return;
  }
  draw_lines(context, rect, borders);
}

void MacControlLook::DrawRaisedBorder(DrawContext& context, gfx::Rect& rect,
                                      const gfx::Color& base,
                                      ControlStateFlags flags,
                                      BorderFlags borders) const {
  base_->DrawRaisedBorder(context, rect, base, flags, borders);
}

void MacControlLook::DrawGroupFrame(DrawContext& context, gfx::Rect& rect,
                                    const gfx::Color& /*base*/,
                                    BorderFlags borders) const {
  // A box as a separator has one border (BBox: the top of a horizontal
  // one, the left of a vertical one): a line.
  if (borders == BorderFlags(Border::Top) ||
      borders == BorderFlags(Border::Left)) {
    draw_lines(context, rect, borders);
    return;
  }

  // A box, or the content of a tab view, whichever sides it has: the
  // surface, rounded at every corner. It has no frame, so the rectangle
  // stays (L6).
  if (rect.IsEmpty()) {
    return;
  }
  context.canvas.FillRRect(
      {.rect = rect, .radii = gfx::Radii::Uniform(group_radius)},
      {.color = group_surface.for_palette(context.palette)});
}

void MacControlLook::DrawTextControlBorder(DrawContext& context,
                                           gfx::Rect& rect,
                                           const gfx::Color& /*base*/,
                                           ControlStateFlags flags,
                                           BorderFlags /*borders*/) const {
  if (rect.IsEmpty()) {
    return;
  }
  // the field 2 pt in from the rectangle, which holds the focus ring
  // outside it: its ring, the document's color inside; with the keyboard
  // focus the focus ring over its edge and the room around it
  const Palette& palette = context.palette;
  gfx::Canvas& canvas = context.canvas;
  const bool focused =
      flags.Has(ControlState::Focused) && !flags.Has(ControlState::Disabled);
  const auto shape = [&rect](float in) {
    return gfx::RRect{
        .rect = rect.InsetByCopy(in, in),
        .radii = gfx::Radii::Uniform(
            std::max(0.0F, text_field_radius + text_field_focus_outside - in))};
  };
  const gfx::RRect field = shape(text_field_focus_outside);
  const gfx::RRect inner = shape(text_field_focus_outside + line_width);
  const gfx::RRect focus =
      shape(text_field_focus_outside + text_field_focus_inside);
  if (!focus.rect.IsEmpty()) {
    canvas.FillRing(field, inner,
                    {.color = text_field_ring.for_palette(palette)});
    canvas.FillRRect(inner,
                     {.color = palette.Get(BColorWhich::DocumentBackground)});
    if (focused) {
      canvas.FillRing(shape(0), focus, {.color = focus_ring(palette)});
    }
  }
  rect = inner.rect;
}

void MacControlLook::DrawLabel(DrawContext& context, std::string_view label,
                               gfx::Rect rect, const gfx::Color& base,
                               ControlStateFlags flags,
                               const gfx::Color* text_color) const {
  base_->DrawLabel(context, label, rect, base, flags,
                   label_color(flags, text_color));
}

void MacControlLook::DrawLabel(DrawContext& context, std::string_view label,
                               gfx::Rect rect, const gfx::Color& base,
                               ControlStateFlags flags,
                               const BAlignment& alignment,
                               const gfx::Color* text_color) const {
  base_->DrawLabel(context, label, rect, base, flags, alignment,
                   label_color(flags, text_color));
}

void MacControlLook::DrawLabel(DrawContext& context, std::string_view label,
                               const gfx::Color& base, ControlStateFlags flags,
                               const gfx::Point& where,
                               const gfx::Color* text_color) const {
  base_->DrawLabel(context, label, base, flags, where,
                   label_color(flags, text_color));
}

void MacControlLook::DrawLabel(DrawContext& context, std::string_view label,
                               gfx::ImageHandle icon, gfx::Rect rect,
                               const gfx::Color& base, ControlStateFlags flags,
                               const BAlignment& alignment,
                               const gfx::Color* text_color) const {
  base_->DrawLabel(context, label, icon, rect, base, flags, alignment,
                   label_color(flags, text_color));
}

Insets MacControlLook::FrameInsets(const TextSystem& text, FrameType frame_type,
                                   ControlStateFlags flags) const {
  // A default button is as large as any other: the accent color marks it,
  // not a wider frame as in Haiku's looks.
  if (frame_type == FrameType::Button) {
    const float inset = button_frame_inset(text);
    return {.left = inset, .top = inset, .right = inset, .bottom = inset};
  }
  // A box spaces its content by these from the surface (18.11).
  if (frame_type == FrameType::Group) {
    return {.left = group_inset,
            .top = group_inset,
            .right = group_inset,
            .bottom = group_inset};
  }
  return base_->FrameInsets(text, frame_type, flags);
}

Insets MacControlLook::BackgroundInsets(const TextSystem& text,
                                        BackgroundType background_type,
                                        ControlStateFlags flags) const {
  return base_->BackgroundInsets(text, background_type, flags);
}

void MacControlLook::DrawButtonWithPopUpBackground(
    DrawContext& context, gfx::Rect& rect, const gfx::Color& /*base*/,
    ControlStateFlags flags, BorderFlags borders,
    BOrientation /*orientation*/) const {
  draw_pull_down_background(context, rect, gfx::Radii::Uniform(button_radius),
                            flags, borders);
}

void MacControlLook::DrawButtonWithPopUpBackground(
    DrawContext& context, gfx::Rect& rect, float /*radius*/,
    const gfx::Color& /*base*/, ControlStateFlags flags, BorderFlags borders,
    BOrientation /*orientation*/) const {
  draw_pull_down_background(context, rect, gfx::Radii::Uniform(button_radius),
                            flags, borders);
}

void MacControlLook::DrawButtonWithPopUpBackground(
    DrawContext& context, gfx::Rect& rect, float left_top_radius,
    float right_top_radius, float left_bottom_radius, float right_bottom_radius,
    const gfx::Color& /*base*/, ControlStateFlags flags, BorderFlags borders,
    BOrientation /*orientation*/) const {
  // as the push button's radii: square where the caller joins buttons
  const auto radius = [](float given) {
    return given > 0 ? button_radius : 0.0F;
  };
  draw_pull_down_background(context, rect,
                            {.tl = radius(left_top_radius),
                             .tr = radius(right_top_radius),
                             .br = radius(right_bottom_radius),
                             .bl = radius(left_bottom_radius)},
                            flags, borders);
}

void MacControlLook::DrawTabFrame(DrawContext& /*context*/, gfx::Rect& /*rect*/,
                                  const gfx::Color& /*base*/,
                                  ControlStateFlags /*flags*/,
                                  BorderFlags /*borders*/,
                                  BBorderStyle /*border_style*/,
                                  Border /*side*/) const {
  // The strip behind the tabs stays empty: the tabs are the segmented
  // control, over the content's surface (TabBar()).
}

void MacControlLook::DrawScrollBarButton(
    DrawContext& context, gfx::Rect rect, const gfx::Color& base,
    const gfx::Color& text, ControlStateFlags flags, ArrowDirection direction,
    BOrientation orientation, bool down) const {
  base_->DrawScrollBarButton(context, rect, base, text, flags, direction,
                             orientation, down);
}

void MacControlLook::DrawScrollBarThumb(DrawContext& context, gfx::Rect& rect,
                                        const gfx::Color& /*base*/,
                                        ControlStateFlags flags,
                                        BOrientation orientation,
                                        KnobStyle /*knob_style*/) const {
  // Nothing to scroll: an empty slot. \a rect lies inside BScrollBar's
  // border of 1, as the slot's: the thumb 1 from the slot's lighter edge
  // and 3 in from either end, so that it starts 1 into the slot.
  if (flags.Has(ControlState::Disabled)) {
    return;
  }
  const bool horizontal = orientation == BOrientation::Horizontal;
  const float across0 = horizontal ? rect.y0 + 3 : rect.x0 + 4;
  const float across1 = across0 + scroll_thumb_thickness;
  const float along0 = (horizontal ? rect.x0 : rect.y0) + 3;
  const float along1 = (horizontal ? rect.x1 : rect.y1) - 3;
  if (rect.IsEmpty() || !(along0 < along1)) {
    return;
  }
  const gfx::Rect thumb =
      horizontal
          ? gfx::Rect{.x0 = along0, .y0 = across0, .x1 = along1, .y1 = across1}
          : gfx::Rect{.x0 = across0, .y0 = along0, .x1 = across1, .y1 = along1};
  if (context.palette.IsDark()) {
    context.canvas.FillRRect(
        capsule_of(thumb.InsetByCopy(-line_width, -line_width)),
        {.color = dark_scroll_thumb_rim});
  }
  context.canvas.FillRRect(
      capsule_of(thumb), {.color = scroll_thumb.for_palette(context.palette)});
}

void MacControlLook::DrawScrollBarBorder(DrawContext& /*context*/,
                                         gfx::Rect /*rect*/,
                                         const gfx::Color& /*base*/,
                                         ControlStateFlags /*flags*/,
                                         BOrientation /*orientation*/) const {
  // macOS's scroll bar has no border; the slot lies on the window's color.
}

float MacControlLook::ScrollBarWidth(const TextSystem& /*text*/,
                                     BOrientation /*orientation*/) const {
  // Haiku's measure, one less than the pixel count
  return scroll_bar_width - 1;
}

ControlStateFlags MacControlLook::Flags(const BControl& control) const {
  return base_->Flags(control);
}

void MacControlLook::draw_button_frame(DrawContext& context, gfx::Rect& rect,
                                       const gfx::Radii& radii,
                                       ControlStateFlags flags,
                                       BorderFlags borders) {
  // No outline (docs/mac-look-measurements.md section 2): the frame holds only
  // the focus ring.
  const gfx::Rect inner =
      inset(rect, button_frame_inset(context.text), borders);
  if (flags.Has(ControlState::Focused) && !flags.Has(ControlState::Disabled) &&
      !inner.IsEmpty()) {
    const float inset = button_frame_inset(context.text);
    context.canvas.FillRing({.rect = rect, .radii = grown(radii, inset)},
                            {.rect = inner, .radii = radii},
                            {.color = focus_ring(context.palette)});
  }
  rect = inner;
}

namespace {

// The bezel of a button in \a rect: a flat button (a toolbar's) shows only
// under the mouse or while it is pressed or on, as a capsule (around an icon
// a circle) darkening or lightening what lies below (desktop-toolbar*.png);
// any other button is filled with the color of its state.
void fill_bezel(DrawContext& context, const gfx::Rect& rect,
                const gfx::Radii& radii, ControlStateFlags flags,
                bool pressed) {
  const Palette& palette = context.palette;
  if (flags.Has(ControlState::Flat)) {
    const bool hover =
        flags.Has(ControlState::Hover) && !flags.Has(ControlState::Disabled);
    if (pressed || hover) {
      const Shade& tint = pressed ? flat_button_pressed : flat_button_hover;
      context.canvas.FillRRect(capsule_of(rect),
                               {.color = tint.for_palette(palette)});
    }
    return;
  }
  const gfx::Color accent = palette.Get(BColorWhich::ControlHighlight);
  gfx::Color color = button_shade.for_palette(palette);
  if (flags.Has(ControlState::Disabled)) {
    color = button_disabled.for_palette(palette);
  } else if (flags.Has(ControlState::DefaultButton)) {
    color = pressed ? pressed_accent(accent, palette) : accent;
  } else if (pressed) {
    color = button_pressed.for_palette(palette);
  }
  context.canvas.FillRRect({.rect = rect, .radii = radii}, {.color = color});
}

// The focus ring's part over the bezel in \a rect (the frame drew the rest).
void draw_bezel_focus(DrawContext& context, const gfx::Rect& rect,
                      const gfx::Radii& radii) {
  const float in = button_focus_inside;
  const gfx::Rect inner = rect.InsetByCopy(in, in);
  if (inner.IsEmpty()) {
    return;
  }
  const auto less = [in](float radius) { return std::max(0.0F, radius - in); };
  context.canvas.FillRing({.rect = rect, .radii = radii},
                          {.rect = inner,
                           .radii = {.tl = less(radii.tl),
                                     .tr = less(radii.tr),
                                     .br = less(radii.br),
                                     .bl = less(radii.bl)}},
                          {.color = focus_ring(context.palette)});
}

}  // namespace

void MacControlLook::draw_button_background(DrawContext& context,
                                            gfx::Rect& rect,
                                            const gfx::Radii& radii,
                                            ControlStateFlags flags,
                                            BorderFlags borders) const {
  const bool pressed =
      flags.HasAny(ControlState::Clicked | ControlState::Activated |
                   ControlState::PartiallyActivated);
  // an empty or non-finite rectangle draws nothing, but still gives the
  // label's room
  if (!rect.IsEmpty()) {
    fill_bezel(context, rect, radii, flags, pressed);
    if (flags.Has(ControlState::Focused) &&
        !flags.Has(ControlState::Disabled)) {
      draw_bezel_focus(context, rect, radii);
    }
  }

  // The label's room, as in the flat look (BackgroundInsets())
  const Insets insets =
      BackgroundInsets(context.text, BackgroundType::Button, flags);
  rect.x0 += borders.Has(Border::Left) ? insets.left : 0;
  rect.y0 += borders.Has(Border::Top) ? insets.top : 0;
  rect.x1 -= borders.Has(Border::Right) ? insets.right : 0;
  rect.y1 -= borders.Has(Border::Bottom) ? insets.bottom : 0;
}

// The box of a check box or radio button: the largest square in the middle
// of \a rect, rounded by \a radius_per16 at 16 pt, filled with the color of
// its state; with the keyboard focus, the focus ring 3 pt outside it (in the
// room MarkFocusInsets() keeps) and 0.5 pt over it, at 16 pt, as at a button
// (desktop-fokus3-checkbox.*.png, -radio). Gives the square.
gfx::Rect MacControlLook::draw_mark_box(DrawContext& context,
                                        const gfx::Rect& rect,
                                        float radius_per16,
                                        ControlStateFlags flags) {
  const float size =
      std::max(0.0F, std::min(rect.x1 - rect.x0, rect.y1 - rect.y0));
  const float x0 = rect.x0 + ((rect.x1 - rect.x0 - size) / 2);
  const float y0 = rect.y0 + ((rect.y1 - rect.y0 - size) / 2);
  const gfx::Rect box{.x0 = x0, .y0 = y0, .x1 = x0 + size, .y1 = y0 + size};
  if (size <= 0) {
    return box;
  }
  const float unit = size / mark_box_size;

  const Palette& palette = context.palette;
  const bool on =
      flags.HasAny(ControlState::Activated | ControlState::PartiallyActivated);
  const bool disabled = flags.Has(ControlState::Disabled);
  const bool pressed = flags.Has(ControlState::Clicked) && !disabled;
  const gfx::Color accent = palette.Get(BColorWhich::ControlMark);
  gfx::Color color = on ? accent : mark_box_off.for_palette(palette);
  if (disabled) {
    color = on ? disabled_accent(accent, palette)
               : mark_box_off_disabled.for_palette(palette);
  } else if (pressed) {
    color = on ? pressed_accent(accent, palette)
               : mark_box_off_pressed.for_palette(palette);
  }

  const float radius = radius_per16 * unit;
  context.canvas.FillRRect({.rect = box, .radii = gfx::Radii::Uniform(radius)},
                           {.color = color});
  if (flags.Has(ControlState::Focused) && !disabled) {
    const float out = mark_focus_outside * unit;
    const float in = button_focus_inside * unit;
    const gfx::Rect outer = box.InsetByCopy(-out, -out);
    const gfx::Rect inner = box.InsetByCopy(in, in);
    if (inner.x0 < inner.x1) {
      context.canvas.FillRing(
          {.rect = outer, .radii = gfx::Radii::Uniform(radius + out)},
          {.rect = inner,
           .radii = gfx::Radii::Uniform(std::max(0.0F, radius - in))},
          {.color = focus_ring(palette)});
    }
  }
  return box;
}

// The popup button's surface, as the push button's (no outline, one color
// per state), with the double arrow at its right if \a popup_indicator.
void MacControlLook::draw_menu_field_background(DrawContext& context,
                                                gfx::Rect& rect,
                                                const gfx::Radii& radii,
                                                bool popup_indicator,
                                                ControlStateFlags flags) {
  if (rect.IsEmpty()) {
    return;
  }
  const Palette& palette = context.palette;
  gfx::Canvas& canvas = context.canvas;
  const bool disabled = flags.Has(ControlState::Disabled);
  canvas.FillRRect({.rect = rect, .radii = radii},
                   {.color = disabled ? button_disabled.for_palette(palette)
                                      : button_shade.for_palette(palette)});
  if (!popup_indicator) {
    return;
  }

  const float x = rect.x1 - pop_up_arrow_inset;
  const float y = (rect.y0 + rect.y1) / 2;
  gfx::Color color = palette.Get(BColorWhich::ControlText);
  if (disabled) {
    color = color.WithAlpha(disabled_arrow_opacity);
  }
  const gfx::Paint stroke{.color = color,
                          .strokeWidth = chevron_width,
                          .cap = gfx::Paint::Cap::Round,
                          .join = gfx::Paint::Join::Round};
  const auto up = std::to_array<gfx::Point>(
      {{.x = x - chevron_half_width, .y = y - chevron_near},
       {.x = x, .y = y - chevron_far},
       {.x = x + chevron_half_width, .y = y - chevron_near}});
  const auto down = std::to_array<gfx::Point>(
      {{.x = x - chevron_half_width, .y = y + chevron_near},
       {.x = x, .y = y + chevron_far},
       {.x = x + chevron_half_width, .y = y + chevron_near}});
  canvas.StrokePolyline(up, false, stroke);
  canvas.StrokePolyline(down, false, stroke);
}

float MacControlLook::button_frame_inset(const TextSystem& text) {
  return std::ceil(base_button_frame_inset * text.FontSize(FontRole::Plain) /
                   mac_font_size);
}

// A button with a menu (BButton with BBehavior::PopUp, a pull-down button):
// the push button's bezel with a chevron down where the popup button has its
// double arrow (not measured; macOS's pull-down button shows one chevron).
void MacControlLook::draw_pull_down_background(DrawContext& context,
                                               gfx::Rect& rect,
                                               const gfx::Radii& radii,
                                               ControlStateFlags flags,
                                               BorderFlags borders) const {
  const gfx::Rect bezel = rect;
  draw_button_background(context, rect, radii, flags, borders);
  if (bezel.IsEmpty()) {
    return;
  }
  const float x = bezel.x1 - pop_up_arrow_inset;
  const float y = (bezel.y0 + bezel.y1) / 2;
  gfx::Color color = context.palette.Get(BColorWhich::ControlText);
  if (flags.Has(ControlState::Disabled)) {
    color = color.WithAlpha(disabled_arrow_opacity);
  } else if (flags.Has(ControlState::DefaultButton)) {
    color = default_button_text;
  }
  const float half = (chevron_far - chevron_near) / 2;
  const auto down =
      std::to_array<gfx::Point>({{.x = x - chevron_half_width, .y = y - half},
                                 {.x = x, .y = y + half},
                                 {.x = x + chevron_half_width, .y = y - half}});
  context.canvas.StrokePolyline(down, false,
                                {.color = color,
                                 .strokeWidth = chevron_width,
                                 .cap = gfx::Paint::Cap::Round,
                                 .join = gfx::Paint::Join::Round});
}

std::optional<float> MacControlLook::ControlHeight(
    ControlKind kind, const TextSystem& text) const {
  const float scale = text.FontSize(FontRole::Plain) / mac_font_size;
  const auto scaled = [scale](float height) {
    return std::round(height * scale);
  };
  switch (kind) {
    case ControlKind::Button:
    case ControlKind::MenuField:
      // the bezel, and the frame for the focus ring around it
      return scaled(bezel_height) + (2 * button_frame_inset(text));
    case ControlKind::TextControl:
      // at least its text view and the ring, so that no line is cut,
      // and the room for the focus ring around it
      return std::max(scaled(text_field_height),
                      text_view_height(text) + (2 * line_width)) +
             (2 * text_field_focus_outside);
    case ControlKind::TabBar:
      return scaled(tab_bar_height);
    case ControlKind::CheckBox:
    case ControlKind::RadioButton:
      return scaled(mark_box_size);
  }
  return std::nullopt;
}

std::optional<gfx::Size> MacControlLook::SliderThumbSize(
    const TextSystem& text, BOrientation orientation) const {
  const float scale = text.FontSize(FontRole::Plain) / mac_font_size;
  const float along = std::round(slider_thumb_size.w * scale);
  const float across = std::round(slider_thumb_size.h * scale);
  if (orientation == BOrientation::Horizontal) {
    return gfx::Size{.w = along, .h = across};
  }
  return gfx::Size{.w = across, .h = along};
}

gfx::Size MacControlLook::SwitchSize(const TextSystem& text) const {
  const float scale = text.FontSize(FontRole::Plain) / mac_font_size;
  return {.w = std::round(switch_size.w * scale),
          .h = std::round(switch_size.h * scale)};
}

void MacControlLook::DrawSwitch(DrawContext& context, gfx::Rect& rect,
                                const gfx::Color& /*base*/,
                                ControlStateFlags flags) const {
  // the track, the knob at the end it is switched to
  if (rect.IsEmpty()) {
    return;
  }
  const Palette& palette = context.palette;
  const bool on = flags.Has(ControlState::Activated);
  const bool disabled = flags.Has(ControlState::Disabled);
  const bool pressed = !disabled && flags.Has(ControlState::Clicked);
  gfx::Color track = pressed ? switch_off_pressed.for_palette(palette)
                             : mark_box_off.for_palette(palette);
  if (on) {
    const gfx::Color accent = palette.Get(BColorWhich::ControlMark);
    track = accent;
    if (disabled) {
      track = disabled_accent(accent, palette);
    } else if (pressed && palette.IsDark()) {
      track = lightened_accent(accent);
    } else if (pressed) {
      track = pressed_accent(accent, palette);
    }
  } else if (disabled) {
    track = mark_box_off_disabled.for_palette(palette);
  }
  context.canvas.FillRRect(capsule_of(rect), {.color = track});
  const float knob_width = std::round((rect.x1 - rect.x0) * switch_knob_width);
  const gfx::Rect knob =
      on ? gfx::Rect{.x0 = rect.x1 - switch_knob_inset - knob_width,
                     .y0 = rect.y0 + switch_knob_inset,
                     .x1 = rect.x1 - switch_knob_inset,
                     .y1 = rect.y1 - switch_knob_inset}
         : gfx::Rect{.x0 = rect.x0 + switch_knob_inset,
                     .y0 = rect.y0 + switch_knob_inset,
                     .x1 = rect.x0 + switch_knob_inset + knob_width,
                     .y1 = rect.y1 - switch_knob_inset};
  // disabled, only the track is paler (mac-reference/switch-disabled-*)
  for (const ShadowRing& ring : switch_knob_shadow) {
    context.canvas.FillRRect(
        capsule_of({.x0 = knob.x0 - ring.width,
                    .y0 = knob.y0 + ring.width,
                    .x1 = knob.x1 + ring.width,
                    .y1 = knob.y1 + ring.width}),
        {.color = {.r = 0, .g = 0, .b = 0, .a = ring.opacity}});
  }
  context.canvas.FillRRect(capsule_of(knob),
                           {.color = switch_knob.for_palette(palette)});
}

bool MacControlLook::HasStepper() const { return true; }

void MacControlLook::DrawStepperButton(DrawContext& context, gfx::Rect& rect,
                                       const gfx::Color& /*base*/,
                                       ControlStateFlags flags,
                                       ArrowDirection direction) const {
  // one half: the push button's color, rounded at the outer corners; the
  // lower half begins with the line between them; a chevron in the middle
  if (rect.IsEmpty()) {
    return;
  }
  const Palette& palette = context.palette;
  gfx::Canvas& canvas = context.canvas;
  const bool up = direction == ArrowDirection::Up;
  const bool disabled = flags.Has(ControlState::Disabled);
  gfx::Color fill = button_shade.for_palette(palette);
  if (disabled) {
    fill = button_disabled.for_palette(palette);
  } else if (flags.Has(ControlState::Activated)) {
    fill = button_pressed.for_palette(palette);
  }
  const float radius = stepper_radius;
  const gfx::Radii outer =
      up ? gfx::Radii{.tl = radius, .tr = radius, .br = 0, .bl = 0}
         : gfx::Radii{.tl = 0, .tr = 0, .br = radius, .bl = radius};
  canvas.FillRRect({.rect = rect, .radii = outer}, {.color = fill});
  if (!up) {
    canvas.FillRect(
        {.x0 = rect.x0,
         .y0 = rect.y0,
         .x1 = rect.x1,
         .y1 = rect.y0 + stepper_line},
        {.color = disabled ? stepper_line_disabled.for_palette(palette)
                           : button_pressed.for_palette(palette)});
  }
  const float x = (rect.x0 + rect.x1) / 2;
  const float y = (rect.y0 + rect.y1) / 2;
  const float half = stepper_chevron_half_height;
  gfx::Color color = palette.Get(BColorWhich::ControlText);
  if (disabled) {
    color = color.WithAlpha(color.a * stepper_disabled_chevron_opacity);
  }
  const float wide = stepper_chevron_half_width;
  const auto chevron = std::to_array<gfx::Point>(
      {{.x = x - wide, .y = up ? y + half : y - half},
       {.x = x, .y = up ? y - half : y + half},
       {.x = x + wide, .y = up ? y + half : y - half}});
  canvas.StrokePolyline(chevron, false,
                        {.color = color,
                         .strokeWidth = chevron_width,
                         .cap = gfx::Paint::Cap::Round,
                         .join = gfx::Paint::Join::Round});
}

bool MacControlLook::ScrollBarsOverlay() const { return true; }

void MacControlLook::DrawOverlayScrollBar(DrawContext& context, gfx::Rect bar,
                                          gfx::Rect thumb,
                                          const gfx::Color& /*base*/,
                                          ControlStateFlags flags,
                                          BOrientation orientation,
                                          float opacity) const {
  if (!(opacity > 0) || bar.IsEmpty()) {
    return;
  }
  const Palette& palette = context.palette;
  const bool horizontal = orientation == BOrientation::Horizontal;
  const bool hover = flags.Has(ControlState::Hover);
  // across: 6 pt (under the mouse 11), 2.5 pt from the bar's far side
  const float across1 = (horizontal ? bar.y1 : bar.x1) - overlay_inset;
  const float across0 =
      across1 - (hover ? overlay_hover_thickness : overlay_thickness);
  const auto band = [&](float from, float to) {
    return horizontal
               ? gfx::Rect{.x0 = from, .y0 = across0, .x1 = to, .y1 = across1}
               : gfx::Rect{.x0 = across0, .y0 = from, .x1 = across1, .y1 = to};
  };
  const auto faded = [opacity](gfx::Color color) {
    return color.WithAlpha(color.a * opacity);
  };
  const float bar_start = (horizontal ? bar.x0 : bar.y0) + overlay_end_inset;
  const float bar_end = (horizontal ? bar.x1 : bar.y1) - overlay_end_inset;
  if (hover && bar_start < bar_end) {
    context.canvas.FillRRect(
        capsule_of(band(bar_start, bar_end)),
        {.color = faded(overlay_track.for_palette(palette))});
  }
  const float thumb_start =
      (horizontal ? thumb.x0 : thumb.y0) + overlay_end_inset;
  const float thumb_end =
      (horizontal ? thumb.x1 : thumb.y1) - overlay_end_inset;
  if (!(thumb_start < thumb_end)) {
    return;
  }
  const Shade& color = hover ? overlay_hover_thumb : overlay_thumb;
  context.canvas.FillRRect(capsule_of(band(thumb_start, thumb_end)),
                           {.color = faded(color.for_palette(palette))});
}

float MacControlLook::MenuCornerRadius() const { return menu_radius; }

bool MacControlLook::ListRowsByLook() const { return true; }

void MacControlLook::DrawListRow(DrawContext& context, gfx::Rect row,
                                 const gfx::Color& /*base*/,
                                 ControlStateFlags flags, ListKind kind) const {
  // only a selected row has a background of its own
  if (!flags.Has(ControlState::Activated) || !row.IsFinite() || row.IsEmpty()) {
    return;
  }
  const Palette& palette = context.palette;
  gfx::Color color = flags.Has(ControlState::Focused)
                         ? palette.Get(BColorWhich::ListSelectedBackground)
                         : unfocused_selection.for_palette(palette);
  if (is_sidebar(kind)) {
    const gfx::Color accent = palette.Get(BColorWhich::ControlHighlight);
    if (!flags.Has(ControlState::Focused)) {
      color = sidebar_unfocused_selection.for_palette(palette);
    } else {
      color = find_system_accent(accent) == &blue_system_accent
                  ? sidebar_selection.for_palette(palette)
                  : accent;
    }
  }
  if (kind != ListKind::List && !is_sidebar(kind)) {
    context.canvas.FillRect(row, {.color = color});
    return;
  }
  gfx::Rect inset{.x0 = row.x0 + list_selection_inset,
                  .y0 = row.y0,
                  .x1 = row.x1 - list_selection_inset,
                  .y1 = row.y1};
  if (inset.x0 >= inset.x1) {
    inset = row;
  }
  const float radius =
      std::min({list_selection_radius, (inset.x1 - inset.x0) / 2,
                (inset.y1 - inset.y0) / 2});
  context.canvas.FillRRect(
      {.rect = inset, .radii = gfx::Radii::Uniform(radius)}, {.color = color});
  // the next row selected too: the joint between them, the last point of
  // this one lighter, between the rounded corners
  if (flags.Has(ControlState::SelectedBelow) &&
      inset.x0 + radius < inset.x1 - radius) {
    context.canvas.FillRect({.x0 = inset.x0 + radius,
                             .y0 = inset.y1 - line_width,
                             .x1 = inset.x1 - radius,
                             .y1 = inset.y1},
                            {.color = joined_rows_line});
  }
}

void MacControlLook::DrawListRowBackground(DrawContext& context, gfx::Rect row,
                                           const gfx::Color& base,
                                           ControlStateFlags flags) const {
  DrawListRow(context, row, base, flags, ListKind::List);
}

gfx::Color MacControlLook::ListRowTextColor(const Palette& palette,
                                            ControlStateFlags flags) const {
  // white on the accent only; without the focus the selection is gray and
  // the text as in the other rows
  if (flags.Has(ControlState::Activated) && flags.Has(ControlState::Focused)) {
    return palette.Get(BColorWhich::ListSelectedItemText);
  }
  return palette.Get(BColorWhich::ListItemText);
}

void MacControlLook::DrawDisclosure(DrawContext& context, gfx::Rect rect,
                                    const gfx::Color& /*base*/, bool expanded,
                                    ControlStateFlags /*flags*/) const {
  // the chevron in the middle of the latch's rectangle; pressed it stays
  // as it is (not measured)
  draw_chevron(context, rect, expanded,
               disclosure.for_palette(context.palette));
}

float MacControlLook::ListRowHeight(float height) const {
  return std::isfinite(height) ? std::max(height, list_row_height)
                               : list_row_height;
}

float MacControlLook::ListRowTextInset(const TextSystem& text,
                                       ListKind kind) const {
  // in an outline list the item begins where its text does (OutlineRow());
  // a column list's fields have their own margins
  if (kind == ListKind::List || kind == ListKind::SidebarList) {
    return list_text_inset;
  }
  if (kind == ListKind::Outline || kind == ListKind::SidebarOutline) {
    return 0;
  }
  return DefaultLabelSpacing(text);
}

float MacControlLook::ColumnTitleHeight(float height) const {
  return std::isfinite(height) ? std::max(height, column_title_height)
                               : column_title_height;
}

void MacControlLook::DrawColumnTitleBackground(DrawContext& context,
                                               gfx::Rect rect,
                                               const gfx::Color& base,
                                               ControlStateFlags flags) const {
  // the list's background, no button
  if (!rect.IsFinite() || rect.IsEmpty()) {
    return;
  }
  context.canvas.FillRect(rect, {.color = base});
  if (flags.Has(ControlState::Clicked)) {
    const gfx::Color shade =
        context.palette.IsDark()
            ? gfx::Color{.r = 1, .g = 1, .b = 1, .a = pressed_title_shade}
            : gfx::Color{.r = 0, .g = 0, .b = 0, .a = pressed_title_shade};
    context.canvas.FillRect(rect, {.color = shade});
  }
}

void MacControlLook::DrawColumnTitleSeparator(DrawContext& context,
                                              gfx::Rect rect,
                                              const gfx::Color& /*line*/,
                                              const gfx::Color& /*light*/,
                                              BOrientation orientation) const {
  if (!rect.IsFinite() || rect.IsEmpty()) {
    return;
  }
  if (orientation == BOrientation::Horizontal) {
    context.canvas.FillRect(
        {.x0 = rect.x0, .y0 = rect.y1 - 1, .x1 = rect.x1, .y1 = rect.y1},
        {.color = column_title_line.for_palette(context.palette)});
    return;
  }

  // short, in the middle of the bar above the line below it; before the
  // column, as macOS draws one before the first and none after the last
  // (table-columns.*.2x.png: at 21 and 146, the titles from 22 and 147)
  const float bar = rect.y1 - 1 - rect.y0;
  const float height = std::min(column_separator_height, bar);
  const float top = rect.y0 + std::min(column_separator_top, bar - height);
  context.canvas.FillRect(
      {.x0 = rect.x0 - 1, .y0 = top, .x1 = rect.x0, .y1 = top + height},
      {.color = column_separator.for_palette(context.palette)});
}

gfx::Rect MacControlLook::SortIndicatorFrame(gfx::Rect title) const {
  // left of the line after the title, with room for some text before it
  constexpr float right_margin = 1 + sort_indicator_gap;
  if (!title.IsFinite() ||
      title.Width() < right_margin + sort_indicator_width + list_text_inset) {
    return {};
  }
  const float x1 = title.x1 - right_margin;
  const float middle =
      title.y0 + ((title.Height() - 1) / 2) + sort_indicator_drop;
  return {.x0 = x1 - sort_indicator_width,
          .y0 = middle - (sort_indicator_height / 2),
          .x1 = x1,
          .y1 = middle + (sort_indicator_height / 2)};
}

void MacControlLook::DrawSortIndicator(DrawContext& context, gfx::Rect rect,
                                       const gfx::Color& /*base*/,
                                       bool ascending, bool primary) const {
  // macOS shows the order of the first sort column only
  if (!primary || !rect.IsFinite() || rect.IsEmpty()) {
    return;
  }
  const float x = (rect.x0 + rect.x1) / 2;
  const float y = (rect.y0 + rect.y1) / 2;
  const float span = std::max((rect.Width() - sort_indicator_stroke) / 2, 0.0F);
  const float depth =
      std::max((rect.Height() - sort_indicator_stroke) / 2, 0.0F);
  const float tip = ascending ? -depth : depth;
  const std::array<gfx::Point, 3> chevron{{{.x = x - span, .y = y - tip},
                                           {.x = x, .y = y + tip},
                                           {.x = x + span, .y = y - tip}}};
  context.canvas.StrokePolyline(
      chevron, false,
      {.color = sort_indicator.for_palette(context.palette),
       .strokeWidth = sort_indicator_stroke,
       .cap = gfx::Paint::Cap::Round,
       .join = gfx::Paint::Join::Round});
}

bool MacControlLook::BoldSortedColumnTitle() const { return true; }

std::optional<gfx::Color> MacControlLook::TextSelectionBackground(
    const Palette& palette, ControlStateFlags /*flags*/) const {
  // Selected text in a field with the focus (docs/mac-look-measurements.md
  // sections 1 and 3): the tone macOS derives from its accent, of macOS's
  // blue (light blue, dark a muted blue) for another system's accent; the
  // text keeps its color
  const SystemAccent* system =
      find_system_accent(palette.Get(BColorWhich::ControlHighlight));
  return (system != nullptr ? *system : blue_system_accent)
      .text_selection.for_palette(palette);
}

bool MacControlLook::HighlightsMenuFieldLabel() const {
  // macOS leaves a popup button's label as it is while its menu is open
  return false;
}

std::optional<gfx::Color> MacControlLook::ListBackground(const Palette& palette,
                                                         ListKind kind) const {
  // a source list is tinted, the other lists lie on the window's color
  if (is_sidebar(kind)) {
    return sidebar_background.for_palette(palette);
  }
  return std::nullopt;
}

gfx::Color MacControlLook::ListItemTextColor(const Palette& palette,
                                             ControlStateFlags flags,
                                             ListKind kind) const {
  // in a source list a selected row without the focus has its text in the
  // accent
  if (is_sidebar(kind) && flags.Has(ControlState::Activated) &&
      !flags.Has(ControlState::Focused)) {
    return palette.Get(BColorWhich::ControlHighlight);
  }
  return ListRowTextColor(palette, flags);
}

OutlineRowLayout MacControlLook::OutlineRow(const TextSystem& /*text*/,
                                            gfx::Rect row, std::int32_t level,
                                            ListKind kind) const {
  const float indent =
      (kind == ListKind::SidebarOutline ? sidebar_level_indent
                                        : outline_level_indent) *
      static_cast<float>(std::max(level, std::int32_t{0}));
  const float x = row.x0 + indent + outline_latch_x;
  // halves first, so that a huge row does not overflow
  const float y = (row.y0 / 2) + (row.y1 / 2) + outline_latch_drop;
  const float half = outline_latch_size / 2;
  return {
      .latch = {.x0 = x - half, .y0 = y - half, .x1 = x + half, .y1 = y + half},
      .contentLeft = row.x0 + indent + outline_item_left};
}

gfx::Size MacControlLook::ColorWellSize(const TextSystem& /*text*/,
                                        ColorWellStyle style) const {
  return style == ColorWellStyle::Expanded ? expanded_color_well_size
                                           : color_well_size;
}

namespace {

// The states a color well is drawn in; disabled, it shows none of the others.
struct WellStates {
  bool disabled = false;
  bool pressed = false;
  bool open = false;
  bool focused = false;
};

// The color \a shown of a well in \a shape, with its darker edge at
// \a opacity.
void fill_well(gfx::Canvas& canvas, const gfx::RRect& shape,
               const gfx::Color& shown, float opacity) {
  canvas.FillRRect(shape, {.color = shown});
  // StrokeRRect() strokes inside the shape
  if (shape.rect.Width() > color_edge && shape.rect.Height() > color_edge) {
    canvas.StrokeRRect(
        shape,
        {.color = {.r = 0, .g = 0, .b = 0, .a = color_edge_darken * opacity},
         .strokeWidth = color_edge});
  }
}

// With the keyboard focus, an edge of 2 pt inside \a shape.
void edge_well(gfx::Canvas& canvas, const gfx::RRect& shape,
               const Palette& palette, bool focused) {
  if (!focused || shape.rect.Width() <= color_well_focus_edge ||
      shape.rect.Height() <= color_well_focus_edge) {
    return;
  }
  canvas.StrokeRRect(shape, {.color = focus_ring(palette),
                             .strokeWidth = color_well_focus_edge});
}

// The expanded well in \a rect: the color in a swatch, right of it a button
// with macOS's color wheel.
void draw_expanded_well(DrawContext& context, const gfx::Rect& rect,
                        const gfx::Color& shown, float opacity,
                        WellStates states) {
  const Palette& palette = context.palette;
  gfx::Canvas& canvas = context.canvas;
  const float height = rect.y1 - rect.y0;
  const float button = std::min(height, rect.x1 - rect.x0);
  const float swatch_right = std::max(rect.x0, rect.x1 - button - expanded_gap);
  const float radius = std::min(expanded_radius, height / 2);
  const gfx::RRect swatch{
      .rect = {.x0 = rect.x0, .y0 = rect.y0, .x1 = swatch_right, .y1 = rect.y1},
      .radii =
          gfx::Radii::Uniform(std::min(radius, (swatch_right - rect.x0) / 2))};
  if (swatch_right > rect.x0) {
    fill_well(canvas, swatch, shown, opacity);
    edge_well(canvas, swatch, palette, states.focused);
  }
  const gfx::RRect knob{
      .rect = {.x0 = rect.x1 - button,
               .y0 = rect.y0,
               .x1 = rect.x1,
               .y1 = rect.y1},
      .radii = gfx::Radii::Uniform(std::min(radius, button / 2))};
  gfx::Color face = button_shade.for_palette(palette);
  if (states.pressed) {
    face = button_pressed.for_palette(palette);
  } else if (states.open) {
    face = color_well_button_open.for_palette(palette);
  }
  canvas.FillRRect(knob, {.color = face.WithAlpha(face.a * opacity)});
  const float diameter = std::min(color_wheel_diameter, button - 2);
  if (diameter <= 0) {
    return;
  }
  const float cx = (knob.rect.x0 + knob.rect.x1) / 2;
  const float cy = (knob.rect.y0 + knob.rect.y1) / 2;
  const gfx::Rect wheel{.x0 = cx - (diameter / 2),
                        .y0 = cy - (diameter / 2),
                        .x1 = cx + (diameter / 2),
                        .y1 = cy + (diameter / 2)};
  // disabled, the hues faded into the disabled button (on the window's
  // background as opaque as the button at half opacity)
  const gfx::Color faded = button_disabled.for_palette(palette).WithAlpha(
      1 - color_well_disabled_opacity);
  draw_color_wheel(context, wheel,
                   states.disabled ? std::optional(faded) : std::nullopt);
}

}  // namespace

void MacControlLook::DrawColorWell(DrawContext& context, gfx::Rect rect,
                                   const gfx::Color& /*base*/,
                                   const gfx::Color& color,
                                   ColorWellStyle style,
                                   ControlStateFlags flags) const {
  if (!rect.IsFinite() || rect.IsEmpty()) {
    return;
  }
  const Palette& palette = context.palette;
  gfx::Canvas& canvas = context.canvas;
  const bool disabled = flags.Has(ControlState::Disabled);
  const WellStates states{
      .disabled = disabled,
      .pressed = flags.Has(ControlState::Clicked) && !disabled,
      .open = flags.Has(ControlState::Activated) && !disabled,
      .focused = flags.Has(ControlState::Focused) && !disabled};
  // disabled, the whole well at half opacity
  const float opacity = disabled ? color_well_disabled_opacity : 1;
  const gfx::Color shown = color.WithAlpha(opacity);

  if (style == ColorWellStyle::Expanded) {
    draw_expanded_well(context, rect, shown, opacity, states);
    return;
  }

  const gfx::RRect capsule = capsule_of(rect);
  if (style == ColorWellStyle::Minimal) {
    fill_well(canvas, capsule, shown, opacity);
    if (states.pressed) {
      canvas.FillRRect(
          capsule, {.color = {.r = 0, .g = 0, .b = 0, .a = color_edge_darken}});
    }
    edge_well(canvas, capsule, palette, states.focused);
    return;
  }

  // Default: the ring, the color inside it. Open, the ring has the accent
  // color also while pressed.
  gfx::Color ring = color_well_ring.for_palette(palette);
  if (states.pressed && !states.open) {
    ring = button_pressed.for_palette(palette);
  } else if (states.open || states.focused) {
    ring = palette.Get(BColorWhich::ControlMark);
  }
  canvas.FillRRect(capsule, {.color = ring.WithAlpha(ring.a * opacity)});
  const gfx::Rect inner =
      rect.InsetByCopy(color_well_ring_width, color_well_ring_width);
  if (!inner.IsEmpty()) {
    fill_well(canvas, capsule_of(inner), shown, opacity);
  }
}

void MacControlLook::DrawListLatch(DrawContext& context, gfx::Rect rect,
                                   const gfx::Color& base, bool expanded,
                                   ControlStateFlags flags,
                                   ListKind kind) const {
  if (!is_sidebar(kind)) {
    DrawDisclosure(context, rect, base, expanded, flags);
    return;
  }
  draw_chevron(context, rect, expanded,
               sidebar_disclosure.for_palette(context.palette));
}

bool MacControlLook::ColumnRowDividers() const {
  // macOS's tables have no lines between their rows
  // (table-columns.*.2x.png: the background throughout)
  return false;
}

Insets MacControlLook::MenuItemMargins(const TextSystem& text) const {
  // the label 25.5 pt in, rows of 24 pt: the menu's row is its font's line,
  // the margins and a point between the rows (Haiku's inclusive bounds)
  const Insets base = base_->MenuItemMargins(text);
  const FontHeight height = text.Height(FontRole::Plain);
  const float line = std::ceil(height.ascent + height.descent + height.leading);
  const float room = std::max(0.0F, menu_row_height - 1 - line);
  const float top = std::floor(room / 2);
  return {.left = menu_label_inset,
          .top = top,
          .right = base.right,
          .bottom = room - top};
}

void MacControlLook::DrawMenuItemMark(DrawContext& context,
                                      const gfx::Rect& margin,
                                      const gfx::Color& color,
                                      ControlStateFlags /*flags*/) const {
  // macOS's check mark: from the margin's left, around the row's middle
  if (margin.IsEmpty()) {
    return;
  }
  const float middle = (margin.y0 + margin.y1) / 2;
  const auto at = [&margin, middle](gfx::Point point) {
    return gfx::Point{.x = margin.x0 + point.x, .y = middle + point.y};
  };
  const std::array<gfx::Point, 3> mark = {
      at(menu_mark_start), at(menu_mark_valley), at(menu_mark_end)};
  context.canvas.StrokePolyline(mark, false,
                                {.color = color,
                                 .strokeWidth = menu_mark_stroke,
                                 .cap = gfx::Paint::Cap::Round,
                                 .join = gfx::Paint::Join::Round});
}

Insets MacControlLook::MenuShadowInsets() const {
  const float side = menu_shadow_reach - menu_shadow_shrink;
  return {.left = side,
          .top = side - menu_shadow_drop,
          .right = side,
          .bottom = side + menu_shadow_drop};
}

void MacControlLook::DrawMenuShadow(DrawContext& context,
                                    gfx::Rect menu) const {
  // rings from the smaller, lower rectangle outwards, each wider by a
  // sixteenth of the reach and a little less opaque; the menu covers the
  // inner ones. Over a material (DrawContext::materials, NewGUI
  // specification 18.20) they would show through it: each ring is then
  // the smallest rounded rectangle around it and the menu, so that they
  // lie beside the menu as before and never on it.
  if (!menu.IsFinite() || menu.IsEmpty()) {
    return;
  }
  const bool dark = context.palette.IsDark();
  const float opacity = dark ? dark_menu_shadow_opacity : menu_shadow_opacity;
  const float falloff = dark ? dark_menu_shadow_falloff : menu_shadow_falloff;
  const gfx::Rect base{.x0 = menu.x0 + menu_shadow_shrink,
                       .y0 = menu.y0 + menu_shadow_shrink + menu_shadow_drop,
                       .x1 = menu.x1 - menu_shadow_shrink,
                       .y1 = menu.y1 - menu_shadow_shrink + menu_shadow_drop};
  const auto level = [&base](float u) {
    const float grow = menu_shadow_reach * u;
    return gfx::RRect{.rect = base.InsetByCopy(-grow, -grow),
                      .radii = gfx::Radii::Uniform(std::max(
                          0.0F, menu_radius - menu_shadow_shrink + grow))};
  };
  // around the menu too: rounded by the menu's radius and by as much more
  // as it reaches least beyond the menu, so that each lies inside the next
  const auto around = [&menu, &level](float u) {
    const gfx::Rect ring = level(u).rect;
    const gfx::Rect rect{.x0 = std::min(ring.x0, menu.x0),
                         .y0 = std::min(ring.y0, menu.y0),
                         .x1 = std::max(ring.x1, menu.x1),
                         .y1 = std::max(ring.y1, menu.y1)};
    const float least = std::min({menu.x0 - rect.x0, menu.y0 - rect.y0,
                                  rect.x1 - menu.x1, rect.y1 - menu.y1});
    return gfx::RRect{.rect = rect,
                      .radii = gfx::Radii::Uniform(menu_radius + least)};
  };
  for (int ring = 0; ring < menu_shadow_rings; ring++) {
    const float inner = static_cast<float>(ring) / menu_shadow_rings;
    const float outer = static_cast<float>(ring + 1) / menu_shadow_rings;
    const float alpha = opacity * std::pow(1 - ((inner + outer) / 2), falloff);
    if (context.materials) {
      context.canvas.FillRing(around(outer), around(inner),
                              {.color = {.r = 0, .g = 0, .b = 0, .a = alpha}});
      continue;
    }
    // a menu narrower than the shrinking has no inner ring
    const gfx::RRect in = level(inner);
    if (!in.rect.IsEmpty()) {
      context.canvas.FillRing(level(outer), in,
                              {.color = {.r = 0, .g = 0, .b = 0, .a = alpha}});
    } else {
      context.canvas.FillRRect(level(outer),
                               {.color = {.r = 0, .g = 0, .b = 0, .a = alpha}});
    }
  }
}

Insets MacControlLook::TextControlInsets(const TextSystem& text) const {
  // the text view in the middle of the field: 3 pt from top and bottom,
  // less for a taller line, never into the ring; the field lies inside the
  // room for the focus ring
  const float field =
      ControlHeight(ControlKind::TextControl, text).value_or(0) -
      (2 * text_field_focus_outside);
  const float room = std::floor((field - text_view_height(text)) / 2);
  const float inset =
      std::clamp(room, line_width, text_field_inset) + text_field_focus_outside;
  const float side = text_field_side_inset + text_field_focus_outside;
  return {.left = side, .top = inset, .right = side, .bottom = inset};
}

bool MacControlLook::HasScrollBarArrows() const { return false; }

void MacControlLook::DrawTabContentFrame(DrawContext& context, gfx::Rect& rect,
                                         const gfx::Color& /*base*/,
                                         BorderFlags /*borders*/) const {
  // the surface, rounded less than a box's, with a soft edge of 1 pt in two
  // halves; it has no frame, so the rectangle stays (L6)
  if (rect.IsEmpty()) {
    return;
  }
  const Palette& palette = context.palette;
  gfx::Canvas& canvas = context.canvas;
  const auto inset = [&rect](float by) {
    return gfx::RRect{
        .rect = rect.InsetByCopy(by, by),
        .radii = gfx::Radii::Uniform(std::max(0.0F, tab_content_radius - by))};
  };
  const float half = line_width / 2;
  canvas.FillRRect(inset(0), {.color = tab_content_edge.for_palette(palette)});
  canvas.FillRRect(inset(half),
                   {.color = tab_content_inner_edge.for_palette(palette)});
  canvas.FillRRect(inset(line_width),
                   {.color = group_surface.for_palette(palette)});
}

std::optional<Palette> MacControlLook::Colors(
    bool dark, const std::optional<gfx::Color>& accent) const {
  return mac_palette(dark, accent);
}

std::optional<gfx::Color> MacControlLook::GroupBackground(
    const Palette& palette) const {
  return group_surface.for_palette(palette);
}

TabBarLayout MacControlLook::TabBar() const {
  return {.centered = true, .overContent = true};
}

std::unique_ptr<WindowDecorator> MacControlLook::CreateWindowDecorator(
    const TextSystem& text) const {
  return std::make_unique<MacWindowDecorator>(text);
}

// A line of line_width on each side of \a rect in \a borders, in the
// controls' border color; \a rect shrinks by them (L6).
void MacControlLook::draw_lines(DrawContext& context, gfx::Rect& rect,
                                BorderFlags borders) {
  gfx::Canvas& canvas = context.canvas;
  const gfx::Paint paint{.color =
                             context.palette.Get(BColorWhich::ControlBorder)};
  // an empty or non-finite rectangle draws nothing, but still shrinks
  const bool draw = !rect.IsEmpty();
  if (borders.Has(Border::Left)) {
    if (draw) {
      canvas.FillRect({.x0 = rect.x0,
                       .y0 = rect.y0,
                       .x1 = rect.x0 + line_width,
                       .y1 = rect.y1},
                      paint);
    }
    rect.x0 += line_width;
  }
  if (borders.Has(Border::Top)) {
    if (draw) {
      canvas.FillRect({.x0 = rect.x0,
                       .y0 = rect.y0,
                       .x1 = rect.x1,
                       .y1 = rect.y0 + line_width},
                      paint);
    }
    rect.y0 += line_width;
  }
  if (borders.Has(Border::Right)) {
    if (draw) {
      canvas.FillRect({.x0 = rect.x1 - line_width,
                       .y0 = rect.y0,
                       .x1 = rect.x1,
                       .y1 = rect.y1},
                      paint);
    }
    rect.x1 -= line_width;
  }
  if (borders.Has(Border::Bottom)) {
    if (draw) {
      canvas.FillRect({.x0 = rect.x0,
                       .y0 = rect.y1 - line_width,
                       .x1 = rect.x1,
                       .y1 = rect.y1},
                      paint);
    }
    rect.y1 -= line_width;
  }
}

}  // namespace maclook::details

namespace maclook {

std::shared_ptr<const ControlLook> create_mac_look() {
  return std::make_shared<const details::MacControlLook>();
}

bool register_mac_look(LookRegistry& registry) {
  return registry.Register(std::string(mac_look_id), create_mac_look);
}

}  // namespace maclook
