// A window for taking screenshots by hand (window corner, shadow, menu
// background, focus ring): a colored backdrop behind a window with controls,
// a pop-up button and a menu; at the top a segmented control switches
// light/dark and a pop-up button ("Fokus: ...") puts the focus on a control.
// "demo.sh toolbar" shows a window with a toolbar instead (its items under the
// mouse).
//
// Build and run: tools/mac-reference/demo.sh

import AppKit

final class Backdrop: NSView {
	override func draw(_ dirtyRect: NSRect) {
		let stripes: [NSColor] = [.systemRed, .systemOrange, .systemYellow, .systemGreen, .systemBlue, .systemPurple]
		let h = bounds.height / CGFloat(stripes.count)
		for (i, c) in stripes.enumerated() {
			c.setFill()
			NSRect(x: 0, y: CGFloat(i) * h, width: bounds.width, height: h).fill()
		}
		NSColor.white.setFill()
		for x in stride(from: CGFloat(0), to: bounds.width, by: 40) {
			NSRect(x: x, y: 0, width: 4, height: bounds.height).fill()
		}
	}
}

// rows "Eins" to "Vier" for the tables and outlines of the list window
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
		cell(tableColumn?.identifier.rawValue == "size" ? sizes[row] : flat[row])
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

final class Delegate: NSObject, NSApplicationDelegate, NSToolbarDelegate {
	var window: NSWindow!
	var backdrop: NSWindow!
	var flashTimer: Timer?
	// what the focus switch of the window puts the focus on, and whether
	// macOS lets buttons have it
	var focusTargets: [NSView] = []
	var keyboardLabel: NSTextField!

	@objc func focusControl(_ sender: NSPopUpButton) {
		let index = sender.indexOfSelectedItem
		guard index >= 0 && index < focusTargets.count else { return }
		let target = focusTargets[index]
		// after the choice in the pop-up button, which takes the focus itself
		DispatchQueue.main.async {
			self.window.makeFirstResponder(target)
			self.showKeyboardNavigation()
		}
	}

	// A button takes the focus only with the keyboard navigation of the
	// system on (System Settings, Keyboard); the label says whether it is.
	func showKeyboardNavigation() {
		let on = NSApp.isFullKeyboardAccessEnabled
		keyboardLabel.stringValue = on ? "Tastaturnavigation an" : "Tastaturnavigation aus"
		keyboardLabel.textColor = on ? .secondaryLabelColor : .systemRed
	}

	@objc func toggle(_ sender: NSSegmentedControl) {
		let name: NSAppearance.Name = sender.selectedSegment == 0 ? .aqua : .darkAqua
		NSApp.appearance = NSAppearance(named: name)
	}

	let rows = Rows()
	var listWindow: NSWindow!
	// the list that can take the focus: the first inset table, the inset outline, the source list
	var focusViews: [NSView] = []

	@objc func focus(_ sender: NSSegmentedControl) {
		listWindow.makeFirstResponder(focusViews[sender.selectedSegment])
	}

	func addTable(_ content: NSView, _ frame: NSRect, style: NSTableView.Style, header: Bool = false,
		outline: Bool = false) -> NSTableView {
		let t: NSTableView = outline ? NSOutlineView() : NSTableView()
		t.style = style
		for (id, title, width) in header ? [("name", "Name", 110.0), ("size", "Größe", 90.0)] : [("name", "", frame.width - 20)] {
			let c = NSTableColumn(identifier: NSUserInterfaceItemIdentifier(id))
			c.title = title
			c.width = width
			if header { c.sortDescriptorPrototype = NSSortDescriptor(key: id, ascending: true) }
			t.addTableColumn(c)
			if outline { (t as? NSOutlineView)?.outlineTableColumn = c }
		}
		t.headerView = header ? NSTableHeaderView() : nil
		t.dataSource = rows
		t.delegate = rows
		let scroll = NSScrollView(frame: frame)
		scroll.hasVerticalScroller = false
		scroll.borderType = .noBorder
		scroll.documentView = t
		content.addSubview(scroll)
		scroll.contentView.scroll(to: NSPoint(x: 0, y: -scroll.contentInsets.top))
		if header { t.sortDescriptors = [NSSortDescriptor(key: "name", ascending: true)] }
		t.reloadData()
		if let o = t as? NSOutlineView { o.expandItem(rows.tree[0]) }
		t.selectRowIndexes(IndexSet(integer: 1), byExtendingSelection: false)
		return t
	}

