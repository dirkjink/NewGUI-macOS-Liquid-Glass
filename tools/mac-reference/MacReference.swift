// Renders native AppKit controls to PNG files and prints their metrics, as
// reference for the "mac-liquid-glass" look. Internal comparison only: the images are
// not part of the toolkit and not to be shipped.
//
// Build and run: tools/mac-reference/run.sh [output directory]

import AppKit

let outDir = CommandLine.arguments.count > 1 ? CommandLine.arguments[1] : "build/mac-reference"
try? FileManager.default.createDirectory(atPath: outDir, withIntermediateDirectories: true)

let app = NSApplication.shared
app.setActivationPolicy(.regular)
app.finishLaunching()

// paints the window background under the control, as a window would
final class Host: NSView {
	override func draw(_ dirtyRect: NSRect) {
		NSColor.windowBackgroundColor.setFill()
		dirtyRect.fill()
	}
}

struct Item {
	let name: String
	// where a mouse button is held down while rendering, as a fraction of the control
	var pressAt: NSPoint? = nil
	// the table has the keyboard focus unless this is false
	var focused = true
	// the control itself gets the keyboard focus (its focus ring)
	var focusControl = false
	// a color well is active (its picker open)
	var active = false
	let make: () -> NSView
}

func button(_ title: String, style: NSButton.BezelStyle = .rounded) -> NSButton {
	let b = NSButton(title: title, target: nil, action: nil)
	b.bezelStyle = style
	return b
}

func checkbox(_ state: NSControl.StateValue, enabled: Bool = true) -> NSButton {
	let b = NSButton(checkboxWithTitle: "Check", target: nil, action: nil)
	b.allowsMixedState = true
	b.state = state
	b.isEnabled = enabled
	return b
}

func slider(width: CGFloat, height: CGFloat, ticks: Int = 0, vertical: Bool = false) -> NSSlider {
	let s = NSSlider(value: 40, minValue: 0, maxValue: 100, target: nil, action: nil)
	s.numberOfTickMarks = ticks
	s.isVertical = vertical
	s.frame.size = NSSize(width: width, height: height)
	return s
}

func scroller(vertical: Bool) -> NSScroller {
	let thickness = NSScroller.scrollerWidth(for: .regular, scrollerStyle: .legacy)
	let s = NSScroller(frame: NSRect(x: 0, y: 0, width: vertical ? thickness : 120,
		height: vertical ? 120 : thickness))
	s.scrollerStyle = .legacy
	s.knobProportion = 0.4
	s.doubleValue = 0.3
	s.isEnabled = true
	return s
}

// rows "Eins" to "Vier"; the data source is kept here because tables only hold it weakly
final class Rows: NSObject, NSTableViewDataSource, NSTableViewDelegate, NSOutlineViewDataSource,
	NSOutlineViewDelegate {
	final class Node {
		let title: String
		let children: [Node]
		init(_ title: String, _ children: [Node] = []) {
			self.title = title
			self.children = children
		}
	}
	let flat = ["Eins", "Zwei", "Drei", "Vier"]
	let sizes = ["1 KB", "2 KB", "3 KB", "4 KB"]
	let tree = [
		Node("Eins", [Node("Eins A"), Node("Eins B")]),
		Node("Zwei", [Node("Zwei A"), Node("Zwei B")]),
		Node("Drei"), Node("Vier"),
	]

	func numberOfRows(in tableView: NSTableView) -> Int { flat.count }

	func tableView(_ tableView: NSTableView, viewFor tableColumn: NSTableColumn?, row: Int) -> NSView? {
		let text = tableColumn?.identifier.rawValue == "size" ? sizes[row] : flat[row]
		return cell(text)
	}

	func outlineView(_ outlineView: NSOutlineView, numberOfChildrenOfItem item: Any?) -> Int {
		(item as? Node)?.children.count ?? tree.count
	}
	func outlineView(_ outlineView: NSOutlineView, child index: Int, ofItem item: Any?) -> Any {
		(item as? Node)?.children[index] ?? tree[index]
	}
	func outlineView(_ outlineView: NSOutlineView, isItemExpandable item: Any) -> Bool {
		!((item as? Node)?.children.isEmpty ?? true)
	}
	func outlineView(_ outlineView: NSOutlineView, viewFor tableColumn: NSTableColumn?, item: Any) -> NSView? {
		cell((item as? Node)?.title ?? "")
	}

	func cell(_ text: String) -> NSTableCellView {
		let view = NSTableCellView()
		let label = NSTextField(labelWithString: text)
		label.translatesAutoresizingMaskIntoConstraints = false
		view.addSubview(label)
		view.textField = label
		NSLayoutConstraint.activate([
			label.leadingAnchor.constraint(equalTo: view.leadingAnchor, constant: 2),
			label.trailingAnchor.constraint(equalTo: view.trailingAnchor, constant: -2),
			label.centerYAnchor.constraint(equalTo: view.centerYAnchor),
		])
		return view
	}
}
let rows = Rows()

