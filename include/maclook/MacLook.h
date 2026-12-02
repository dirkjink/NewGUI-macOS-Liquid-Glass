/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */
#pragma once


#include <memory>
#include <string_view>

#include <ngui/ControlLook.h>
#include <ngui/LookRegistry.h>


namespace maclook {


/*!	The id of the macOS look in a LookRegistry. */
inline constexpr std::string_view kMacLookId = "mac";


/*!	The macOS look (Liquid Glass, macOS 26), id "mac".

	The measurements it follows are in docs/mac-look-masse.md. Until a part
	of it is drawn in the macOS style, it draws that part as NewGUI's flat
	look does (ngui::CreateFlatLook()), so it needs conformance level C2 for
	the flat look's linear gradients.
*/
std::shared_ptr<const ngui::ControlLook> CreateMacLook();


/*!	Registers the macOS look in \a registry under kMacLookId; false if the
	id is taken (ngui::LookRegistry::Register()). */
bool RegisterMacLook(ngui::LookRegistry& registry);


} // namespace maclook
