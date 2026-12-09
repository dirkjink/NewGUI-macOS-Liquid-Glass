// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

#include <libmaclook/mac_look.hpp>

#include <libmaclook/private/mac_colors.hpp>

#include <libngui/Palette.hpp>
#include <libngui/gfx/Color.hpp>

#include <array>
#include <optional>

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

constexpr auto palette_roles = std::to_array<Role>({
    // the window, and the documents, lists and title bars on it
    {.which = BColorWhich::PanelBackground,
     .color = {.light = hex(0xFFFFFF), .dark = hex(0x1E1E1E)}},
    {.which = BColorWhich::DocumentBackground,
     .color = {.light = hex(0xFFFFFF), .dark = hex(0x1E1E1E)}},
    {.which = BColorWhich::ListBackground,
     .color = {.light = hex(0xFFFFFF), .dark = hex(0x1E1E1E)}},
    {.which = BColorWhich::WindowTab,
     .color = {.light = hex(0xFFFFFF), .dark = hex(0x1E1E1E)}},
    {.which = BColorWhich::WindowInactiveTab,
     .color = {.light = hex(0xFFFFFF), .dark = hex(0x1E1E1E)}},
    // text, and the controls' text at 85 %
    {.which = BColorWhich::PanelText,
     .color = {.light = hex(0x000000), .dark = hex(0xFFFFFF)}},
    {.which = BColorWhich::DocumentText,
     .color = {.light = hex(0x000000), .dark = hex(0xFFFFFF)}},
    {.which = BColorWhich::ListItemText,
     .color = {.light = hex(0x000000), .dark = hex(0xFFFFFF)}},
    {.which = BColorWhich::ControlText,
     .color = {.light = hex(0x262626), .dark = hex(0xDDDDDD)}},
    {.which = BColorWhich::MenuItemText,
     .color = {.light = hex(0x262626), .dark = hex(0xDDDDDD)}},
    // the title in the title bar, active and inactive
    {.which = BColorWhich::WindowText,
     .color = {.light = hex(0x1F1F1F), .dark = hex(0x9A9A9A)}},
    {.which = BColorWhich::WindowInactiveText,
     .color = {.light = hex(0x858585), .dark = hex(0x5F5F5F)}},
    // the window's outline (light: black at 20 % on white)
    {.which = BColorWhich::WindowBorder,
     .color = {.light = hex(0xCCCCCC), .dark = hex(0x525554)}},
    {.which = BColorWhich::WindowInactiveBorder,
     .color = {.light = hex(0xCCCCCC), .dark = hex(0x525554)}},
    // controls: the push button's surface, the separator as border
    {.which = BColorWhich::ControlBackground,
     .color = {.light = hex(0xEBEBEB), .dark = hex(0x303030)}},
    {.which = BColorWhich::ControlBorder,
     .color = {.light = hex(0xE6E6E6), .dark = hex(0x343434)}},
    // the menu's material and its selected row
    {.which = BColorWhich::MenuBackground,
     .color = {.light = hex(0xF8FBF9), .dark = hex(0x282C2B)}},
    {.which = BColorWhich::MenuSelectedBackground,
     .color = {.light = hex(0x1881EF), .dark = hex(0x246CD9)}},
    {.which = BColorWhich::MenuSelectedBorder,
     .color = {.light = hex(0x1881EF), .dark = hex(0x246CD9)}},
    {.which = BColorWhich::MenuSelectedItemText,
     .color = {.light = hex(0xFFFFFF), .dark = hex(0xFFFFFF)}},
    // selected content
    {.which = BColorWhich::ListSelectedBackground,
     .color = {.light = hex(0x0064E1), .dark = hex(0x0059D1)}},
    {.which = BColorWhich::ListSelectedItemText,
     .color = {.light = hex(0xFFFFFF), .dark = hex(0xFFFFFF)}},
    // the accent: check boxes and switches on, progress, focus
    {.which = BColorWhich::ControlMark,
     .color = {.light = hex(0x0077F9), .dark = hex(0x067DFF)}},
    {.which = BColorWhich::StatusBar,
     .color = {.light = hex(0x007AFF), .dark = hex(0x007AFF)}},
    {.which = BColorWhich::ControlHighlight,
     .color = {.light = hex(0x007AFF), .dark = hex(0x007AFF)}},
    {.which = BColorWhich::KeyboardNavigation,
     .color = {.light = hex(0x0067F4), .dark = hex(0x1AA9FF)}},
    // links
    {.which = BColorWhich::LinkText,
     .color = {.light = hex(0x0068DA), .dark = hex(0x419CFF)}},
});

// The roles another accent color takes as it is. Of macOS's own accents
// (find_system_accent()) the selected row and the keyboard focus take the
// tones macOS derives instead; not measured: how macOS colors check boxes,
// progress and the menu's selection with another accent
constexpr auto accent_roles = std::to_array<BColorWhich>({
    BColorWhich::ControlMark,
    BColorWhich::StatusBar,
    BColorWhich::ControlHighlight,
    BColorWhich::KeyboardNavigation,
    BColorWhich::ListSelectedBackground,
    BColorWhich::MenuSelectedBackground,
    BColorWhich::MenuSelectedBorder,
});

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