func scrolled(_ table: NSTableView, width: CGFloat, height: CGFloat, header: Bool) -> NSScrollView {
	let v = NSScrollView(frame: NSRect(x: 0, y: 0, width: width, height: height))
	v.hasVerticalScroller = false
	v.borderType = .noBorder
	v.documentView = table
	table.headerView = header ? NSTableHeaderView() : nil
	table.dataSource = rows
	table.delegate = rows
	return v
}

func table(style: NSTableView.Style) -> NSScrollView {
	let t = NSTableView()
	t.style = style
	let c = NSTableColumn(identifier: NSUserInterfaceItemIdentifier("name"))
	c.width = 140
	t.addTableColumn(c)
	let v = scrolled(t, width: 160, height: 110, header: false)
	t.reloadData()
	t.selectRowIndexes(IndexSet(integer: 1), byExtendingSelection: false)
	return v
}

func columnTable() -> NSScrollView {
	let t = NSTableView()
	t.style = .inset
	for (id, title, width) in [("name", "Name", 110.0), ("size", "Größe", 90.0)] {
		let c = NSTableColumn(identifier: NSUserInterfaceItemIdentifier(id))
		c.title = title
		c.width = width
		c.sortDescriptorPrototype = NSSortDescriptor(key: id, ascending: true)
		t.addTableColumn(c)
	}
	let v = scrolled(t, width: 220, height: 120, header: true)
	t.sortDescriptors = [NSSortDescriptor(key: "name", ascending: true)]
	t.reloadData()
	t.selectRowIndexes(IndexSet(integer: 1), byExtendingSelection: false)
	return v
}

func outline(style: NSTableView.Style) -> NSScrollView {
	let o = NSOutlineView()
	o.style = style
	let c = NSTableColumn(identifier: NSUserInterfaceItemIdentifier("name"))
	c.width = 160
	o.addTableColumn(c)
	o.outlineTableColumn = c
	let v = scrolled(o, width: 180, height: 130, header: false)
	o.dataSource = rows
	o.delegate = rows
	o.reloadData()
	o.expandItem(rows.tree[0])
	// row 1 is the first child of "Eins"
	o.selectRowIndexes(IndexSet(integer: 1), byExtendingSelection: false)
	return v
}

func colorWell(_ style: NSColorWell.Style) -> NSColorWell {
	let w = NSColorWell(style: style)
	w.color = NSColor(srgbRed: 1, green: 0, blue: 0, alpha: 1)
	return w
}

