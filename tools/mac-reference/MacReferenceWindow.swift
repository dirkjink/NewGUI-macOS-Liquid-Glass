// Second part of the reference: window frame (title bar), scroll bars and a
// menu, rendered from the real AppKit views; see MacReference.swift.
//
// Build and run: tools/mac-reference/run.sh [output directory]

import AppKit

let outDir = CommandLine.arguments.count > 1 ? CommandLine.arguments[1] : "build/mac-reference"
try? FileManager.default.createDirectory(atPath: outDir, withIntermediateDirectories: true)

let app = NSApplication.shared
app.setActivationPolicy(.regular)
app.finishLaunching()

func pump(_ seconds: Double = 0.3) {
	let end = Date(timeIntervalSinceNow: seconds)
	while Date() < end {
		while let e = app.nextEvent(matching: .any, until: Date(timeIntervalSinceNow: 0.02),
			inMode: .default, dequeue: true) { app.sendEvent(e) }
	}
}

func save(_ view: NSView, _ name: String, _ appearance: NSAppearance) {
	for scale in [1, 2] {
		guard let rep = NSBitmapImageRep(bitmapDataPlanes: nil,
			pixelsWide: Int(view.bounds.width) * scale, pixelsHigh: Int(view.bounds.height) * scale,
			bitsPerSample: 8, samplesPerPixel: 4, hasAlpha: true, isPlanar: false,
			colorSpaceName: .deviceRGB, bytesPerRow: 0, bitsPerPixel: 0) else { continue }
		rep.size = view.bounds.size
		appearance.performAsCurrentDrawingAppearance { view.cacheDisplay(in: view.bounds, to: rep) }
		if let data = rep.representation(using: .png, properties: [:]) {
			try? data.write(to: URL(fileURLWithPath: "\(outDir)/\(name).\(scale)x.png"))
		}
	}
}

var info: [String] = []

