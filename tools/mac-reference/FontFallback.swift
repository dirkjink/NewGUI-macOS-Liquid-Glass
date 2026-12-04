// Which font macOS takes for characters the bundled fonts lack, and which
// tables its file has: the fonts CoreText's cascade gives (as NewGUI's
// CoreTextSource asks it: CTFontCreateForStringWithLanguage() from the
// system font, in the user's first language), each with the tables of every
// face of its file. A face without "glyf", "CFF " or "CFF2" has no outlines
// that FreeType (and so Skia) can draw. Only reads; prints to stdout.

import CoreText
import Foundation

let characters = ["→", "日", "本", "語", "漢", "字", "한", "국", "ไ", "Ε", "ש", "م"]
let language = (CFLocaleCopyPreferredLanguages() as? [String])?.first ?? "en"

print("macOS", ProcessInfo.processInfo.operatingSystemVersionString)
print("language", language)
print()

let base = CTFontCreateUIFontForLanguage(.system, 12, nil)!
var files: [String] = []
for character in characters {
	let font = CTFontCreateForStringWithLanguage(base, character as CFString,
		CFRange(location: 0, length: character.utf16.count), language as CFString)
	let name = CTFontCopyPostScriptName(font) as String
	let path = (CTFontCopyAttribute(font, kCTFontURLAttribute) as? URL)?.path ?? "(no file)"
	var units = Array(character.utf16)
	var glyphs = [CGGlyph](repeating: 0, count: units.count)
	let has = CTFontGetGlyphsForCharacters(font, &units, &glyphs, units.count)
	print("\(character)\t\(name)\tglyph \(has ? String(glyphs[0]) : "none")\t\(path)")
	if path.hasPrefix("/") && !files.contains(path) {
		files.append(path)
	}
}

// The tables of each face of the font file at path (TrueType, OpenType or a
// collection).
func tables(of path: String) -> [[String]] {
	guard let data = FileManager.default.contents(atPath: path), data.count >= 12 else {
		return []
	}
	let bytes = [UInt8](data)
	func u32(_ at: Int) -> Int {
		guard at + 4 <= bytes.count else { return 0 }
		return Int(bytes[at]) << 24 | Int(bytes[at + 1]) << 16 | Int(bytes[at + 2]) << 8
			| Int(bytes[at + 3])
	}
	func u16(_ at: Int) -> Int {
		guard at + 2 <= bytes.count else { return 0 }
		return Int(bytes[at]) << 8 | Int(bytes[at + 1])
	}
	var offsets = [0]
	if bytes.starts(with: Array("ttcf".utf8)) {
		let count = u32(8)
		offsets = (0..<count).map { u32(12 + 4 * $0) }
	}
	return offsets.map { offset in
		let count = u16(offset + 4)
		return (0..<count).compactMap { k in
			let at = offset + 12 + 16 * k
			guard at + 4 <= bytes.count else { return nil }
			return String(decoding: bytes[at..<at + 4], as: UTF8.self)
		}
	}
}

for path in files {
	print()
	let faces = tables(of: path)
	print(path, "-", faces.count, "face(s)")
	// faces with the same tables once, with their indices
	var seen: [String: [Int]] = [:]
	var order: [String] = []
	for (index, face) in faces.enumerated() {
		let key = face.joined(separator: " ")
		if seen[key] == nil {
			order.append(key)
		}
		seen[key, default: []].append(index)
	}
	for key in order {
		let outlines = ["glyf", "CFF ", "CFF2"].contains { key.contains($0) }
		print("  faces \(seen[key]!.map(String.init).joined(separator: ",")):",
			outlines ? "outlines" : "NO glyf/CFF outlines")
		print("   ", key)
	}
}
