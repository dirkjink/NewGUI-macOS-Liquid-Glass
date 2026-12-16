// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT
#pragma once

// The colors of docs/mac-look-measurements.md, light and dark, for the look and
// its window frame.

#include <libngui/gfx/color.hpp>
#include <libngui/look/palette.hpp>

#include <cstdint>
#include <iterator>

namespace maclook::details {

/// A color of the macOS look in light and in dark mode; the palette's
/// brightness (Palette::is_dark()) chooses.
struct Shade {
  /// In light mode.
  ngui::gfx::Color light;
  /// In dark mode.
  ngui::gfx::Color dark;

  /// The color for \a palette.
  [[nodiscard]] ngui::gfx::Color for_palette(
      const ngui::look::Palette& palette) const {
    return palette.is_dark() ? dark : light;
  }
};

/// The color 0xRRGGBB at \a alpha.
constexpr ngui::gfx::Color hex(std::uint32_t rgb, float alpha = 1.0F) {
  return ngui::gfx::Color::from_rgba8(static_cast<std::uint8_t>(rgb >> 16),
                                      static_cast<std::uint8_t>(rgb >> 8),
                                      static_cast<std::uint8_t>(rgb), 255)
      .with_alpha(alpha);
}

/// One of macOS's accent colors as macOS 26 reports it, and the tones it
/// derives from it (docs/mac-look-measurements.md section 3, "System accent
/// color"; mac-reference/accent-colors.txt, measured on macOS 26.7.3 with
/// tools/mac-reference/AccentColors.swift, sRGB as NewGUI reads it).
struct SystemAccent {
  /// NSColor.controlAccentColor, what NewGUI hands
  /// the look (Application's accent color).
  Shade accent;
  /// selectedContentBackgroundColor: a selected row
  /// with the focus.
  Shade selection;
  /// keyboardFocusIndicatorColor, drawn at half
  /// opacity (the focus ring).
  Shade focus;
  /// selectedTextBackgroundColor.
  Shade text_selection;
};

/// macOS's accent colors: blue (also "multicolor", the default), purple,
/// pink, red, orange, yellow, green, graphite.
inline constexpr auto system_accents = std::to_array<SystemAccent>({
    {.accent = {.light = hex(0x007AFF), .dark = hex(0x007AFF)},
     .selection = {.light = hex(0x0064E1), .dark = hex(0x0059D1)},
     .focus = {.light = hex(0x0067F4), .dark = hex(0x1AA9FF)},
     .text_selection = {.light = hex(0xB3D7FF), .dark = hex(0x3F638B)}},
    {.accent = {.light = hex(0x953D96), .dark = hex(0xA550A7)},
     .selection = {.light = hex(0x7D2A7E), .dark = hex(0x803482)},
     .focus = {.light = hex(0x842685), .dark = hex(0xDC78DE)},
     .text_selection = {.light = hex(0xDFC5E0), .dark = hex(0x705771)}},
    {.accent = {.light = hex(0xF74F9E), .dark = hex(0xF74F9E)},
     .selection = {.light = hex(0xD93B86), .dark = hex(0xC93379)},
     .focus = {.light = hex(0xEC398D), .dark = hex(0xFF77D4)},
     .text_selection = {.light = hex(0xFDCBE2), .dark = hex(0x89576E)}},
    {.accent = {.light = hex(0xE0383E), .dark = hex(0xFF5257)},
     .selection = {.light = hex(0xC4262B), .dark = hex(0xD13539)},
     .focus = {.light = hex(0xD32127), .dark = hex(0xFF7A80)},
     .text_selection = {.light = hex(0xF6C4C5), .dark = hex(0x8B5759)}},
    {.accent = {.light = hex(0xF7821B), .dark = hex(0xF7821B)},
     .selection = {.light = hex(0xD96B0A), .dark = hex(0xC96003)},
     .focus = {.light = hex(0xEC7002), .dark = hex(0xFFB33A)},
     .text_selection = {.light = hex(0xFDDABB), .dark = hex(0x896647)}},
    {.accent = {.light = hex(0xFFC726), .dark = hex(0xFFC600)},
     .selection = {.light = hex(0xE1AC15), .dark = hex(0xD19E00)},
     .focus = {.light = hex(0xF4B90E), .dark = hex(0xFFFF1A)},
     .text_selection = {.light = hex(0xFFEEBE), .dark = hex(0x8B7A3F)}},
    {.accent = {.light = hex(0x62BA46), .dark = hex(0x62BA46)},
     .selection = {.light = hex(0x4DA033), .dark = hex(0x43932A)},
     .focus = {.light = hex(0x4EAB30), .dark = hex(0x8DF56C)},
     .text_selection = {.light = hex(0xD0EAC8), .dark = hex(0x5C7654)}},
    {.accent = {.light = hex(0x989898), .dark = hex(0x8C8C8C)},
     .selection = {.light = hex(0x808080), .dark = hex(0x696969)},
     .focus = {.light = hex(0x99999E), .dark = hex(0xC3C3C3)},
     .text_selection = {.light = hex(0xE0E0E0), .dark = hex(0x696969)}},
});

/// macOS's blue, the default accent, whose tones the look's palette has.
inline constexpr const SystemAccent& blue_system_accent = system_accents[0];

/// The macOS accent \a color is, in light or dark mode, or nullptr for a
/// color macOS does not offer (another system's accent).
constexpr const SystemAccent* find_system_accent(
    const ngui::gfx::Color& color) {
  for (const SystemAccent& system : system_accents) {
    if (system.accent.light == color || system.accent.dark == color) {
      return &system;
    }
  }
  return nullptr;
}

}  // namespace maclook::details
