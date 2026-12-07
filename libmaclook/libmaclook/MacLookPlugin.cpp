/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


// The macOS look as a look plugin (NewGUI specification 18.6), for
// ngui::LookRegistry::LoadPlugin(): the same look as CreateMacLook(), made
// with new, as NGUI_LOOK_PLUGIN() asks.


#include <libngui/LookPlugin.hpp>

#include <libmaclook/private/MacControlLook.hpp>


namespace {


ngui::ControlLook*
CreatePluginLook()
{
	return new maclook::MacControlLook();
}


} // namespace


NGUI_LOOK_PLUGIN(CreatePluginLook)
