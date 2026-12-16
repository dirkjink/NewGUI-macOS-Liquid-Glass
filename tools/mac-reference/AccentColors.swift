// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT
//
// The system's accent color and the colors macOS derives from it, light and
// dark, as NewGUI reads them: NSColor in sRGB, each component rounded to a
// byte (external/NewGUI/libngui/libngui/platform/sdl3/cocoa_accent.mm). Prints a Markdown
// table for docs/mac-look-measurements.md, section 3.
//
// Usage: swift tools/mac-reference/AccentColors.swift

import AppKit

func byte(_ component: CGFloat) -> Int {
	Int((min(max(Double(component), 0), 1) * 255).rounded())
}

func describe(_ color: NSColor) -> String {
	guard let rgb = color.usingColorSpace(.sRGB) else {
		return "–"
	}
	var text = String(format: "#%02X%02X%02X", byte(rgb.redComponent), byte(rgb.greenComponent),
		byte(rgb.blueComponent))
	if rgb.alphaComponent < 1 {
		text += String(format: " %.0f %%", rgb.alphaComponent * 100)
	}
	return text
}

let colors: [(String, NSColor)] = [
	("controlAccentColor (what NewGUI reads)", .controlAccentColor),
	("selectedContentBackgroundColor (list selection)", .selectedContentBackgroundColor),
	("unemphasizedSelectedContentBackgroundColor (selection without focus)",
		.unemphasizedSelectedContentBackgroundColor),
	("keyboardFocusIndicatorColor (focus ring)", .keyboardFocusIndicatorColor),
	("selectedTextBackgroundColor (text selection)", .selectedTextBackgroundColor),
	("linkColor (link)", .linkColor),
]

func resolved(_ name: NSAppearance.Name) -> [String] {
	var values: [String] = []
	NSAppearance(named: name)!.performAsCurrentDrawingAppearance {
		values = colors.map { describe($0.1) }
	}
	return values
}

let setting = UserDefaults.standard.object(forKey: "AppleAccentColor")
	.map { "\($0)" } ?? "not set (Multicolor)"
print("AppleAccentColor: \(setting)")
print("macOS: \(ProcessInfo.processInfo.operatingSystemVersionString)")
print("")
let light = resolved(.aqua)
let dark = resolved(.darkAqua)
print("| Color | Light | Dark |")
print("|---|---|---|")
for (index, entry) in colors.enumerated() {
	print("| \(entry.0) | \(light[index]) | \(dark[index]) |")
}
