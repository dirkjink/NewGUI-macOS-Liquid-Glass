// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

#include <libmaclook/mac_look.hpp>

#include <libmaclook/private/mac_colors.hpp>

#include <libngui/gfx/color.hpp>
#include <libngui/look/palette.hpp>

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
  look::ColorRole which;
  Shade color;
};

constexpr auto palette_roles = std::to_array<Role>({
    // the window, and the documents, lists and title bars on it
    {.which = look::ColorRole::panel_background,
     .color = {.light = hex(0xFFFFFF), .dark = hex(0x1E1E1E)}},
    {.which = look::ColorRole::document_background,
     .color = {.light = hex(0xFFFFFF), .dark = hex(0x1E1E1E)}},
    {.which = look::ColorRole::list_background,
     .color = {.light = hex(0xFFFFFF), .dark = hex(0x1E1E1E)}},
    {.which = look::ColorRole::window_tab,
     .color = {.light = hex(0xFFFFFF), .dark = hex(0x1E1E1E)}},
    {.which = look::ColorRole::window_inactive_tab,
     .color = {.light = hex(0xFFFFFF), .dark = hex(0x1E1E1E)}},
    // text, and the controls' text at 85 %
    {.which = look::ColorRole::panel_text,
     .color = {.light = hex(0x000000), .dark = hex(0xFFFFFF)}},
    {.which = look::ColorRole::document_text,
     .color = {.light = hex(0x000000), .dark = hex(0xFFFFFF)}},
    {.which = look::ColorRole::list_item_text,
     .color = {.light = hex(0x000000), .dark = hex(0xFFFFFF)}},
    {.which = look::ColorRole::control_text,
     .color = {.light = hex(0x262626), .dark = hex(0xDDDDDD)}},
    {.which = look::ColorRole::menu_item_text,
     .color = {.light = hex(0x262626), .dark = hex(0xDDDDDD)}},
    // the title in the title bar, active and inactive
    {.which = look::ColorRole::window_text,
     .color = {.light = hex(0x1F1F1F), .dark = hex(0x9A9A9A)}},
    {.which = look::ColorRole::window_inactive_text,
     .color = {.light = hex(0x858585), .dark = hex(0x5F5F5F)}},
    // the window's outline (light: black at 20 % on white)
    {.which = look::ColorRole::window_border,
     .color = {.light = hex(0xCCCCCC), .dark = hex(0x525554)}},
    {.which = look::ColorRole::window_inactive_border,
     .color = {.light = hex(0xCCCCCC), .dark = hex(0x525554)}},
    // controls: the push button's surface, the separator as border
    {.which = look::ColorRole::control_background,
     .color = {.light = hex(0xEBEBEB), .dark = hex(0x303030)}},
    {.which = look::ColorRole::control_border,
     .color = {.light = hex(0xE6E6E6), .dark = hex(0x343434)}},
    // the menu's material and its selected row
    {.which = look::ColorRole::menu_background,
     .color = {.light = hex(0xF8FBF9), .dark = hex(0x282C2B)}},
    {.which = look::ColorRole::menu_selected_background,
     .color = {.light = hex(0x1881EF), .dark = hex(0x246CD9)}},
    {.which = look::ColorRole::menu_selected_border,
     .color = {.light = hex(0x1881EF), .dark = hex(0x246CD9)}},
    {.which = look::ColorRole::menu_selected_item_text,
     .color = {.light = hex(0xFFFFFF), .dark = hex(0xFFFFFF)}},
    // selected content
    {.which = look::ColorRole::list_selected_background,
     .color = {.light = hex(0x0064E1), .dark = hex(0x0059D1)}},
    {.which = look::ColorRole::list_selected_item_text,
     .color = {.light = hex(0xFFFFFF), .dark = hex(0xFFFFFF)}},
    // the accent: check boxes and switches on, progress, focus
    {.which = look::ColorRole::control_mark,
     .color = {.light = hex(0x0077F9), .dark = hex(0x067DFF)}},
    {.which = look::ColorRole::status_bar,
     .color = {.light = hex(0x007AFF), .dark = hex(0x007AFF)}},
    {.which = look::ColorRole::control_highlight,
     .color = {.light = hex(0x007AFF), .dark = hex(0x007AFF)}},
    {.which = look::ColorRole::keyboard_navigation,
     .color = {.light = hex(0x0067F4), .dark = hex(0x1AA9FF)}},
    // links
    {.which = look::ColorRole::link_text,
     .color = {.light = hex(0x0068DA), .dark = hex(0x419CFF)}},
});

// The roles another accent color takes as it is. Of macOS's own accents
// (find_system_accent()) the selected row and the keyboard focus take the
// tones macOS derives instead; not measured: how macOS colors check boxes,
// progress and the menu's selection with another accent
constexpr auto accent_roles = std::to_array<look::ColorRole>({
    look::ColorRole::control_mark,
    look::ColorRole::status_bar,
    look::ColorRole::control_highlight,
    look::ColorRole::keyboard_navigation,
    look::ColorRole::list_selected_background,
    look::ColorRole::menu_selected_background,
    look::ColorRole::menu_selected_border,
});

}  // namespace

look::Palette mac_palette(bool dark, const std::optional<gfx::Color>& accent) {
  // Haiku's colors for the roles not measured (tool tips, the desktop,
  // shine and shadow, scroll bar thumbs, link states, success, failure)
  look::Palette palette =
      dark ? look::Palette::dark() : look::Palette::get_default();
  for (const Role& role : palette_roles) {
    palette.set(role.which, dark ? role.color.dark : role.color.light);
  }
  if (!accent.has_value()) {
    return palette;
  }
  // macOS's blue: the measured colors, which are macOS's tones of it
  const SystemAccent* system = details::find_system_accent(*accent);
  if (system == &details::blue_system_accent) {
    return palette;
  }
  for (const look::ColorRole which : accent_roles) {
    palette.set(which, *accent);
  }
  if (system != nullptr) {
    palette.set(look::ColorRole::list_selected_background,
                dark ? system->selection.dark : system->selection.light);
    palette.set(look::ColorRole::keyboard_navigation,
                dark ? system->focus.dark : system->focus.light);
  }
  return palette;
}

}  // namespace maclook
