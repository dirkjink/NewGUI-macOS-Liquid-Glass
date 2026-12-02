/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */
#pragma once


// The colors of docs/mac-look-masse.md, light and dark, for the look and its
// window frame.


#include <cstdint>

#include <ngui/Palette.h>
#include <ngui/gfx/Color.h>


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


} // namespace maclook