let items: [Item] = [
	Item(name: "button") { button("Button") },
	Item(name: "button-default") {
		let b = button("Default")
		b.keyEquivalent = "\r"
		return b
	},
	Item(name: "button-disabled") {
		let b = button("Disabled")
		b.isEnabled = false
		return b
	},
	Item(name: "button-pressed") {
		let b = button("Pressed")
		b.highlight(true)
		return b
	},
	Item(name: "checkbox-off") { checkbox(.off) },
	Item(name: "checkbox-on") { checkbox(.on) },
	Item(name: "checkbox-mixed") { checkbox(.mixed) },
	Item(name: "checkbox-disabled") { checkbox(.on, enabled: false) },
	Item(name: "radio-off") {
		let b = NSButton(radioButtonWithTitle: "Radio", target: nil, action: nil)
		b.state = .off
		return b
	},
	Item(name: "radio-on") {
		let b = NSButton(radioButtonWithTitle: "Radio", target: nil, action: nil)
		b.state = .on
		return b
	},
	Item(name: "switch-on") {
		let s = NSSwitch()
		s.state = .on
		return s
	},
	Item(name: "switch-off") {
		let s = NSSwitch()
		s.state = .off
		return s
	},
	Item(name: "switch-disabled-on") {
		let s = NSSwitch()
		s.state = .on
		s.isEnabled = false
		return s
	},
	Item(name: "switch-disabled-off") {
		let s = NSSwitch()
		s.state = .off
		s.isEnabled = false
		return s
	},
	Item(name: "switch-pressed", pressAt: NSPoint(x: 0.5, y: 0.5)) {
		let s = NSSwitch()
		s.state = .on
		return s
	},
	Item(name: "switch-off-pressed", pressAt: NSPoint(x: 0.5, y: 0.5)) {
		let s = NSSwitch()
		s.state = .off
		return s
	},
	Item(name: "stepper-pressed-up", pressAt: NSPoint(x: 0.5, y: 0.75)) { NSStepper() },
	Item(name: "stepper-pressed-down", pressAt: NSPoint(x: 0.5, y: 0.25)) { NSStepper() },
	Item(name: "stepper-disabled") {
		let s = NSStepper()
		s.isEnabled = false
		return s
	},
	Item(name: "slider") { slider(width: 160, height: 24) },
	Item(name: "slider-ticks") { slider(width: 160, height: 32, ticks: 11) },
	Item(name: "slider-vertical") { slider(width: 24, height: 120, vertical: true) },
	Item(name: "popup") {
		let p = NSPopUpButton(frame: .zero, pullsDown: false)
		p.addItems(withTitles: ["First", "Second", "Third"])
		p.sizeToFit()
		return p
	},
	Item(name: "combo") {
		let c = NSComboBox(frame: NSRect(x: 0, y: 0, width: 140, height: 24))
		c.stringValue = "Combo"
		return c
	},
	Item(name: "textfield") {
		let t = NSTextField(string: "Text")
		t.frame.size = NSSize(width: 140, height: 22)
		return t
	},
	Item(name: "textfield-disabled") {
		let t = NSTextField(string: "Text")
		t.isEnabled = false
		t.frame.size = NSSize(width: 140, height: 22)
		return t
	},
	Item(name: "searchfield") {
		let t = NSSearchField(frame: NSRect(x: 0, y: 0, width: 160, height: 22))
		t.stringValue = "Search"
		return t
	},
	Item(name: "segmented") {
		let s = NSSegmentedControl(labels: ["One", "Two", "Three"], trackingMode: .selectOne,
			target: nil, action: nil)
		s.selectedSegment = 1
		return s
	},
	Item(name: "progress") {
		let p = NSProgressIndicator(frame: NSRect(x: 0, y: 0, width: 160, height: 12))
		p.style = .bar
		p.isIndeterminate = false
		p.doubleValue = 60
		return p
	},
	Item(name: "stepper") { NSStepper() },
	Item(name: "box") {
		let b = NSBox(frame: NSRect(x: 0, y: 0, width: 160, height: 80))
		b.title = "Group"
		return b
	},
	Item(name: "tabs") {
		let t = NSTabView(frame: NSRect(x: 0, y: 0, width: 220, height: 100))
		for n in ["One", "Two", "Three"] {
			let tab = NSTabViewItem(identifier: n)
			tab.label = n
			t.addTabViewItem(tab)
		}
		t.selectTabViewItem(at: 1)
		return t
	},
	Item(name: "scrollview") {
		let v = NSScrollView(frame: NSRect(x: 0, y: 0, width: 140, height: 140))
		v.scrollerStyle = .legacy
		v.hasVerticalScroller = true
		v.hasHorizontalScroller = true
		v.autohidesScrollers = false
		v.borderType = .bezelBorder
		v.documentView = NSView(frame: NSRect(x: 0, y: 0, width: 400, height: 400))
		v.verticalScroller?.knobProportion = 0.4
		v.verticalScroller?.doubleValue = 0.3
		return v
	},
	Item(name: "table-plain") { table(style: .plain) },
	Item(name: "table-inset") { table(style: .inset) },
	Item(name: "table-inset-unfocused", focused: false) { table(style: .inset) },
	Item(name: "table-columns") { columnTable() },
	Item(name: "outline-inset") { outline(style: .inset) },
	Item(name: "outline-sourcelist") { outline(style: .sourceList) },
	Item(name: "colorwell-default") { colorWell(.default) },
	Item(name: "colorwell-minimal") { colorWell(.minimal) },
	Item(name: "colorwell-expanded") { colorWell(.expanded) },
	// states the look draws by estimate (docs/mac-look-measurements.md, "Color well")
	Item(name: "colorwell-default-disabled") {
		let w = colorWell(.default)
		w.isEnabled = false
		return w
	},
	Item(name: "colorwell-minimal-disabled") {
		let w = colorWell(.minimal)
		w.isEnabled = false
		return w
	},
	Item(name: "colorwell-expanded-disabled") {
		let w = colorWell(.expanded)
		w.isEnabled = false
		return w
	},
	Item(name: "colorwell-default-active", active: true) { colorWell(.default) },
	Item(name: "colorwell-minimal-active", active: true) { colorWell(.minimal) },
	Item(name: "colorwell-expanded-active", active: true) { colorWell(.expanded) },
	Item(name: "colorwell-default-focused", focusControl: true) { colorWell(.default) },
	// the default button pressed and the focus ring (docs/mac-look-measurements.md)
	Item(name: "button-default-pressed") {
		let b = button("Default")
		b.keyEquivalent = "\r"
		b.highlight(true)
		return b
	},
	Item(name: "button-focused", focusControl: true) { button("Focused") },
	Item(name: "textfield-focused", focusControl: true) {
		let t = NSTextField(string: "Text")
		t.frame.size = NSSize(width: 140, height: 22)
		return t
	},
	// states not measured yet (docs/mac-look-measurements.md, "Still open"): check
	// box and radio button pressed (the mouse held down on them), the popup
	// button disabled, an inset table with two adjacent rows selected
	Item(name: "checkbox-on-pressed", pressAt: NSPoint(x: 0.5, y: 0.5)) { checkbox(.on) },
	Item(name: "checkbox-off-pressed", pressAt: NSPoint(x: 0.5, y: 0.5)) { checkbox(.off) },
	Item(name: "radio-on-pressed", pressAt: NSPoint(x: 0.5, y: 0.5)) {
		let b = NSButton(radioButtonWithTitle: "Radio", target: nil, action: nil)
		b.state = .on
		return b
	},
	Item(name: "popup-disabled") {
		let p = NSPopUpButton(frame: .zero, pullsDown: false)
		p.addItems(withTitles: ["First", "Second", "Third"])
		p.sizeToFit()
		p.isEnabled = false
		return p
	},
	Item(name: "table-inset-multi") {
		let v = table(style: .inset)
		if let t = v.documentView as? NSTableView {
			t.allowsMultipleSelection = true
			t.selectRowIndexes(IndexSet(integersIn: 1...2), byExtendingSelection: false)
		}
		return v
	},
	Item(name: "separator") {
		let b = NSBox(frame: NSRect(x: 0, y: 0, width: 120, height: 1))
		b.boxType = .separator
		return b
	},
]

