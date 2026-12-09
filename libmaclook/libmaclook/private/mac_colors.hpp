/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */
#pragma once


// The colors of docs/mac-look-measurements.md, light and dark, for the look and its
// window frame.


#include <cstdint>
#include <iterator>

#include <libngui/Palette.hpp>
#include <libngui/gfx/Color.hpp>


namespace maclook {


/*!	A color of the macOS look in light and in dark mode; the palette's
	brightness (Palette::IsDark()) chooses. */
struct Shade {
	ngui::gfx::Color	light;	/*!< In light mode. */
	ngui::gfx::Color	dark;	/*!< In dark mode. */

	/*!	The color for \a palette. */
	ngui::gfx::Color For(const ngui::Palette& palette) const
	{
		return palette.IsDark() ? dark : light;
	}
};


/*!	The color 0xRRGGBB at \a alpha. */
constexpr ngui::gfx::Color
Hex(std::uint32_t rgb, float alpha = 1.0f)
{
	return ngui::gfx::Color::FromRgba8(static_cast<std::uint8_t>(rgb >> 16),
		static_cast<std::uint8_t>(rgb >> 8), static_cast<std::uint8_t>(rgb), 255)
		.WithAlpha(alpha);
}


/*!	One of macOS's accent colors as macOS 26 reports it, and the tones it
	derives from it (docs/mac-look-measurements.md section 3, "System accent
	color"; mac-reference/accent-colors.txt, measured on macOS 26.7.3 with
	tools/mac-reference/AccentColors.swift, sRGB as NewGUI reads it). */
struct SystemAccent {
	Shade	accent;			/*!< NSColor.controlAccentColor, what NewGUI hands
								the look (BApplication's accent color). */
	Shade	selection;		/*!< selectedContentBackgroundColor: a selected row
								with the focus. */
	Shade	focus;			/*!< keyboardFocusIndicatorColor, drawn at half
								opacity (the focus ring). */
	Shade	textSelection;	/*!< selectedTextBackgroundColor. */
};


/*!	macOS's accent colors: blue (also "multicolor", the default), purple,
	pink, red, orange, yellow, green, graphite. */
inline constexpr SystemAccent system_accents[] = {
	{{Hex(0x007AFF), Hex(0x007AFF)}, {Hex(0x0064E1), Hex(0x0059D1)},
		{Hex(0x0067F4), Hex(0x1AA9FF)}, {Hex(0xB3D7FF), Hex(0x3F638B)}},
	{{Hex(0x953D96), Hex(0xA550A7)}, {Hex(0x7D2A7E), Hex(0x803482)},
		{Hex(0x842685), Hex(0xDC78DE)}, {Hex(0xDFC5E0), Hex(0x705771)}},
	{{Hex(0xF74F9E), Hex(0xF74F9E)}, {Hex(0xD93B86), Hex(0xC93379)},
		{Hex(0xEC398D), Hex(0xFF77D4)}, {Hex(0xFDCBE2), Hex(0x89576E)}},
	{{Hex(0xE0383E), Hex(0xFF5257)}, {Hex(0xC4262B), Hex(0xD13539)},
		{Hex(0xD32127), Hex(0xFF7A80)}, {Hex(0xF6C4C5), Hex(0x8B5759)}},
	{{Hex(0xF7821B), Hex(0xF7821B)}, {Hex(0xD96B0A), Hex(0xC96003)},
		{Hex(0xEC7002), Hex(0xFFB33A)}, {Hex(0xFDDABB), Hex(0x896647)}},
	{{Hex(0xFFC726), Hex(0xFFC600)}, {Hex(0xE1AC15), Hex(0xD19E00)},
		{Hex(0xF4B90E), Hex(0xFFFF1A)}, {Hex(0xFFEEBE), Hex(0x8B7A3F)}},
	{{Hex(0x62BA46), Hex(0x62BA46)}, {Hex(0x4DA033), Hex(0x43932A)},
		{Hex(0x4EAB30), Hex(0x8DF56C)}, {Hex(0xD0EAC8), Hex(0x5C7654)}},
	{{Hex(0x989898), Hex(0x8C8C8C)}, {Hex(0x808080), Hex(0x696969)},
		{Hex(0x99999E), Hex(0xC3C3C3)}, {Hex(0xE0E0E0), Hex(0x696969)}},
};


/*!	macOS's blue, the default accent, whose tones the look's palette has. */
inline constexpr const SystemAccent& blue_system_accent = system_accents[0];


/*!	The macOS accent \a color is, in light or dark mode, or nullptr for a
	color macOS does not offer (another system's accent). */
constexpr const SystemAccent*
FindSystemAccent(const ngui::gfx::Color& color)
{
	for (const SystemAccent& system : system_accents) {
		if (system.accent.light == color || system.accent.dark == color)
			return &system;
	}
	return nullptr;
}


} // namespace maclook
