// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT
#pragma once

/// \file
/// \brief The macOS look (Liquid Glass, macOS 26) for NewGUI: its id, the
/// look, its registration and its palette.

#include <libmaclook/export.hpp>

#include <libngui/ControlLook.hpp>
#include <libngui/LookRegistry.hpp>
#include <libngui/Palette.hpp>
#include <libngui/gfx/Color.hpp>

#include <memory>
#include <optional>
#include <string_view>

namespace maclook {

/// \brief The id of the macOS look in a LookRegistry.
inline constexpr std::string_view mac_look_id = "mac-liquid-glass";

/// \brief The macOS look (Liquid Glass, macOS 26), id "mac-liquid-glass".
///
/// The id names Apple's design generation, not a macOS version: later macOS
/// versions with small changes are measured into this look (LookInfo's
/// version rises), a new design of Apple's becomes a look of its own.
///
/// The measurements it follows are in docs/mac-look-measurements.md. Until a
/// part of it is drawn in the macOS style, it draws that part as NewGUI's flat
/// look does (ngui::CreateFlatLook()), so it needs conformance level C2 for
/// the flat look's linear gradients.
/// \return A new instance of the look; it holds no state and may be shared.
LIBMACLOOK_EXPORT std::shared_ptr<const ngui::ControlLook> create_mac_look();

/// \brief Registers the macOS look in \p registry under mac_look_id.
/// \param registry The registry that offers the look by its id.
/// \return False if the id is taken (ngui::LookRegistry::Register()).
LIBMACLOOK_EXPORT bool register_mac_look(ngui::LookRegistry& registry);

/// \brief The system colors of macOS 26, light or dark.
///
/// The colors are those of docs/mac-look-measurements.md, sections 3 and 4:
/// the window's and the
/// documents' white or #1E1E1E, macOS's text, control, menu, selection, link
/// and accent colors. Roles macOS was not measured for keep Haiku's color. With
/// an \p accent: macOS's blue keeps these colors; another of macOS's accent
/// colors (as NSColor.controlAccentColor reports it) is taken by the accent
/// roles (check marks, progress, the menu's selection), while the selected rows
/// and the keyboard focus take the tones macOS derives from it; any other color
/// (another system's accent) is taken by all accent roles as it is.
///
/// The macOS look supplies these as its colors (ControlLook::Colors(),
/// NewGUI specification 18.10): while it is the application's look, they
/// are the application's palette.
/// \param dark True for the colors of dark mode, false for light mode.
/// \param accent The system's accent color, if the application knows it.
/// \return The palette with macOS's colors.
LIBMACLOOK_EXPORT ngui::Palette mac_palette(
    bool dark, const std::optional<ngui::gfx::Color>& accent = std::nullopt);

}  // namespace maclook
