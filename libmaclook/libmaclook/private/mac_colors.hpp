// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT
#pragma once

// The colors of docs/mac-look-measurements.md, light and dark, for the look and
// its window frame.

#include <libngui/Palette.hpp>
#include <libngui/gfx/Color.hpp>

#include <cstdint>
#include <iterator>

namespace maclook::details {

/// A color of the macOS look in light and in dark mode; the palette's
/// brightness (Palette::IsDark()) chooses.
struct Shade {
  /// In light mode.
  ngui::gfx::Color light;
  /// In dark mode.
  ngui::gfx::Color dark;

  /// The color for \a palette.
  ngui::gfx::Color for_palette(const ngui::Palette& palette) const {
    return palette.IsDark() ? dark : light;
  }
};

/// The color 0xRRGGBB at \a alpha.
constexpr ngui::gfx::Color hex(std::uint32_t rgb, float alpha = 1.0f) {
  return ngui::gfx::Color::FromRgba8(static_cast<std::uint8_t>(rgb >> 16),
                                     static_cast<std::uint8_t>(rgb >> 8),
                                     static_cast<std::uint8_t>(rgb), 255)
      .WithAlpha(alpha);
}

/// One of macOS's accent colors as macOS 26 reports it, and the tones it
/// derives from it (docs/mac-look-measurements.md section 3, "System accent
/// color"; mac-reference/accent-colors.txt, measured on macOS 26.7.3 with
/// tools/mac-reference/AccentColors.swift, sRGB as NewGUI reads it).
struct SystemAccent {
  /// NSColor.controlAccentColor, what NewGUI hands
  /// the look (BApplication's accent color).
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
inline constexpr SystemAccent system_accents[] = {
    {{hex(0x007AFF), hex(0x007AFF)},
     {hex(0x0064E1), hex(0x0059D1)},
     {hex(0x0067F4), hex(0x1AA9FF)},
     {hex(0xB3D7FF), hex(0x3F638B)}},
    {{hex(0x953D96), hex(0xA550A7)},
     {hex(0x7D2A7E), hex(0x803482)},
     {hex(0x842685), hex(0xDC78DE)},
     {hex(0xDFC5E0), hex(0x705771)}},
    {{hex(0xF74F9E), hex(0xF74F9E)},
     {hex(0xD93B86), hex(0xC93379)},
     {hex(0xEC398D), hex(0xFF77D4)},
     {hex(0xFDCBE2), hex(0x89576E)}},
    {{hex(0xE0383E), hex(0xFF5257)},
     {hex(0xC4262B), hex(0xD13539)},
     {hex(0xD32127), hex(0xFF7A80)},
     {hex(0xF6C4C5), hex(0x8B5759)}},
    {{hex(0xF7821B), hex(0xF7821B)},
     {hex(0xD96B0A), hex(0xC96003)},
     {hex(0xEC7002), hex(0xFFB33A)},
     {hex(0xFDDABB), hex(0x896647)}},
    {{hex(0xFFC726), hex(0xFFC600)},
     {hex(0xE1AC15), hex(0xD19E00)},
     {hex(0xF4B90E), hex(0xFFFF1A)},
     {hex(0xFFEEBE), hex(0x8B7A3F)}},
    {{hex(0x62BA46), hex(0x62BA46)},
     {hex(0x4DA033), hex(0x43932A)},
     {hex(0x4EAB30), hex(0x8DF56C)},
     {hex(0xD0EAC8), hex(0x5C7654)}},
    {{hex(0x989898), hex(0x8C8C8C)},
     {hex(0x808080), hex(0x696969)},
     {hex(0x99999E), hex(0xC3C3C3)},
     {hex(0xE0E0E0), hex(0x696969)}},
};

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