	// tables, outlines and color wells in a real window, for screenshots of what cacheDisplay misses
	func showLists() {
		listWindow = NSWindow(contentRect: NSRect(x: 100, y: 200, width: 700, height: 330),
			styleMask: [.titled, .closable, .miniaturizable, .resizable], backing: .buffered, defer: false)
		listWindow.title = "Listen"
		let content = NSView(frame: NSRect(x: 0, y: 0, width: 700, height: 330))
		listWindow.contentView = content

		let mode = NSSegmentedControl(labels: ["Hell", "Dunkel"], trackingMode: .selectOne,
			target: self, action: #selector(toggle(_:)))
		mode.selectedSegment = 0
		mode.frame.origin = NSPoint(x: 20, y: 296)
		content.addSubview(mode)
		let focusChoice = NSSegmentedControl(labels: ["Fokus: Tabelle", "Fokus: Gliederung", "Fokus: Source List"],
			trackingMode: .selectOne, target: self, action: #selector(focus(_:)))
		focusChoice.selectedSegment = 0
		focusChoice.frame.origin = NSPoint(x: 160, y: 296)
		content.addSubview(focusChoice)

		let focused = addTable(content, NSRect(x: 20, y: 170, width: 160, height: 110), style: .inset)
		let unfocused = addTable(content, NSRect(x: 200, y: 170, width: 160, height: 110), style: .inset)
		_ = addTable(content, NSRect(x: 380, y: 160, width: 220, height: 120), style: .inset, header: true)
		let insetOutline = addTable(content, NSRect(x: 20, y: 20, width: 180, height: 130), style: .inset, outline: true)
		let sourceList = addTable(content, NSRect(x: 220, y: 20, width: 180, height: 130), style: .sourceList, outline: true)
		focusViews = [focused, insetOutline, sourceList]
		for (i, style) in [NSColorWell.Style.default, .minimal, .expanded].enumerated() {
			let well = NSColorWell(style: style)
			well.color = NSColor(srgbRed: 1, green: 0, blue: 0, alpha: 1)
			well.sizeToFit()
			well.frame.origin = NSPoint(x: 430, y: 110 - CGFloat(i) * 36)
			content.addSubview(well)
		}
		// pick the focus with the second control; do not click into the lists
		listWindow.makeKeyAndOrderFront(nil)
		listWindow.makeFirstResponder(focused)
		_ = unfocused
		NSApp.activate(ignoringOtherApps: true)
	}

	// A window with a toolbar of three items (symbols only), for its items
	// under the mouse and pressed.
	let toolbarItems: [(id: String, symbol: String, label: String)] = [
		("share", "square.and.arrow.up", "Teilen"),
		("trash", "trash", "Löschen"),
		("gear", "gearshape", "Einstellungen"),
	]
	var toolbarWindow: NSWindow!

	func toolbarAllowedItemIdentifiers(_ toolbar: NSToolbar) -> [NSToolbarItem.Identifier] {
		toolbarItems.map { NSToolbarItem.Identifier($0.id) }
	}

	func toolbarDefaultItemIdentifiers(_ toolbar: NSToolbar) -> [NSToolbarItem.Identifier] {
		toolbarItems.map { NSToolbarItem.Identifier($0.id) }
	}

	func toolbar(_ toolbar: NSToolbar, itemForItemIdentifier id: NSToolbarItem.Identifier,
		willBeInsertedIntoToolbar flag: Bool) -> NSToolbarItem? {
		guard let entry = toolbarItems.first(where: { $0.id == id.rawValue }) else { return nil }
		let item = NSToolbarItem(itemIdentifier: id)
		item.image = NSImage(systemSymbolName: entry.symbol, accessibilityDescription: entry.label)
		item.label = entry.label
		item.isBordered = true
		item.target = self
		item.action = #selector(toolbarAction(_:))
		return item
	}

	@objc func toolbarAction(_ sender: NSToolbarItem) {}

	func showToolbar() {
		toolbarWindow = NSWindow(contentRect: NSRect(x: 220, y: 300, width: 420, height: 160),
			styleMask: [.titled, .closable, .miniaturizable, .resizable], backing: .buffered,
			defer: false)
		toolbarWindow.title = "Werkzeugleiste"
		let toolbar = NSToolbar(identifier: "demo")
		toolbar.delegate = self
		toolbar.displayMode = .iconOnly
		toolbarWindow.toolbar = toolbar
		let mode = NSSegmentedControl(labels: ["Hell", "Dunkel"], trackingMode: .selectOne,
			target: self, action: #selector(toggle(_:)))
		mode.selectedSegment = 0
		mode.frame.origin = NSPoint(x: 20, y: 20)
		toolbarWindow.contentView?.addSubview(mode)
		toolbarWindow.makeKeyAndOrderFront(nil)
		NSApp.activate(ignoringOtherApps: true)
	}

	func applicationDidFinishLaunching(_ note: Notification) {
		if CommandLine.arguments.contains("lists") {
			showLists()
			return
		}
		if CommandLine.arguments.contains("toolbar") {
			showToolbar()
			return
		}
		backdrop = NSWindow(contentRect: NSRect(x: 100, y: 100, width: 720, height: 520),
			styleMask: [.titled], backing: .buffered, defer: false)
		backdrop.title = "Hintergrund"
		backdrop.contentView = Backdrop()
		// a native menu over the stripes (right click), to compare the material
		// of NewGUI's menus with
		let context = NSMenu()
		context.autoenablesItems = false
		for title in ["Erster", "Zweiter", "Dritter"] {
			context.addItem(withTitle: title, action: nil, keyEquivalent: "")
		}
		backdrop.contentView?.menu = context
		backdrop.orderFront(nil)

		window = NSWindow(contentRect: NSRect(x: 220, y: 200, width: 420, height: 260),
			styleMask: [.titled, .closable, .miniaturizable, .resizable], backing: .buffered, defer: false)
		window.title = "Referenzfenster"
		let content = NSView(frame: NSRect(x: 0, y: 0, width: 420, height: 260))
		window.contentView = content

		let mode = NSSegmentedControl(labels: ["Hell", "Dunkel"], trackingMode: .selectOne,
			target: self, action: #selector(toggle(_:)))
		mode.selectedSegment = 0
		mode.frame.origin = NSPoint(x: 20, y: 210)
		content.addSubview(mode)

		let popup = NSPopUpButton(frame: NSRect(x: 20, y: 160, width: 140, height: 24), pullsDown: false)
		popup.addItems(withTitles: ["Erster", "Zweiter", "Dritter"])
		popup.menu?.insertItem(.separator(), at: 2)
		content.addSubview(popup)

		let pull = NSPopUpButton(frame: NSRect(x: 180, y: 160, width: 140, height: 24), pullsDown: true)
		pull.addItems(withTitles: ["Aktion", "Kopieren", "Einfügen"])
		content.addSubview(pull)

		let ok = NSButton(title: "OK", target: nil, action: nil)
		ok.keyEquivalent = "\r"
		ok.frame.origin = NSPoint(x: 20, y: 110)
		content.addSubview(ok)
		let cancel = NSButton(title: "Abbrechen", target: nil, action: nil)
		cancel.frame.origin = NSPoint(x: 100, y: 110)
		content.addSubview(cancel)

		let check = NSButton(checkboxWithTitle: "Option", target: nil, action: nil)
		check.state = .on
		check.frame.origin = NSPoint(x: 20, y: 70)
		content.addSubview(check)
		let slider = NSSlider(value: 40, minValue: 0, maxValue: 100, target: nil, action: nil)
		slider.frame = NSRect(x: 130, y: 66, width: 160, height: 24)
		content.addSubview(slider)

		let field = NSTextField(string: "Textfeld")
		field.frame = NSRect(x: 20, y: 24, width: 140, height: 22)
		content.addSubview(field)

		// a radio button and a color well, for their focus rings
		let radio = NSButton(radioButtonWithTitle: "Radio", target: nil, action: nil)
		radio.state = .on
		radio.frame.origin = NSPoint(x: 180, y: 26)
		content.addSubview(radio)
		let well = NSColorWell(frame: NSRect(x: 214, y: 112, width: 44, height: 24))
		well.color = .systemRed
		content.addSubview(well)

		// the focus ring on one of the controls without tabbing through the
		// window
		let focusNames = ["Abbrechen", "Textfeld", "Option", "Radio", "Slider", "Farbe"]
		focusTargets = [cancel, field, check, radio, slider, well]
		let focus = NSPopUpButton(frame: NSRect(x: 200, y: 208, width: 190, height: 24),
			pullsDown: false)
		focus.addItems(withTitles: focusNames.map { "Fokus: " + $0 })
		focus.target = self
		focus.action = #selector(focusControl(_:))
		content.addSubview(focus)
		keyboardLabel = NSTextField(labelWithString: "")
		keyboardLabel.font = .systemFont(ofSize: NSFont.smallSystemFontSize)
		keyboardLabel.frame = NSRect(x: 200, y: 190, width: 200, height: 16)
		content.addSubview(keyboardLabel)
		showKeyboardNavigation()

		let scroll = NSScrollView(frame: NSRect(x: 300, y: 20, width: 100, height: 100))
		scroll.scrollerStyle = .overlay
		scroll.hasVerticalScroller = true
		scroll.documentView = NSView(frame: NSRect(x: 0, y: 0, width: 100, height: 400))
		content.addSubview(scroll)
		// the overlay knob fades out by itself: show it again and again so that it
		// can be photographed without the mouse (idle) or under the mouse (hover)
		var offset: CGFloat = 100
		flashTimer = Timer.scheduledTimer(withTimeInterval: 0.5, repeats: true) { _ in
			// scrolling by a point is what makes the system show an overlay scroller
			offset += offset > 100 ? -1 : 1
			scroll.contentView.scroll(to: NSPoint(x: 0, y: offset))
			scroll.reflectScrolledClipView(scroll.contentView)
			scroll.flashScrollers()
			self.showKeyboardNavigation()
		}

		let main = NSMenu()
		let appItem = NSMenuItem()
		main.addItem(appItem)
		let appMenu = NSMenu()
		appMenu.addItem(withTitle: "Beenden", action: #selector(NSApplication.terminate(_:)), keyEquivalent: "q")
		appItem.submenu = appMenu
		NSApp.mainMenu = main

		window.makeKeyAndOrderFront(nil)
		NSApp.activate(ignoringOtherApps: true)
	}
}

let app = NSApplication.shared
app.setActivationPolicy(.regular)
let delegate = Delegate()
app.delegate = delegate
app.run()
