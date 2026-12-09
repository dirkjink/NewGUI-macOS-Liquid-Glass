// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

#include <libmaclook/mac_look.hpp>

#include <libmaclook/private/mac_colors.hpp>

#include <libngui/Palette.hpp>

using namespace ngui;

namespace maclook {

namespace {

using details::hex;
using details::Shade;
using details::SystemAccent;

// A role and its color in light and dark mode (docs/mac-look-measurements.md,
// section 3 and 4). Text colors with opacity are given as they look on
// the window's background, since Haiku's drawing code takes palette colors
// as opaque.
struct Role {
  BColorWhich which;
  Shade color;
};

constexpr Role palette_roles[] = {
    // the window, and the documents, lists and title bars on it
    {BColorWhich::PanelBackground, {hex(0xFFFFFF), hex(0x1E1E1E)}},
    {BColorWhich::DocumentBackground, {hex(0xFFFFFF), hex(0x1E1E1E)}},
    {BColorWhich::ListBackground, {hex(0xFFFFFF), hex(0x1E1E1E)}},
    {BColorWhich::WindowTab, {hex(0xFFFFFF), hex(0x1E1E1E)}},
    {BColorWhich::WindowInactiveTab, {hex(0xFFFFFF), hex(0x1E1E1E)}},
    // text, and the controls' text at 85 %
    {BColorWhich::PanelText, {hex(0x000000), hex(0xFFFFFF)}},
    {BColorWhich::DocumentText, {hex(0x000000), hex(0xFFFFFF)}},
    {BColorWhich::ListItemText, {hex(0x000000), hex(0xFFFFFF)}},
    {BColorWhich::ControlText, {hex(0x262626), hex(0xDDDDDD)}},
    {BColorWhich::MenuItemText, {hex(0x262626), hex(0xDDDDDD)}},
    // the title in the title bar, active and inactive
    {BColorWhich::WindowText, {hex(0x1F1F1F), hex(0x9A9A9A)}},
    {BColorWhich::WindowInactiveText, {hex(0x858585), hex(0x5F5F5F)}},
    // the window's outline (light: black at 20 % on white)
    {BColorWhich::WindowBorder, {hex(0xCCCCCC), hex(0x525554)}},
    {BColorWhich::WindowInactiveBorder, {hex(0xCCCCCC), hex(0x525554)}},
    // controls: the push button's surface, the separator as border
    {BColorWhich::ControlBackground, {hex(0xEBEBEB), hex(0x303030)}},
    {BColorWhich::ControlBorder, {hex(0xE6E6E6), hex(0x343434)}},
    // the menu's material and its selected row
    {BColorWhich::MenuBackground, {hex(0xF8FBF9), hex(0x282C2B)}},
    {BColorWhich::MenuSelectedBackground, {hex(0x1881EF), hex(0x246CD9)}},
    {BColorWhich::MenuSelectedBorder, {hex(0x1881EF), hex(0x246CD9)}},
    {BColorWhich::MenuSelectedItemText, {hex(0xFFFFFF), hex(0xFFFFFF)}},
    // selected content
    {BColorWhich::ListSelectedBackground, {hex(0x0064E1), hex(0x0059D1)}},
    {BColorWhich::ListSelectedItemText, {hex(0xFFFFFF), hex(0xFFFFFF)}},
    // the accent: check boxes and switches on, progress, focus
    {BColorWhich::ControlMark, {hex(0x0077F9), hex(0x067DFF)}},
    {BColorWhich::StatusBar, {hex(0x007AFF), hex(0x007AFF)}},
    {BColorWhich::ControlHighlight, {hex(0x007AFF), hex(0x007AFF)}},
    {BColorWhich::KeyboardNavigation, {hex(0x0067F4), hex(0x1AA9FF)}},
    // links
    {BColorWhich::LinkText, {hex(0x0068DA), hex(0x419CFF)}},
};

// The roles another accent color takes as it is. Of macOS's own accents
// (find_system_accent()) the selected row and the keyboard focus take the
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

}  // namespace

Palette mac_palette(bool dark, const std::optional<gfx::Color>& accent) {
  // Haiku's colors for the roles not measured (tool tips, the desktop,
  // shine and shadow, scroll bar thumbs, link states, success, failure)
  Palette palette = dark ? Palette::Dark() : Palette::Default();
  for (const Role& role : palette_roles) {
    palette.Set(role.which, dark ? role.color.dark : role.color.light);
  }
  if (!accent.has_value()) {
    return palette;
  }
  // macOS's blue: the measured colors, which are macOS's tones of it
  const SystemAccent* system = details::find_system_accent(*accent);
  if (system == &details::blue_system_accent) {
    return palette;
  }
  for (const BColorWhich which : accent_roles) {
    palette.Set(which, *accent);
  }
  if (system != nullptr) {
    palette.Set(BColorWhich::ListSelectedBackground,
                dark ? system->selection.dark : system->selection.light);
    palette.Set(BColorWhich::KeyboardNavigation,
                dark ? system->focus.dark : system->focus.light);
  }
  return palette;
}

}  // namespace maclook