for (mode, name) in [("light", NSAppearance.Name.aqua), ("dark", .darkAqua)] {
	let appearance = NSAppearance(named: name)!

	// window frame: active and inactive, with and without toolbar
	for toolbar in [false, true] {
		let window = NSWindow(contentRect: NSRect(x: 200, y: 200, width: 320, height: 160),
			styleMask: [.titled, .closable, .miniaturizable, .resizable], backing: .buffered,
			defer: false)
		window.appearance = appearance
		window.title = "Window"
		if toolbar { window.toolbar = NSToolbar(identifier: "t") }
		window.makeKeyAndOrderFront(nil)
		app.activate(ignoringOtherApps: true)
		pump()
		let frame = window.contentView!.superview!
		let t = toolbar ? "toolbar" : "plain"
		save(frame, "window-\(t)-active.\(mode)", appearance)
		info.append("\(mode) window-\(t) frame=\(window.frame.size) content=\(window.contentLayoutRect.size) "
			+ "titlebar=\(window.frame.height - window.contentLayoutRect.height)")
		let other = NSWindow(contentRect: NSRect(x: 600, y: 200, width: 100, height: 100),
			styleMask: [.titled], backing: .buffered, defer: false)
		other.makeKeyAndOrderFront(nil)
		pump()
		save(frame, "window-\(t)-inactive.\(mode)", appearance)
		other.orderOut(nil)
		window.orderOut(nil)
	}

	// scroll bars, legacy and overlay style
	for (style, label) in [(NSScroller.Style.legacy, "legacy"), (.overlay, "overlay")] {
		let scrollView = NSScrollView(frame: NSRect(x: 0, y: 0, width: 160, height: 160))
		scrollView.scrollerStyle = style
		scrollView.hasVerticalScroller = true
		scrollView.hasHorizontalScroller = true
		scrollView.autohidesScrollers = false
		scrollView.documentView = NSView(frame: NSRect(x: 0, y: 0, width: 500, height: 500))
		let window = NSWindow(contentRect: scrollView.frame, styleMask: [.titled], backing: .buffered,
			defer: false)
		window.appearance = appearance
		window.contentView = scrollView
		window.makeKeyAndOrderFront(nil)
		pump()
		scrollView.contentView.scroll(to: NSPoint(x: 0, y: 100))
		scrollView.reflectScrolledClipView(scrollView.contentView)
		scrollView.flashScrollers()
		pump(0.2)
		let v = scrollView.verticalScroller!
		let h = scrollView.horizontalScroller!
		info.append("\(mode) scroller-\(label) vertical=\(v.frame) horizontal=\(h.frame) "
			+ "knobProportion=\(v.knobProportion) width=\(NSScroller.scrollerWidth(for: .regular, scrollerStyle: style))")
		save(scrollView, "scrollview-\(label).\(mode)", appearance)
		// the parts drawn by hand: cacheDisplay does not capture the layer of a scroller
		for (scroller, orient) in [(v, "v"), (h, "h")] {
			let size = scroller.bounds.size
			for scale in [1, 2] {
				guard let rep = NSBitmapImageRep(bitmapDataPlanes: nil, pixelsWide: Int(size.width) * scale,
					pixelsHigh: Int(size.height) * scale, bitsPerSample: 8, samplesPerPixel: 4,
					hasAlpha: true, isPlanar: false, colorSpaceName: .deviceRGB, bytesPerRow: 0,
					bitsPerPixel: 0), let ctx = NSGraphicsContext(bitmapImageRep: rep) else { continue }
				rep.size = size
				NSGraphicsContext.saveGraphicsState()
				NSGraphicsContext.current = ctx
				appearance.performAsCurrentDrawingAppearance {
					NSColor.windowBackgroundColor.setFill()
					NSRect(origin: .zero, size: size).fill()
					scroller.drawKnobSlot(in: scroller.rect(for: .knobSlot), highlight: false)
					scroller.drawKnob()
				}
				NSGraphicsContext.restoreGraphicsState()
				if let data = rep.representation(using: .png, properties: [:]) {
					try? data.write(to: URL(fileURLWithPath: "\(outDir)/scroller-\(orient)-\(label).\(mode).\(scale)x.png"))
				}
			}
		}
		window.orderOut(nil)
	}

	// a menu: the window of the menu is found by its class
	let menu = NSMenu(title: "m")
	for title in ["First", "Second", "Third"] {
		menu.autoenablesItems = false
		menu.addItem(withTitle: title, action: #selector(NSObject.description),  keyEquivalent: title == "Second" ? "s" : "")
	}
	menu.insertItem(.separator(), at: 2)
	let sub = NSMenuItem(title: "Submenu", action: nil, keyEquivalent: "")
	sub.submenu = NSMenu(title: "sub")
	sub.submenu?.addItem(withTitle: "x", action: nil, keyEquivalent: "")
	menu.addItem(sub)
	let host = NSWindow(contentRect: NSRect(x: 300, y: 400, width: 200, height: 200),
		styleMask: [.titled], backing: .buffered, defer: false)
	host.appearance = appearance
	host.makeKeyAndOrderFront(nil)
	app.activate(ignoringOtherApps: true)
	pump()
	let timer = Timer(timeInterval: 0.6, repeats: false) { _ in
		for w in app.windows where String(describing: type(of: w)).contains("Menu") {
			if let view = w.contentView?.superview ?? w.contentView {
				info.append("\(mode) menu window=\(String(describing: type(of: w))) size=\(w.frame.size)")
				save(view, "menu.\(mode)", appearance)
			}
		}
		menu.cancelTracking()
	}
	RunLoop.current.add(timer, forMode: .common)
	menu.popUp(positioning: menu.item(at: 1), at: NSPoint(x: 60, y: 120), in: host.contentView)
	host.orderOut(nil)
}

try? (info.joined(separator: "\n") + "\n").write(toFile: "\(outDir)/metrics-window.txt",
	atomically: true, encoding: .utf8)
print("window part done")
