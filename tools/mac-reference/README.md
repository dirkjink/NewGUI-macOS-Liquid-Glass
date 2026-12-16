# macOS reference images

Renders native AppKit controls as PNG and measures radii, lines and colors.
Xcode is not needed; the Command Line Tools (`xcode-select --install`) are enough.
The results are in `docs/mac-look-measurements.md`.

## Generating the images

In the repository root, on a Mac with a logged-in user session:

```sh
tools/mac-reference/run.sh            # output to build/mac-reference
tools/mac-reference/run.sh /path      # different output directory
```

The script builds `MacReference.swift` (controls, light/dark, 1x/2x) and
`MacReferenceWindow.swift` (window frame, scroll bars, menu) with `swiftc`,
starts both and writes PNGs as well as `metrics*.txt` and `colors.txt`.
Windows appear briefly during the run; do not touch them.

## Analyzing

`analyze.py` needs Pillow and numpy. macOS forbids `pip` in the system Python,
so use a venv:

```sh
python3 -m venv /tmp/pv && /tmp/pv/bin/pip install pillow numpy
/tmp/pv/bin/python tools/mac-reference/analyze.py
```

## System fonts for missing characters

`font-fallback.sh` shows which font macOS takes for characters that NewGUI's bundled fonts lack
(Chinese, Japanese, Korean, Thai, Greek, Hebrew, Arabic, arrow), the way NewGUI's
`CoreTextSource` asks, and which tables each face of its file has. A face without `glyf`, `CFF ` or `CFF2`
has no outlines that FreeType, and with it Skia, can draw. The line "NewGUI:" under each character shows the
font that NewGUI takes since NewGUI #306, which skips such fonts. The result is then in
`mac-reference/font-fallback.txt`; the script only reads, it needs no permission.

```sh
tools/mac-reference/font-fallback.sh
```

## System accent color

`AccentColors.swift` prints the accent color as NewGUI gets it from macOS (`NSColor.controlAccentColor` in
sRGB, each channel rounded to a byte, like `cocoa_accent.mm`), plus the shades that macOS derives from it
(list selection, selection without focus, focus ring, text selection, link), light and dark as a Markdown table.
Set the accent color beforehand in „Systemeinstellungen“ (System Settings) under „Erscheinungsbild“
(Appearance); the script only reads.

```sh
swift tools/mac-reference/AccentColors.swift
```

## Window corner, shadow and menu background

These parts cannot be rendered from within the application
(`CGWindowListCreateImage` is no longer available as of macOS 15, `screencapture`
needs the screen recording permission). For them there is a demo window:

```sh
tools/mac-reference/demo.sh
```

In the window, choose „Hell“ (Light) or „Dunkel“ (Dark), open the pop-up and take a screenshot
(⇧⌘4, then Space and click the window). A right-click on the
stripes of the window „Hintergrund“ (Background) opens a native menu over them, for
comparison with the material of NewGUI's menus. At the top right, the
pop-up menu „Fokus: …“ (Focus: …) puts the focus on „Abbrechen“ (Cancel), the text field, the checkbox
„Option“, the radio button, the slider or the color well, for screenshots of the
focus ring, without tabbing through the window. macOS gives the focus to buttons and the other controls
only with keyboard navigation turned on („Systemeinstellungen“ → „Tastatur“ (Keyboard));
the row below shows whether it is on. `demo.sh toolbar` instead shows a window
„Werkzeugleiste“ (Toolbar) with three items, for their appearance
when hovered. Put the images in `build/mac-reference/screenshots/`. They are 2x and can be measured with Pillow
as above.

### Lists, outlines, column headers, color wells

`MacReference.swift` renders `table-plain`, `table-inset`, `table-inset-unfocused`, `table-columns`,
`outline-inset`, `outline-sourcelist` and `colorwell-{default,minimal,expanded}`. Text positions and row spacing
are correct, but `cacheDisplay` draws the **selection** differently from the real window (inset without indentation
and rounding, Source List black). For that, `tools/mac-reference/demo.sh lists` shows the window „Listen“ (Lists):
at the top, „Hell/Dunkel“ (Light/Dark) chooses the mode, „Fokus: Tabelle / Gliederung / Source List“
(Focus: Table / Outline / Source List) sets the focus. Do not click anything in the lists. Screenshot with ⇧⌘4,
Space and a click on the window; names:

- `mac-reference/screenshots/listen-fokus-{tabelle,gliederung,sourcelist}.{light,dark}.png` (present)

### Overlay scroll bar without the mouse

`drawKnob` does not know the state "without the mouse"; it can only be photographed in a real
window. The demo window shows the overlay bar (bottom right) again every 0.5 s.
Keep the mouse pointer far away from the window, photograph the window with ⇧⌘4 and Space, light and
dark each; names:

- `mac-reference/screenshots/overlay-scroller-idle.light.png`, `overlay-scroller-idle.dark.png`
  (without the mouse; present)

### Pressed states

For entries with `pressAt`, `MacReference.swift` sends a `leftMouseDown` to the window and
holds the mouse down until both scales are rendered (`switch-pressed`, `switch-off-pressed`,
`stepper-pressed-up`, `stepper-pressed-down`). For the pressed switch, the knob is missing from the image
(a separate layer that `cacheDisplay` does not capture); the track is correct.

`build/` is ignored by git. The state from which `docs/mac-look-measurements.md` is measured
is in `mac-reference/` (images, `metrics*.txt`, `colors.txt`, `screenshots/`); after a
new run, copy the output there. The images are only comparison material, not assets of the
look; the built programs stay out (`.gitignore`). To measure the checked-in
state: `/tmp/pv/bin/python tools/mac-reference/analyze.py mac-reference`.