let appearances: [(String, NSAppearance.Name)] = [("light", .aqua), ("dark", .darkAqua)]
let pad: CGFloat = 12
var metrics: [String] = []

func writePng(_ rep: NSBitmapImageRep, to path: String) {
	if let data = rep.representation(using: .png, properties: [:]) {
		try? data.write(to: URL(fileURLWithPath: path))
	}
}

var written = 0
for (appName, name) in appearances {
	let appearance = NSAppearance(named: name)!
	for item in items {
		let control = item.make()
		if let c = control as? NSControl, c.frame.size == .zero { c.sizeToFit() }
		var size = control.frame.size
		if size == .zero { size = control.fittingSize }
		control.frame.size = size
		metrics.append(String(format: "%@ %@ w=%.1f h=%.1f", appName, item.name, size.width, size.height))

		let host = Host(frame: NSRect(x: 0, y: 0, width: size.width + 2 * pad,
			height: size.height + 2 * pad))
		control.frame.origin = NSPoint(x: pad, y: pad)
		host.addSubview(control)
		// a window gives the controls their real (active) look
		let window = NSWindow(contentRect: host.frame, styleMask: [.titled], backing: .buffered,
			defer: false)
		window.appearance = appearance
		window.contentView = host
		host.appearance = appearance
		if let b = control as? NSButton, b.keyEquivalent == "\r" { window.defaultButtonCell = b.cell as? NSButtonCell }
		window.makeKeyAndOrderFront(nil)
		app.activate(ignoringOtherApps: true)
		for _ in 0..<5 { while let e = app.nextEvent(matching: .any, until: Date(timeIntervalSinceNow: 0.03), inMode: .default, dequeue: true) { app.sendEvent(e) } }
		defer { window.orderOut(nil) }
		if let scroll = control as? NSScrollView, let t = scroll.documentView as? NSTableView {
			window.makeFirstResponder(item.focused ? t : nil)
			for _ in 0..<5 { while let e = app.nextEvent(matching: .any, until: Date(timeIntervalSinceNow: 0.03), inMode: .default, dequeue: true) { app.sendEvent(e) } }
		}
		// the focus ring: buttons take the focus only with full keyboard access,
		// so the metrics say whether they had it
		if item.focusControl {
			let took = window.makeFirstResponder(control)
			metrics.append(String(format: "%@ %@ focused=%@", appName, item.name,
				took && window.firstResponder !== window ? "yes" : "no"))
			for _ in 0..<5 { while let e = app.nextEvent(matching: .any, until: Date(timeIntervalSinceNow: 0.03), inMode: .default, dequeue: true) { app.sendEvent(e) } }
		}
		// an active color well (its picker, the shared color panel, closes again)
		if item.active, let w = control as? NSColorWell {
			w.activate(true)
			for _ in 0..<5 { while let e = app.nextEvent(matching: .any, until: Date(timeIntervalSinceNow: 0.03), inMode: .default, dequeue: true) { app.sendEvent(e) } }
		}
		defer {
			if item.active, let w = control as? NSColorWell {
				w.deactivate()
				NSColorPanel.shared.orderOut(nil)
			}
		}
		// the mouse button stays down while the images are taken, then goes up again
		func mouse(_ type: NSEvent.EventType, _ at: NSPoint, _ number: Int) {
			if let e = NSEvent.mouseEvent(with: type, location: at, modifierFlags: [],
				timestamp: ProcessInfo.processInfo.systemUptime, windowNumber: window.windowNumber,
				context: nil, eventNumber: number, clickCount: 1, pressure: type == .leftMouseDown ? 1 : 0) {
				window.sendEvent(e)
			}
		}
		var pressPoint: NSPoint?
		if let p = item.pressAt {
			pressPoint = NSPoint(x: pad + size.width * p.x, y: pad + size.height * p.y)
			mouse(.leftMouseDown, pressPoint!, 1)
			for _ in 0..<5 { while let e = app.nextEvent(matching: .any, until: Date(timeIntervalSinceNow: 0.03), inMode: .default, dequeue: true) { app.sendEvent(e) } }
		}
		host.layoutSubtreeIfNeeded()
		host.displayIfNeeded()
		defer { if let p = pressPoint { mouse(.leftMouseUp, p, 2) } }
		for scale in [1, 2] {
			guard let rep = NSBitmapImageRep(bitmapDataPlanes: nil,
				pixelsWide: Int(host.bounds.width) * scale, pixelsHigh: Int(host.bounds.height) * scale,
				bitsPerSample: 8, samplesPerPixel: 4, hasAlpha: true, isPlanar: false,
				colorSpaceName: .deviceRGB, bytesPerRow: 0, bitsPerPixel: 0) else { continue }
			rep.size = host.bounds.size
			appearance.performAsCurrentDrawingAppearance {
				host.cacheDisplay(in: host.bounds, to: rep)
			}
			writePng(rep, to: "\(outDir)/\(item.name).\(appName).\(scale)x.png")
			written += 1
		}
	}
}

