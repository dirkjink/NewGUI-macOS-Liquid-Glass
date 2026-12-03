// A window for taking screenshots by hand (window corner, shadow, menu
// background): a colored backdrop behind a window with controls, a pop-up
// button and a menu; the segmented control at the top switches light/dark.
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

final class Delegate: NSObject, NSApplicationDelegate {
	var window: NSWindow!
	var backdrop: NSWindow!
	var flashTimer: Timer?

	@objc func toggle(_ sender: NSSegmentedControl) {
		let name: NSAppearance.Name = sender.selectedSegment == 0 ? .aqua : .darkAqua
		NSApp.appearance = NSAppearance(named: name)
	}

	func applicationDidFinishLaunching(_ note: Notification) {
		backdrop = NSWindow(contentRect: NSRect(x: 100, y: 100, width: 720, height: 520),
			styleMask: [.titled], backing: .buffered, defer: false)
		backdrop.title = "Hintergrund"
		backdrop.contentView = Backdrop()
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
