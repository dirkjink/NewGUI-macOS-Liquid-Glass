/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


#include <libmaclook/mac_look.hpp>

#include <libngui/Palette.hpp>

#include <libmaclook/private/mac_colors.hpp>


using namespace ngui;


namespace maclook {


namespace {


// A role and its color in light and dark mode (docs/mac-look-measurements.md,
// section 3 and 4). Text colors with opacity are given as they look on
// the window's background, since Haiku's drawing code takes palette colors
// as opaque.
struct Role {
	BColorWhich	which;
	Shade		color;
};


constexpr Role palette_roles[] = {
	// the window, and the documents, lists and title bars on it
	{BColorWhich::PanelBackground, {Hex(0xFFFFFF), Hex(0x1E1E1E)}},
	{BColorWhich::DocumentBackground, {Hex(0xFFFFFF), Hex(0x1E1E1E)}},
	{BColorWhich::ListBackground, {Hex(0xFFFFFF), Hex(0x1E1E1E)}},
	{BColorWhich::WindowTab, {Hex(0xFFFFFF), Hex(0x1E1E1E)}},
	{BColorWhich::WindowInactiveTab, {Hex(0xFFFFFF), Hex(0x1E1E1E)}},
	// text, and the controls' text at 85 %
	{BColorWhich::PanelText, {Hex(0x000000), Hex(0xFFFFFF)}},
	{BColorWhich::DocumentText, {Hex(0x000000), Hex(0xFFFFFF)}},
	{BColorWhich::ListItemText, {Hex(0x000000), Hex(0xFFFFFF)}},
	{BColorWhich::ControlText, {Hex(0x262626), Hex(0xDDDDDD)}},
	{BColorWhich::MenuItemText, {Hex(0x262626), Hex(0xDDDDDD)}},
	// the title in the title bar, active and inactive
	{BColorWhich::WindowText, {Hex(0x1F1F1F), Hex(0x9A9A9A)}},
	{BColorWhich::WindowInactiveText, {Hex(0x858585), Hex(0x5F5F5F)}},
	// the window's outline (light: black at 20 % on white)
	{BColorWhich::WindowBorder, {Hex(0xCCCCCC), Hex(0x525554)}},
	{BColorWhich::WindowInactiveBorder, {Hex(0xCCCCCC), Hex(0x525554)}},
	// controls: the push button's surface, the separator as border
	{BColorWhich::ControlBackground, {Hex(0xEBEBEB), Hex(0x303030)}},
	{BColorWhich::ControlBorder, {Hex(0xE6E6E6), Hex(0x343434)}},
	// the menu's material and its selected row
	{BColorWhich::MenuBackground, {Hex(0xF8FBF9), Hex(0x282C2B)}},
	{BColorWhich::MenuSelectedBackground, {Hex(0x1881EF), Hex(0x246CD9)}},
	{BColorWhich::MenuSelectedBorder, {Hex(0x1881EF), Hex(0x246CD9)}},
	{BColorWhich::MenuSelectedItemText, {Hex(0xFFFFFF), Hex(0xFFFFFF)}},
	// selected content
	{BColorWhich::ListSelectedBackground, {Hex(0x0064E1), Hex(0x0059D1)}},
	{BColorWhich::ListSelectedItemText, {Hex(0xFFFFFF), Hex(0xFFFFFF)}},
	// the accent: check boxes and switches on, progress, focus
	{BColorWhich::ControlMark, {Hex(0x0077F9), Hex(0x067DFF)}},
	{BColorWhich::StatusBar, {Hex(0x007AFF), Hex(0x007AFF)}},
	{BColorWhich::ControlHighlight, {Hex(0x007AFF), Hex(0x007AFF)}},
	{BColorWhich::KeyboardNavigation, {Hex(0x0067F4), Hex(0x1AA9FF)}},
	// links
	{BColorWhich::LinkText, {Hex(0x0068DA), Hex(0x419CFF)}},
};


// The roles another accent color takes as it is. Of macOS's own accents
// (FindSystemAccent()) the selected row and the keyboard focus take the
// tones macOS derives instead; not measured: how macOS colors check boxes,
// progress and the menu's selection with another accent
constexpr BColorWhich accent_roles[] = {
	BColorWhich::ControlMark,
	BColorWhich::StatusBar,
	BColorWhich::ControlHighlight,
	BColorWhich::KeyboardNavigation,
	BColorWhich::ListSelectedBackground,
	BColorWhich::MenuSelectedBackground,
	BColorWhich::MenuSelectedBorder,
};


} // namespace


Palette
MacPalette(bool dark, const std::optional<gfx::Color>& accent)
{
	// Haiku's colors for the roles not measured (tool tips, the desktop,
	// shine and shadow, scroll bar thumbs, link states, success, failure)
	Palette palette = dark ? Palette::Dark() : Palette::Default();
	for (const Role& role : palette_roles)
		palette.Set(role.which, dark ? role.color.dark : role.color.light);
	if (!accent.has_value())
		return palette;
	// macOS's blue: the measured colors, which are macOS's tones of it
	const SystemAccent* system = FindSystemAccent(*accent);
	if (system == &blue_system_accent)
		return palette;
	for (const BColorWhich which : accent_roles)
		palette.Set(which, *accent);
	if (system != nullptr) {
		palette.Set(BColorWhich::ListSelectedBackground,
			dark ? system->selection.dark : system->selection.light);
		palette.Set(BColorWhich::KeyboardNavigation,
			dark ? system->focus.dark : system->focus.light);
	}
	return palette;
}


} // namespace maclook