// metrics that need no drawing
let legacy = NSScroller.scrollerWidth(for: .regular, scrollerStyle: .legacy)
let overlay = NSScroller.scrollerWidth(for: .regular, scrollerStyle: .overlay)
metrics.append("scroller-width legacy=\(legacy) overlay=\(overlay)")
metrics.append("system-font \(NSFont.systemFont(ofSize: NSFont.systemFontSize).fontName) size=\(NSFont.systemFontSize)")
metrics.append("label-font size=\(NSFont.labelFontSize) small=\(NSFont.smallSystemFontSize)")

var colors: [String] = []
let named: [(String, NSColor)] = [
	("windowBackground", .windowBackgroundColor), ("controlBackground", .controlBackgroundColor),
	("control", .controlColor), ("controlText", .controlTextColor),
	("text", .textColor), ("textBackground", .textBackgroundColor),
	("selectedContentBackground", .selectedContentBackgroundColor),
	("unemphasizedSelected", .unemphasizedSelectedContentBackgroundColor),
	("accent", .controlAccentColor), ("separator", .separatorColor), ("grid", .gridColor),
	("link", .linkColor), ("keyboardFocus", .keyboardFocusIndicatorColor),
	("disabledControlText", .disabledControlTextColor), ("placeholder", .placeholderTextColor),
	("secondaryLabel", .secondaryLabelColor),
]
for (appName, name) in appearances {
	NSAppearance(named: name)!.performAsCurrentDrawingAppearance {
		for (cname, color) in named {
			guard let c = color.usingColorSpace(.sRGB) else { continue }
			colors.append(String(format: "%@ %@ #%02X%02X%02X a=%.2f", appName, cname,
				Int(round(c.redComponent * 255)), Int(round(c.greenComponent * 255)),
				Int(round(c.blueComponent * 255)), c.alphaComponent))
		}
	}
}

try? (metrics.joined(separator: "\n") + "\n").write(toFile: "\(outDir)/metrics.txt",
	atomically: true, encoding: .utf8)
try? (colors.joined(separator: "\n") + "\n").write(toFile: "\(outDir)/colors.txt",
	atomically: true, encoding: .utf8)
print("wrote \(written) images, metrics.txt and colors.txt to \(outDir)")
