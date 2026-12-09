# Desktop test of the macOS look

Check of the look with self-drawn frames on a real macOS desktop (instructions:
`.github/prompts/desktop-test-macos.prompt.md`). The user did the on-screen actions and screenshots; the agent did
building, launching, and the report. No code was changed.

# Pass 2026-12-06: open measurement images (reference images, focus ring, traffic lights, toolbar)

| | |
| --- | --- |
| Date | 2026-12-06 |
| macOS | 26.7.3 |
| Revision | `a4dbb49` |
| Program | native demo (`tools/mac-reference/run.sh`, `demo.sh`, `demo.sh toolbar`) |

`AppleKeyboardUIMode` was 2 beforehand (keyboard navigation on) and stayed unchanged; there was nothing to restore. The
reference window showed „Tastaturnavigation an“ (keyboard navigation on). No code was changed.

**Part R, reference images** (`run.sh` without errors): copied to `mac-reference/`, each `.light`/`.dark`, `1x`/`2x`:
`checkbox-on-pressed`, `checkbox-off-pressed`, `radio-on-pressed`, `popup-disabled`, `table-inset-multi`.

- `cmp` against the unpressed `.light.2x` images: `checkbox-on`, `checkbox-off`, and `radio-on` are **different**
  from the pressed image; the press got through.
- `table-inset-multi.light.2x.png`: two rows („Zwei“ (Two), „Drei“ (Three)) have a blue background.

| Step | light | dark |
| --- | --- | --- |
| A focus ring checkbox | done | done |
| A focus ring radio | done | done |
| A focus ring slider | done | done |
| A focus ring color well | done (second attempt) | done |
| B1 traffic lights with × − + | done (second attempt) | done |
| B2 traffic lights pressed (full screen) | done | done |
| C toolbar, trash hovered | done | done |
| C toolbar, trash pressed (full screen) | done | done |

The user's answers: keyboard navigation "it says on"; trash highlighted when hovered: light "yes", dark "yes".
In B2 (traffic lights pressed) the window closed after releasing in both passes; the demo was restarted.

Screenshots (`mac-reference/screenshots/`), checked when filed:

- `desktop-fokus3-checkbox.{hell,dunkel}.png`, `-radio`, `-slider`: each only the control with a blue focus ring, no
  menu.
- `desktop-fokus3-farbfeld.{hell,dunkel}.png`: color well with a blue border. The first light attempt showed only a
  light gray edge (focus was not on the color well) and was repeated.
- `desktop-ampel4.{hell,dunkel}.png`: whole reference window, × − + visible in the three buttons. The first light
  attempt showed no symbols and was repeated.
- `desktop-ampel4-gedrueckt.{hell,dunkel}.png`: full screen; the red button is pressed (pointer on it). The terminal
  and the demo window „Hintergrund“ (Background) are visible in the background. (Cropped to the corner of the window
  after evaluation.)
- `desktop-toolbar.{hell,dunkel}.png`: whole window „Werkzeugleiste“ (Toolbar), trash highlighted.
- `desktop-toolbar-gedrueckt.{hell,dunkel}.png`: full screen; the trash is pressed (pointer on it). A browser window
  with a sign-in URL is visible in the background; captured anyway at the user's request. (Cropped to the window's
  title bar after evaluation; the browser window is no longer on it.)

Nothing has been measured and adopted into the look yet; that follows later.

# Short pass 2026-12-05 (7): menu without dark outer edge (after NewGUI #326), focus ring, traffic lights

| | |
| --- | --- |
| Date | 2026-12-05 |
| macOS | 26.7.3 |
| Revision | `f8c2164` (repository), `d41fbfc` (submodule `external/NewGUI`, merge of #326) |
| Program | `ngui_example_button` (Skia preset) with `ngui-look-mac-liquid-glass.so`; native demo `tools/mac-reference/demo.sh` |

All builds ran without errors. `AppleKeyboardUIMode` was 2 beforehand (keyboard navigation on) and stayed unchanged;
there was nothing to restore. No code was changed.

| Step | light | dark |
| --- | --- | --- |
| A menu: dark, sharp outer line? | passed: "no" | passed: "no" |
| B1 focus ring button „Klick mich“ (Click me) | passed (border on the right button) | passed (border on the right button) |
| B2 focus ring text field "Name:" | screenshot taken | screenshot taken |
| B3 button border NewGUI vs. native | passed: "same width" | passed: "same width" |
| B3 text field border NewGUI vs. native | passed: "same width" | passed: "same width" |
| C1 traffic lights with × − + | passed (symbols visible) | passed (symbols visible) |

Screenshots (`mac-reference/screenshots/`), checked when filed:

- `desktop-glas4.hell.png`, `desktop-glas4.dunkel.png`: whole menu „Zurücksetzen/Über“ (Reset/About) with part of the
  button; no dark outer line discernible, only a fine light edge (dark).
- `desktop-fokus2-button.hell.png`, `desktop-fokus2-button.dunkel.png`: „Klick mich“ with a wide blue focus ring;
  no other element has the ring (unlike the last pass, where in light "Option 12" had it).
- `desktop-fokus2-textfeld.hell.png`, `desktop-fokus2-textfeld.dunkel.png`: field "Name:" with a blue focus ring.
- `desktop-fokus2-button-nativ.dunkel.png`: native „Abbrechen“ (Cancel) with a blue focus ring.
- `desktop-ampel3.hell.png`, `desktop-ampel3.dunkel.png`: the three buttons with visible symbols × − +.

The comparison of the ring widths relies on the user's eye, not on a pixel measurement.

# Short pass 2026-12-05 (6): glass menus with tint (after NewGUI #325), focus ring, traffic lights

| | |
| --- | --- |
| Date | 2026-12-05 |
| macOS | 26.7.3 |
| Revision | `7f669ba` (repository), `3c83232` (submodule `external/NewGUI`, merge of #325) |
| Program | `ngui_example_button` (Skia preset) with `ngui-look-mac-liquid-glass.so`, without `NGUI_MATERIAL`; native demo `tools/mac-reference/demo.sh` (light only) |

All builds ran without errors. `AppleKeyboardUIMode` was 0 (off) beforehand; the user turned keyboard navigation on
for part B and off again at the end. No code was changed.

Lines "macOS: material …":

- light: `NSGlassEffectView (glass) at 17 14 142 64, radius 13`
- dark: `NSGlassEffectView (glass) at 17 14 142 64, radius 13, dark`

## A Menus made of glass

| Step | light | dark |
| --- | --- | --- |
| A1 native menu | screenshot taken | screenshot taken |
| A2 NewGUI menu | screenshot taken | screenshot taken |
| Brightness | passed: "about equally bright, but the native one has a slight tint, is blue" | passed: "same" |
| Blue showing through | passed: "about equally strong, only the blue was a bit different" | passed: "same" |
| Dark sharp outer line | **failed**: "yes" (should be no) | **failed**: "yes" (should be no) |
| Shadow | passed: "soft and faint" | passed: "soft and faint" |
| Angular spots / dark inner stripe | passed: "no" | passed: "no" |
| Light highlight edge inside | – | passed: "yes" |
| A4 operating | passed: "yes/yes" | passed: "yes/yes" |

Finding: In both schemes the user sees a dark, sharp outer line around the NewGUI menu that the native menu does not
have. Not narrowed down further (cause open; compare screenshots `desktop-glas3*.png`).
In light, the native menu has a slightly bluish tint that comes out differently on the NewGUI menu.

## B Focus ring

| Step | Result |
| --- | --- |
| B1 native light: button „Abbrechen“ | passed (ring visible). The user captured the whole reference window instead of only the button. |
| B1 native light: text field | passed (screenshot taken) |
| B2 light: button „Klick mich“ | passed: border yes (the tab order previously went through the list item "Option 12") |
| B2 light: field "Name:" | passed: border yes |
| B2 dark: button „Klick mich“ | passed: border yes |
| B2 dark: field "Name:" | passed: border yes |

The native vs. NewGUI comparison still has to be evaluated from the screenshots.

## C Traffic lights on hover

| Step | light | dark |
| --- | --- | --- |
| C1 × − + appear | passed: "yes" | passed: "yes" |
| C1 disappear on leaving | passed: "yes" | passed: "yes" |
| C3 × − + on the screenshot | "yes" | "yes" |

So the symbols are not missing live; the window screenshot (Space bar/camera) shows them too.

C2 trace (`grep -E 'hover|window system' | tail -30`): lines "hover …" are present (light 27, dark more). Examples, light:

```
ngui frame: hover (41.390625, -11.464844): minimize button
ngui frame: hover (66.39453, -11.214844): zoom button
ngui frame: hover (18.386719, -22.90625): close button
```

Dark (last lines):

```
ngui frame: hover (44.777344, -11.238281): minimize button
ngui frame: hover (55.515625, -18.683594): zoom button
ngui frame: hover (44.898438, -18.683594): minimize button
ngui frame: hover (59.703125, 2.3203125): none
```

In dark, the trace reports `minimize button` and `zoom button`, but no line `close button`, although the user saw the
× in the red button. The hover coordinates, at y ≈ −11 to −23, lie above the window edge, i.e. in the frame area.

## Screenshots

All in `mac-reference/screenshots/`: `desktop-glas3-nativ.{hell,dunkel}.png`, `desktop-glas3.{hell,dunkel}.png`,
`desktop-fokus-button-nativ.hell.png`, `desktop-fokus-textfeld-nativ.hell.png`,
`desktop-fokus-button.{hell,dunkel}.png`, `desktop-fokus-textfeld.{hell,dunkel}.png`,
`desktop-ampel2.{hell,dunkel}.png`.

# Short pass 2026-12-05 (5): glass of the menus, views compared (after NewGUI #324), focus ring, traffic lights

| | |
| --- | --- |
| Date | 2026-12-05 |
| macOS | 26.7.3 |
| Revision | `75b7bc5` (repository), `d32fa06` (submodule `external/NewGUI`, merge of #324) |
| Program | `ngui_example_button` (Skia preset) with `ngui-look-mac-liquid-glass.so`, `NGUI_MATERIAL` per view; native demo window `tools/mac-reference/demo.sh` |

All three builds ran without errors. The user did the clicks and screenshots. Deviations from the procedure: the
context menu opened only with a two-finger tap (right-clicking with the mouse did not open it). The native menu was
not "Text" but another menu of the menu bar (the blue button was not covered by "Text"). In light, only the menu with
`menu` ran; in dark, only `menu` and `glass`, as intended.

Lines "macOS: material …" (`/tmp/ngui-<ansicht>.txt`):

| View | Line |
| --- | --- |
| `menu` light | `NSVisualEffectView (menu)` (menu 234 × 98 and 125 × 50) |
| `popover` light | `NSVisualEffectView (popover) at 0 0 125 50, radius 13` |
| `hud` light | `NSVisualEffectView (hud) at 0 0 125 50, radius 13` |
| `glass` light | `NSGlassEffectView (glass) at 0 0 125 50, radius 13` |
| `glass-clear` light | `NSGlassEffectView (glass-clear) at 0 0 125 50, radius 13` |
| `menu` dark | `NSVisualEffectView (menu) at 0 0 125 50, radius 13, dark` |
| `glass` dark | `NSGlassEffectView (glass) at 0 0 125 50, radius 13, dark` |

## A Glass of the menus

| Item | light | dark | Observation |
| --- | --- | --- | --- |
| 1 Native | passed | passed | Screenshots `desktop-glas2-nativ.hell.png`, `desktop-glas2-nativ.dunkel.png`. |
| 2 `menu` | passed | failed (screenshot missing) | Light: the button shows through (`desktop-glas2-menu.hell.png`). Dark: user "fine", the screenshot `desktop-glas2-menu.dunkel.png` is not available. |
| 2 `popover` | passed | not checked | Light: no difference from `menu` discernible (`desktop-glas2-popover.hell.png`). |
| 2 `hud` | passed | not checked | Translucent live, but opaque in the screenshot (`desktop-glas2-hud.hell.png`); the view does not seem to keep up when capturing. |
| 2 `glass` | passed | passed | Translucent in light and dark, also in the screenshot (`desktop-glas2-glass.hell.png`, `desktop-glas2-glass.dunkel.png`). |
| 2 `glass-clear` | passed | not checked | Translucent, screenshot as live (`desktop-glas2-glass-clear.hell.png`). |
| 3 Closest | `glass-clear` | `glass` (too dark) | In light, `glass-clear` comes closest to the native menu. In dark, the menu is darker than the native one. The user gave no details on blur, corners, text, and shadow per view: not checkable. |
| 4 Operating | passed | not checked | With `menu` light: item "Reset" selectable, menu closes; a click beside it closes. |

## B Focus ring

| Item | light | dark | Observation |
| --- | --- | --- | --- |
| 5 Native | failed (screenshots missing) | button and text field present | `desktop-fokus-button-nativ.dunkel.png`, `desktop-fokus-textfeld-nativ.dunkel.png`; in light the screenshots are not available. |
| 6 NewGUI | failed (screenshots missing) | failed (screenshots missing) | `desktop-fokus-button.<hell\|dunkel>.png` and `desktop-fokus-textfeld.<hell\|dunkel>.png` are not available. The user made no observations on the ring. |

## C Traffic lights on hover

| Item | light | dark | Observation |
| --- | --- | --- | --- |
| 7 Native | passed | passed | Symbols visible (`desktop-ampel-nativ.hell.png`, `desktop-ampel-nativ.dunkel.png`). |
| 8 NewGUI | failed | failed | No symbols × − + appear on hover (`desktop-ampel.hell.png`, `desktop-ampel.dunkel.png`). Reproducible in light and dark: mouse over the red button of the NewGUI window. |

# Short pass 2026-12-05 (4): menus made of macOS's glass material (after NewGUI #323)

| | |
| --- | --- |
| Date | 2026-12-05 |
| macOS | 26.7.3 |
| Revision | `b74d6d3` (repository), `6d47d84` (submodule `external/NewGUI`, merge of #323) |
| Program | `ngui_example_button` (Skia preset) with `ngui-look-mac-liquid-glass.so`, once light, once dark |

Both builds ran without errors. The user did the clicks and screenshots.

| Item | light | dark | Observation |
| --- | --- | --- | --- |
| 1 Translucent | failed | failed | Light: the menu is not (semi-)transparent, nothing shows through blurred. Dark: not translucent, light gray with white text. The material has no effect (`desktop-glas.hell.png`, `desktop-glas.dunkel.png`). |
| 2 Shape | not checkable (material not visible) | not checkable (material not visible) | User: light "as before", dark "ok"; no difference from the previous opaque menu is discernible. |
| 3 Shadow | not checkable (material not visible) | not checkable (material not visible) | As item 2: light "as before", dark "ok". Whether the shadow comes from macOS could not be observed. |
| 4 Comparison | passed (comparison) | passed (comparison) | The native menu is translucent over the same background, the look's is not (`desktop-glas-nativ.hell.png`, `desktop-glas-nativ.dunkel.png`). Brightness, blur, edge, and shadow could therefore not be compared. |
| 5 Operating | passed | passed | Select an item, menu closes, selection changes; a click beside it closes. |

Conclusion: The glass material appears on the desktop neither in light nor in dark; the menu stays opaque. Cause not
investigated (code deliberately not touched). It would be worth checking whether the `NSVisualEffectView`
(`CocoaMaterials.mm`, `NSVisualEffectBlendingModeBehindWindow`) lies behind the menu window and whether the look still
draws the menu opaque.

# Short pass 2026-12-05 (3): menu bar, trace when resizing, Enter in the picker, reference images (after NewGUI #320 and #321)

| | |
| --- | --- |
| Date | 2026-12-05 |
| macOS | 26.7.3 |
| Revision | `64b7221` (repository), `527085b` (submodule `external/NewGUI`, merge of #321; #320 precedes it) |
| Program | `ngui_example_button` (Skia preset) with `ngui-look-mac-liquid-glass.so`, light with `NGUI_TRACE_FRAME=1`, dark without trace |

Both builds ran without errors. The user did the clicks and screenshots.

| Item | Result | Observation |
| --- | --- | --- |
| 1 Drag upward | failed | The title bar stays 24 pt below the menu bar (screenshot: menu bar ends at 66 px, title bar begins at 114 px, difference 48 px = 24 pt; `desktop-menueleiste.hell.png`). The limit from NewGUI #321 has no effect. |
| 2 Trace for it | failed | 0 lines "macOS: frame top … limited to …, allowed …" in `frame-trace.txt` (226 lines). So macOS's dragging does not ask the window `constrainFrameRect:toScreen:`. |
| 3 Release further up | failed | With the pointer in the menu bar, the window stops at a distance below the title bar and cannot be moved further. It does not disappear under the menu bar. |
| 4 Back | passed | The window follows the mouse without a jump. |
| 5 Trace when resizing | passed | User: works as expected. `grep -c "ignores the mouse"` = 16, `grep -c "takes the mouse"` = 15, `wc -l` = 226; the lines alternate, no run of "takes the mouse". |
| 6 Enter in the picker (dark) | passed | Green, red, and blue: the color changes immediately each time, the label shows the color code, not „… geklickt“ (… clicked). |
| 7 Keyboard navigation | passed | Was off beforehand; the user turned it on for item 8 and off again afterward. |
| 8 Rendering | passed | `tools/mac-reference/run.sh`: 212 images, `metrics.txt`, `colors.txt`. |
| 9 Adopting | passed | 48 images copied to `mac-reference/` (`colorwell-{default,minimal,expanded}-{disabled,active}`, `colorwell-default-focused`, `button-default-pressed`, `button-focused`, `textfield-focused`, each light/dark, 1x/2x). |

Lines with `focused=` from `metrics.txt`:

```
light colorwell-default-focused focused=yes
light button-focused focused=yes
light textfield-focused focused=yes
dark colorwell-default-focused focused=yes
dark button-focused focused=yes
dark textfield-focused focused=yes
```

Most important result: items 1 to 3 fail. The 24 pt remain, and the method is not asked while dragging.

# Short pass 2026-12-05 (2): Enter in the picker, mouse trace, menu bar (after NewGUI #318 and #319)

| | |
| --- | --- |
| Date | 2026-12-05 |
| macOS | 26.7.3 |
| Revision | `286e4ac` (repository), `c1f64d4` (submodule `external/NewGUI`, merge of #318; #319 precedes it) |
| Program | `ngui_example_button` (Skia preset) with `ngui-look-mac-liquid-glass.so`, light with `NGUI_TRACE_FRAME=1`, dark without trace |

Both builds ran without errors. The user did the clicks and screenshots.

| Item | Result | Observation |
| --- | --- | --- |
| 1 Enter in the picker | light passed; dark: screenshot present, result not explicitly confirmed | Green = 200 and Enter: the color is adopted immediately (`desktop-farbfeld-enter.hell.png`, `desktop-farbfeld-enter.dunkel.png`). |
| 2 Red and blue | not explicitly confirmed | The user reported only the green field; the screenshot shows red 200, green 200, blue 30. |
| 3 Default button | passed (light) | Enter in the color picker at the top triggers „Klick mich“, not adopting a value. Dark not explicitly confirmed. |
| 4 Mouse trace | passed with remark | `frame-trace.txt`: 124 lines, 23 "ignores the mouse", 45 "takes the mouse" (previously 814 of 939). Outside, no run of "ignores" lines. Remark: "takes the mouse" also appears several times in a row while the mouse is in the window (lines 6–41, partly with the same position). |
| 5 Click through the shadow | passed | 10 pt beside the edge the terminal becomes active, 2 pt inside NewGUI again. |
| 6 Move upward | window cannot be moved all the way to the menu bar | `desktop-menueleiste.hell.png`, `desktop-menueleiste-terminal.hell.png`. |
| 7 Measure | see below | |

Measured values for 7: screen `frame` 1512 × 982 pt, `visible` 1512 × 948 pt (origin 0, 0), `scale` 2. So the menu
bar is 982 − 948 = 34 pt (approx. 66 px = 33 pt in the screenshot). Distance from the menu bar to the visible top edge
of the title bar: NewGUI approx. 24 pt (menu bar ends at approx. 66 px, window top edge at approx. 114 px, divided by
2); Terminal approx. 0 pt (title bar begins immediately below). The values come from the screenshots and are accurate
to a few pixels. The lines "release: content …" did not appear in the trace; the last lines are "window system at
(776, 333): normal" (after resizing). The hypothesis (the frame with shadow extends beyond the title bar and is held
below the menu bar by macOS) fits the approx. 24 pt but is not proven.

# Short pass 2026-12-05: color wells `BColorWell` (after NewGUI #317)

| | |
| --- | --- |
| Date | 2026-12-05 |
| macOS | 26.7.3 |
| Revision | `93a152b` (repository), `6a3ad10` (submodule `external/NewGUI`, merge of #317) |
| Program | `ngui_example_button` (Skia preset) with `ngui-look-mac-liquid-glass.so`, once light, once dark |

Both builds ran without errors. The user did the clicks and screenshots. The page "Colors" with the three color wells
(Default, Minimal, Expanded) was checked.

| Item | light | dark | Observation |
| --- | --- | --- | --- |
| 1 Appearance | passed | passed | As described (`desktop-farbfeld.hell.png`, `desktop-farbfeld.dunkel.png`). |
| 2 Opening | passed | passed | Picker directly below the top well, ring blue (`desktop-farbfeld-picker.hell.png`, `desktop-farbfeld-picker.dunkel.png`). |
| 3 Choosing | passed | passed | Well, color picker at the top, and "Color: #…" follow immediately. |
| 4 Typing | **failed** | **failed** | Number in the green field replaced and Enter: the color is not adopted on Enter, only when the field loses focus. Same in both schemes. |
| 5 Closing | passed | passed | A click beside it, a click on the well (does not reopen), Escape, and switching applications close the picker. |
| 6 Other styles | passed | passed | Middle and bottom well (also the button with the color wheel) open and choose like the top one. |
| 7 Keyboard | passed | passed | Tab shows focus, Space opens, Escape closes, on all three wells. |

Bug in item 4 (not fixed): in the picker's number field, Enter does not adopt the typed value; only the loss of focus
adopts it. Reproducible, light and dark; whether only green or also red/blue are affected was not checked. A
screenshot `desktop-farbfeld-4.<hell|dunkel>.png` is not available.

Not checked: comparison with a real macOS color well (not at hand).

# Short pass 2026-12-05: source list and outline rows (after NewGUI #315/#316)

| | |
| --- | --- |
| Date | 2026-12-05 |
| macOS | 26.7.3 |
| Revision | `edcfa21` (repository), `522d080` (submodule `external/NewGUI`, merge of #316) |
| Program | `ngui_example_button` (Skia preset) with `ngui-look-mac-liquid-glass.so`, once light, once dark |

Both builds ran without errors. The user did the clicks and screenshots. The page is called „Listen“ (Lists) in the
program.

| Item | light | dark | Observation |
| --- | --- | --- | --- |
| 1 Background | passed | passed | Right list gray over the whole surface (set off lighter in light, darker in dark), also below the last row; left list without. |
| 2 Selection with focus | passed | passed | Row blue, rounded, inset at the sides, text white (light "BCheckBox", dark "Controls"). |
| 3 Selection without focus | passed | passed | Selection on the right gray, text blue (`desktop-2-start.hell.png`, `desktop-sourcelist-3.dunkel.png`). |
| 4 Carets | passed | passed | Carets point down/right, a click expands and collapses. |
| 5 Rows | passed | passed | Measured on the screenshot (2×), light: chevron ≈ 19 pt, top-level text ≈ 27.5 pt, +12 pt per level. A click on the chevron toggles, a click on the text selects. |
| 6 Comparison with Finder | passed | passed | According to the user, no visible deviation. |

Observation without judgment: in `desktop-sourcelist.dunkel.png`, no gray selection for "Storage Kit" is visible on
the left (simple) list, although the program shows „Gewählt: Storage Kit“ (Chosen: Storage Kit); in light it is
visible. Not part of the source list and not investigated further.

Screenshots: `desktop-sourcelist.hell.png`, `desktop-sourcelist.dunkel.png`, `desktop-sourcelist-3.dunkel.png`,
`desktop-2-start.hell.png` (all in `mac-reference/screenshots/`).

# Short pass 2026-12-05, second run (after look #48 and NewGUI #314: inner corner, resize cursor)

| | |
| --- | --- |
| Date | 2026-12-05 |
| macOS | 26.7.3 |
| Revision | `ddca62e` (repository), `fd5aafe` (submodule `external/NewGUI`, merge of #314) |
| Program | `ngui_example_button` (Skia preset) with `ngui-look-mac-liquid-glass.so`, light, `NGUI_TRACE_FRAME=1` |

Both builds ran without errors. The user did the clicks and screenshots. Trace: `mac-reference/frame-trace.txt`.

| Item | Result | Observation |
| --- | --- | --- |
| 1 Resizing, inner corner | passed | The right and left bottom corners can be resized along the whole visible rounding. The user captured a screenshot for documentation (`desktop-kurz-1.png`). |
| 2 Resizing, outer corner and edge | passed | Corner in the shadow and right edge resize as expected. |
| 3 Click through the shadow | passed | The window behind becomes active, traffic lights gray; a click 2 pt inside makes NewGUI active again. |
| 4 Moving | passed | Window follows the mouse, no leftovers, no flicker. |
| 5 Resize cursor | passed | Cursor as expected over edges and corners, arrow in the window and in the shadow. |

The two earlier bugs (inner corner, missing resize cursor) are fixed. The same task as in the section below, run a second time, with the same result; `frame-trace.txt` comes from this run.

# Short pass 2026-12-05 (after look #48 and NewGUI #314: inner corner, resize cursor)

| | |
| --- | --- |
| Date | 2026-12-05 |
| macOS | 26.7.3 |
| Revision | look `ddca62e`, NewGUI `fd5aafe` |
| Launch | light, `NGUI_WINDOW_FRAMES=look`, `NGUI_TRACE_FRAME=1` (`mac-reference/frame-trace.txt`) |

| No. | Item | Result | Observation |
| --- | --- | --- | --- |
| 1 | Resizing at the inner corner (bottom right and left) | passed | Window grows and shrinks as expected, resize cursor stays while dragging |
| 2 | Resizing at the outer corner and at the right edge | passed | as expected |
| 3 | Click through the shadow and cross-check inside | passed | Window behind active, traffic lights gray; a click inside activates again |
| 4 | Moving at the title bar | passed | follows the mouse, no leftovers, no flicker |
| 5 | Resize cursor at edges and corners | passed | as expected |

There were no bugs and no screenshots. No code was changed.

# Short pass 2026-12-05 (after NewGUI #313: resizing, shadow, moving)

| | |
| --- | --- |
| Date | 2026-12-05 |
| macOS | 26.7.3 |
| Revision | `43a849f` (repository), `e78dd0c` (submodule `external/NewGUI`, merge of #313) |
| Program | `ngui_example_button` (Skia preset) with `ngui-look-mac-liquid-glass.so`, light, `NGUI_TRACE_FRAME=1` |

Both builds ran without errors. The user did the clicks and screenshots. Trace: `mac-reference/frame-trace.txt`.

| Item | Result | Observation |
| --- | --- | --- |
| 1 Resizing, inner corner | **failed (partially)** | The window can be resized from inside as from outside as long as the mouse is only a few pixels inside the rounding (`desktop-fenster-vergrößern.png`). A few pixels further into the rounding it can no longer be resized (`desktop-fenster-nicht-vergrößern.png`). So the bug has become smaller but is not fixed. |
| 2 Resizing, outer corner and edge | passed | Corner in the shadow and right edge (up to 4 pt outside) resize; the limit is shown in `desktop-fenster-vergrößern-außen.png`. |
| 3 Click through the shadow | passed | A click 10 pt beside the window activates the window behind, traffic lights gray; a click 2 pt inside the edge makes NewGUI active again. |
| 4 Moving | passed | Window follows the mouse at the title bar, no leftovers, no flicker. |

On item 1: for presses in this area the trace says "macOS: ignores the mouse", i.e. macOS does not give the window the
mouse there; only at the spot where it takes it does "resize right bottom" appear. The exact time of the failure was
not noted; a separate screenshot `desktop-kurz-1.png` was not captured.

# Pass 2026-12-05 (after "Menu: column for the check mark" and NewGUI #305 to #311)

| | |
| --- | --- |
| Date | 2026-12-05 |
| macOS | 26.7.3 |
| Mac | MacBook Pro, Apple M1 Pro (Apple Silicon, arm64) |
| Revision | `2b0c936` (repository), `cfc0325` (submodule `external/NewGUI`) |
| Program | `ngui_example_button` (Skia preset) with `ngui-look-mac-liquid-glass.so`, `NGUI_CONTROL_LOOK=mac-liquid-glass NGUI_WINDOW_FRAMES=look` |

The commit "Menu: column for the check mark and rows like macOS" and the merges of NewGUI #305 to #311 were included
in the revision. Both builds ran without errors; the program printed no message about the look in either light or
dark. The user did the on-screen actions and screenshots; the agent did building, launching, and the report. Colors
were not measured from the screenshots. The screenshots for items 1, 3, 5, and 6 (light and dark) are newly captured;
those for items 7 and 8 are from the previous run (kept at the user's request); there are no new
`desktop-7-auswahl.hell.png` and `desktop-8.hell.png` in this run. There is no screenshot for items 2 and 4.

## Result

| Item | Light | Dark |
| --- | --- | --- |
| 1 Window (corners, shadow) | passed | passed |
| 2 Click through the shadow | passed | passed |
| 3 Menu | passed | passed |
| 4 Overlay scroll bar | passed | passed |
| 5 Lists | passed | passed |
| 6 Column headers | passed | passed |
| 7 Fixed bugs | passed (screenshots old, `auswahl` without screenshot) | passed (screenshots old) |
| 8 Moving and resizing | moving passed, resizing **partially failed** | passed (without new screenshot) |
| 9 Anything else noticeable | passed | passed |

### 1 Window

**Light and dark: passed.** `desktop-1-start.{hell,dunkel}.png`, `desktop-1-inaktiv.{hell,dunkel}.png`.
- Corners at top and bottom round, transparent outside the rounding; shadow all around, without a break at straight
  edges, without a black or white border. In dark, the shadow is less visible against the background, but present.
- Inactive: traffic lights and title gray, shadow still present.
- The tab bar is cut off on the right at "Ic…" (window too narrow for all tabs); not the subject of this check.

### 2 Click through the shadow

**Light and dark: passed.** A click about 10 pt to the left of the window made the window behind active and the
NewGUI window inactive. The cross-check (2 pt inside the edge) made NewGUI active (the user's statement; in dark first
answered with "no", confirmed as expected behavior when asked again).

### 3 Menu

**Light and dark: passed.** `desktop-3.hell.png`, `desktop-3.dunkel.png`.
- Corners round; the shadow is discernible in the screenshot only as a subtle edge (light and dark alike).
- Opens when clicking at the far right by the double arrow; the label „Skalenstriche:“ (Hash marks:) stays unchanged
  without a blue fill; check mark, text, and row height as expected, the text of the selected item sits over that of
  the button; highlight only when hovered, without offset at the top and bottom edges; a click triggers the item (the
  user's statements).

### 4 Overlay scroll bar

**Light and dark: passed.** The bar appears when scrolling, narrow, fades out after about 1 s, and widens with its
track when the mouse is on it (the user's statement, without screenshot).

### 5 Lists

**Light and dark: passed.** `desktop-5.hell.png`, `desktop-5.dunkel.png`. "Interface Kit" on the left blue, inset,
with round corners; in the outline on the right blue across the full width, square, text white; the selection on the
left then gray with dark (in dark: light) text. With an inactive window both gray, blue again when clicking back;
chevrons gray, expanding and collapsing by click (the user's statement).

### 6 Column headers

**Light and dark: passed.** `desktop-6.hell.png`, `desktop-6.dunkel.png`. Lines before "Name", „Größe“ (Size), and
„Geändert“ (Modified), none after the last column, line below; "Name" bold with a caret pointing up; rows without
lines. Sorting, caret, pressed header, changing the column width, and row selection as expected according to the user;
there is no more detailed description of the pressed header. In the dark screenshot the window is inactive (gray
traffic lights).

### 7 Fixed bugs

**Light and dark: passed (the user's statements).** The screenshots are those of the previous run:
`desktop-7-{textfeld,teiler,fortschritt,notizen,dateien}.{hell,dunkel}.png`, `desktop-7-auswahl.dunkel.png`. There is
no screenshot for `auswahl` light. `textfeld` and `teiler` light as well as `auswahl` and `fortschritt` dark are partly
byte-identical files and document only one of the topics.

### 8 Moving and resizing

- **Moving (light and dark): passed**, without leftovers, flicker, or black areas.
- **Resizing light: partially failed.** To the first question the user answered "resizing doesn't work anymore"
  (corner and edges "no"). On closer checking, the window could be resized at the **bottom right corner just
  outside** (3 pt in the shadow) and at the **right edge** (2 pt outside), **but not at the corner just inside the
  rounding (3 pt)**. According to the instructions, the corner is expected to reach 8 pt into the window.
  A more precise reproduction (position, whether the window is moved instead or nothing happens) is not available;
  the user does not know whether it is the same after a restart.
- **Resizing dark: passed**: inner and outer corner, the other edges and corners; without individual details on
  left/top. So light and dark behave differently in the inner area of the corner; not clarified whether this is due
  to the window's state (already moved or resized before).
- Screenshots: `desktop-8.hell.png` and `desktop-8.dunkel.png` are those of the previous run, not newly captured.
- The mouse pointer over the edges was not checked (known, as described in the prompt).

### 9 Anything else noticeable

Light and dark: nothing reported.

# Pass 2026-12-04, third run (after "Menu: column for the check mark" and NewGUI #305 to #311)

| | |
| --- | --- |
| Date | 2026-12-04 |
| macOS | 26.7.3 |
| Mac | MacBook Pro, Apple M1 Pro (Apple Silicon, arm64) |
| Revision | `8809202` (repository), `28217a6` (submodule `external/NewGUI`) |
| Program | `ngui_example_button` (Skia preset) with `ngui-look-mac-liquid-glass.so`, `NGUI_CONTROL_LOOK=mac-liquid-glass NGUI_WINDOW_FRAMES=look` |

The commit "Menu: column for the check mark and rows like macOS" and the merges of NewGUI #305 to #311 were included
in the revision. Both builds ran without errors; the program printed no message about the look in either light or
dark. The user did the on-screen actions and screenshots; the agent did building, launching, and the report. Colors
were not measured from the screenshots. The screenshots of the same name from earlier passes in
`mac-reference/screenshots/` have been replaced. There is no screenshot for item 2 (the click can be observed on
screen).

## Result

| Item | Light | Dark |
| --- | --- | --- |
| 1 Window (corners, shadow) | passed | passed |
| 2 Click through the shadow | passed | passed |
| 3 Menu | passed | passed |
| 4 Overlay scroll bar | passed | passed |
| 5 Lists | passed | passed |
| 6 Column headers | passed | passed |
| 7 Fixed bugs | passed | passed (selection color see 9) |
| 8 Moving and resizing | passed (pointer see below) | passed (pointer see below) |
| 9 Anything else noticeable | 2 findings | 2 findings |

### 1 Window

**Light and dark: passed.** `desktop-1-start.{hell,dunkel}.png`, `desktop-1-inaktiv.{hell,dunkel}.png`.
- Corners at top and bottom round, transparent outside the rounding, no square rectangle.
- Shadow all around (top, bottom, left, right), without a break at straight edges, without a black or white border. In
  the screenshot with the menu (`desktop-3`) it extends furthest at the bottom.
- Inactive: traffic lights and title gray, shadow still present. In the dark run the menu bar then showed "Finder"; so
  the click went to the Finder instead of the striped window.

### 2 Click through the shadow

**Light and dark: passed.** A click about 10 pt to the left of the window went to the window behind, the NewGUI window
became inactive. The cross-check (2 pt inside the edge) made it active (the user's statement).

### 3 Menu

**Light and dark: passed.** `desktop-3.hell.png`, `desktop-3.dunkel.png`.
- Corners round; in light a soft shadow only faintly discernible, in dark not discernible (border line visible).
- Rows 48 px = 24 pt high in the screenshot; check mark about 15 pt from the left edge, text about 26 pt; the text of
  the selected item („Unten“ (Bottom)) is at the height of the button text. According to the user, the check mark is
  now further from the edge, "that's right now".
- Highlight when hovered correct at the top and bottom edges, a click triggers the item (the user's statement).
  Opening at the far right by the double arrow was not reported separately; the menu opened during the tests.

### 4 Overlay scroll bar

**Light and dark: passed.** The bar appears when scrolling, narrow, fades out after about 1 s, and widens with its
track when the mouse is on it (the user's statement, without screenshot).

### 5 Lists

**Light and dark: passed.** `desktop-5.hell.png`, `desktop-5.dunkel.png`. Left without focus gray, inset, round
corners, 24 pt high; right blue across the full width, square; chevrons gray. With an inactive window both selections
gray, blue when clicking back, a click on chevrons expands and collapses (the user's statement).

### 6 Column headers

**Light and dark: passed.** `desktop-6.hell.png`, `desktop-6.dunkel.png`. Bar 56 px = 28 pt, lines before "Name",
„Größe“, and „Geändert“, none after the last column, line below; "Name" bold with a caret pointing up; rows 24 pt
without lines. Sorting, change of the caret, pressed header, changing the column width, and row selection "as
described" according to the user. There is no more detailed description of the pressed header.

### 7 Fixed bugs

**Light and dark: passed.** `desktop-7-{textfeld,teiler,fortschritt,notizen,dateien}.{hell,dunkel}.png`,
in dark additionally `desktop-7-auswahl.dunkel.png`.
- `textfeld`: descenders fully visible ("gjpqy" typed in light, "gpqjy" in dark).
- `teiler`: thin gray line, in dark no white bar.
- `fortschritt`: no white area behind the bar.
- `notizen`: 日本語, 한국어, ไทย, Ελληνικά, Arabic, and Hebrew appear as text, no boxes.
- `dateien`: rows reach the right edge, „Geändert“ fully readable.
- `textfeld`/`teiler` light are the same file.

### 8 Moving and resizing

**Light and dark: passed.** `desktop-8.hell.png`, `desktop-8.dunkel.png`.
- Moving at the title bar: frame, corners, and shadow follow without leftovers, flicker, or black areas.
- Resizing at the bottom right corner works (the width is no longer limited); the screenshots show the enlarged
  window with correct corners and shadow. Edges and corners behave as expected: on the left and top the edge moves,
  the opposite one stays put (the user's statement, light). Dark: "all done", without individual details.
- Known, as described in the prompt: the mouse pointer does not change over the edges.
- The distinction "just inside" and "just outside" the rounding was not reported separately.

### 9 Anything else noticeable

No drawing errors, flicker, or wrong colors reported. Two findings, not fixed:
- **Text selection in the field "Name":** In light the selected text has a **black** background with white text
  (`desktop-7-fortschritt.hell.png`), in dark a **light gray** one with dark text (`desktop-7-auswahl.dunkel.png`).
  On macOS the selection of a field with focus would be blue. How the text was selected (double-click, ⌘A) is not
  known. Reproducible on this Mac.
- **Label „Skalenstriche:“ highlighted blue** while the menu is open (`desktop-3.hell.png`,
  `desktop-3.dunkel.png`). Reproducible in light and dark. Not clarified whether it was already like that before
  opening (the follow-up question went unanswered).

# Pass 2026-12-04, second run (after fixes #35 and NewGUI #304)

| | |
| --- | --- |
| Date | 2026-12-04 |
| macOS | 26.7.3 |
| Mac | MacBookPro18,3, Apple M1 Pro (Apple Silicon, arm64) |
| Revision | `dc12544` (repository), `4724de3` (submodule `external/NewGUI`) |
| Program | `ngui_example_button` (Skia preset) with `ngui-look-mac-liquid-glass.so`, `NGUI_CONTROL_LOOK=mac-liquid-glass NGUI_WINDOW_FRAMES=look` |

The merges of #30, #31, #35 (look) and #297, #298, #300, #304 (NewGUI) were included in the revision. Both builds ran
without errors; the program printed no message about the look in either light or dark. The user did the on-screen
actions and screenshots. Colors were not measured from the screenshots. The screenshots of the same name from the
earlier pass in `mac-reference/screenshots/` have been replaced.

## Result

| Item | Light | Dark |
| --- | --- | --- |
| 1 Window (corners, shadow) | passed | passed |
| 2 Click through the shadow | passed | passed |
| 3 Menu | passed (remarks) | passed (remark) |
| 4 Overlay scroll bar | passed | passed |
| 5 Lists | passed | passed |
| 6 Column headers | passed | passed |
| 7 Fixed bugs | passed (remark on `notizen`) | passed (remarks) |
| 8 Moving and resizing | moving passed, resizing **failed** | resizing **failed** |
| 9 Anything else noticeable | passed | passed |

### 1 Window

**Light and dark: passed.** `desktop-1-start` and `desktop-1-inaktiv` (each `.hell.png` and `.dunkel.png`).
The corners at top and bottom are round, the shadow runs all around without interruption and breaks off at no straight
edge, in the active as in the inactive state (inactive: traffic lights gray, shadow weaker). No square edge, no black
or white frame. This fixes the bug of the first run (no shadow, square edges).

### 2 Click through the shadow

**Light and dark: passed.** `desktop-2.hell.png`, `desktop-2.dunkel.png`. A click about 10 pt beside the window into
the shadow went to the window behind, the NewGUI window became inactive. The cross-check (2 pt inside the edge) made it
active. In the dark run "Terminal" then appeared in the menu bar, so a window other than the striped window lay under
the click; irrelevant for the test.

### 3 Menu

**Light and dark: passed.** `desktop-3.hell.png`, `desktop-3.dunkel.png`.
- Round corners and a soft shadow, no more black rectangle (fixed with NewGUI #304).
- Light: a fine gray line runs around the menu on all four sides. The menu shadow can hardly be told apart from the
  window shadow in the screenshot. The check mark at the selected item sits very close to the left edge.
- Dark: whether the shadow and the fine line are present cannot be discerned against the dark background (not
  checkable).
- An item is highlighted exactly when the mouse is on it; no shift at the top or bottom edge. A click on an item
  triggers it.

### 4 Overlay scroll bar

**Light and dark: passed.** `desktop-4.hell.png`, `desktop-4.dunkel.png`. The bar appears when scrolling, disappears
about 1 s afterward, and widens with its track when the mouse is on it.

### 5 Lists

**Light and dark: passed.** `desktop-5.hell.png`, `desktop-5.dunkel.png`. Selection on the left blue with focus, inset
and with round corners, gray without focus; on the right blue across the full width, square; with an inactive window
both gray; chevrons gray, a click expands and collapses.

### 6 Column headers

**Light and dark: passed.** `desktop-6.hell.png`, `desktop-6.dunkel.png`. Bar, separators, carets, sorting, pressed
header, changing the column width, and row selection as expected (observations reported by the user: "everything as
expected"). In the dark screenshot the column „Geändert“ is cut off on the right, see item 7.

### 7 Fixed bugs

**Light and dark: passed, with remarks.** `desktop-7-{textfeld,teiler,fortschritt,notizen,dateien}.{hell,dunkel}.png`.
The user reported all five as fixed.
- `notizen`: Chinese and Japanese characters are missing on both screenshots (gap after "→"). According to the user,
  the text was visible on screen (light). The discrepancy between screen and screenshot is unexplained.
- `dateien` dark: on the screenshot „Geändert“ is cut off on the right (complete in light), although the user reported
  "as expected". Not checked further, since the window cannot be resized (item 8).
- `teiler` and `fortschritt` (dark) as well as `textfeld` and `teiler` (light) are each the same file.

### 8 Moving and resizing

**Light and dark: failed (resizing).** `desktop-8.hell.png`, `desktop-8.dunkel.png` (window at its original size,
since it could not be resized).
- Moving at the title bar: without errors; frame, corners, and shadow follow without leftovers, flicker, or black
  areas.
- Resizing at the bottom right corner, both just inside the rounding and just outside in the shadow: the window does
  **not** get larger, the mouse pointer does not change (reported in light; dark: the window cannot be resized). So
  the corner from look #35 (8 pt in, 5 pt out) has no effect on this Mac.
- Green button (light): enlarges only vertically and moves the window to the center.
- Not determined: cause (not checked, not changed).

### 9 Anything else noticeable

In light and dark the user explicitly confirmed: no flicker, no wrong colors, no incorrectly drawn frames.

# Pass 2026-12-04 (after fixes #30, #31 and NewGUI #297, #298, #300)

| | |
| --- | --- |
| Date | 2026-12-04 |
| macOS | 26.7.3 |
| Mac | MacBookPro18,3, Apple M1 Pro (Apple Silicon, arm64) |
| Revision | `648438e` (repository), `492be2b` (submodule `external/NewGUI`) |
| Program | `ngui_example_button` (Skia preset) with `ngui-look-mac-liquid-glass.so`, `NGUI_CONTROL_LOOK=mac-liquid-glass NGUI_WINDOW_FRAMES=look` |

The program printed no message about the look in either light or dark (also with `SDL_RENDER_DRIVER=opengl`). Both
builds ran without errors. The screenshots are in `mac-reference/screenshots/`; the files of the same name from the
earlier pass (`desktop-3` to `desktop-6`) have thus been replaced. Colors were not measured from the screenshots.

## Result

| Item | Light | Dark |
| --- | --- | --- |
| 1 Window (corners, shadow) | failed (no shadow, square edges) | failed (no shadow, square edges) |
| 2 Click through the shadow | passed | passed |
| 3 Menu | failed (black rectangle instead of shadow) | failed (black rectangle instead of shadow) |
| 4 Overlay scroll bar | passed | passed |
| 5 Lists | passed | passed |
| 6 Column headers | passed | passed |
| 7 Fixed bugs | all fixed | all fixed |
| 8 Moving and resizing | moving passed, resizing failed | resizing failed |
| 9 Anything else noticeable | see below | see below |

### 1 Window

**Light and dark: failed.** `desktop-1-start`, `desktop-1-inaktiv`, `desktop-1-opengl` (each `.hell.png` and
`.dunkel.png`).

| Variant | Shadow | Observation |
| --- | --- | --- |
| start (active) | none (top, bottom, left, right) | corners at top and bottom round |
| inactive | none | traffic lights gray |
| OpenGL | none | like `start` |

- Around the window surface lies a thin, slightly tinted rectangle with square corners (gray in light, tinted violet on
  the stripes in dark). So the area outside the round corners is not transparent. A black or white border was not
  seen.
- The shadow is missing in all variants, even at the first launch. The renderer makes no difference.

### 2 Click through the shadow

**Light and dark: passed.** A click about 10 pt to the left of the window activates the striped window, NewGUI's
traffic lights turn gray. The cross-check (2 pt inside the edge) activates NewGUI again. No separate screenshot.

### 3 Menu

**Light and dark: failed.** `desktop-3.hell.png`, `desktop-3.dunkel.png` (pop-up „Skalenstriche“).

- The menu's corners are round, but around the menu lies a **black, rectangular frame** instead of a shadow (the area
  for the shadow is drawn opaque black). In light this is very noticeable, in dark less so.
- The highlight is on the item under the mouse („Oben“ (Top)), without visible offset at the top and bottom edges. A
  click on an item triggers it.
- **Additional finding:** The pop-up opens only when clicking near the text, not on the whole area of the element.

### 4 Overlay scroll bar

**Light and dark: passed.** `desktop-4.hell.png`, `desktop-4.dunkel.png`. The bar appears when scrolling, narrow,
fades out after about 1 s, and widens with its track when the mouse is on it.

### 5 Lists

**Light and dark: passed.** `desktop-5.hell.png`, `desktop-5.dunkel.png`. Everything as expected: "Interface Kit"
blue, inset, round, white text; the outline blue across the full width and square, the selection on the left then
gray; with an inactive window both gray, blue again after clicking back; gray chevrons that expand and collapse.

### 6 Column headers

**Light and dark: passed.** `desktop-6.hell.png`, `desktop-6.dunkel.png`. Everything as described: plain bar,
"Name" bold with a caret, a click on "Name" and "Size" switches caret and order, pressed header and column dragging
as expected (the darkening is unmeasured), row selection blue, square, with white text.

### 7 Fixed bugs of the last pass

**Light and dark: all fixed.** `desktop-7-<zusatz>.<hell|dunkel>.png`.

- `textfeld`: descenders of "gjpqy" fully visible.
- `teiler`: thin gray line, in dark no white bar.
- `fortschritt`: behind the bar lies only the gray track (gray in light, slightly lighter gray in dark), no white
  area.
- `notizen`: Arabic, Chinese, Japanese, Korean, Thai, Greek, and Hebrew characters appear as text, no boxes.
- `dateien`: rows reach the right edge, without a gray stripe; „Geändert“ is fully readable in light and dark.

### 8 Moving and resizing

**Failed (resizing).** `desktop-8.hell.png`, `desktop-8.dunkel.png`.

- Moving at the title bar: without artifacts (confirmed in light; not explicitly reported in dark).
- Resizing at the bottom right corner: the window can **not** be resized. The green traffic-light button enlarges
  only in height, not in width. Possible cause (not checked, not changed): the resize area in the look is only 3 pt
  (`libmaclook/libmaclook/mac_window_decorator.cpp`, `kResizeCorner`).

### 9 Anything else noticeable

- **Distance to the menu bar:** The NewGUI window cannot be moved up to the menu bar; a gap remains (visible on
  `desktop-1-start.dunkel.png`).
- **Menu:** black frame and click area of the pop-up, see item 3.
- **File names:** Three screenshots were renamed after creation so that they follow the scheme
  (`desktop-7-notizen.hell.png`, `desktop-8.hell.png`, `desktop-7-dateien.dunkel.png`).
- **Open:** `desktop-2` has no screenshot (optional according to the instructions).

---

# Earlier pass 2026-12-04

| | |
| --- | --- |
| Date | 2026-12-04 |
| macOS | 26.7.3 |
| Mac | MacBookPro18,3, Apple M1 Pro (Apple Silicon, arm64) |
| Revision | `580dabd` (repository), `5cfcc7a` (submodule `external/NewGUI`) |
| Program | `ngui_example_button` (Skia preset) with `ngui-look-mac-liquid-glass.so`, `NGUI_CONTROL_LOOK=mac-liquid-glass NGUI_WINDOW_FRAMES=look` |

The program printed no message about the look plugin in either light or dark. The screenshots are in
`mac-reference/screenshots/`. Colors were not measured from the screenshots.

## Result

| Item | Light | Dark |
| --- | --- | --- |
| 1 Window (corners, shadow) | failed | failed |
| 2 Click through the shadow | passed | passed |
| 3 Menu | passed (macOS menu bar only) | passed (macOS menu bar only) |
| 4 Overlay scroll bar | passed | passed (behavior not confirmed) |
| 5 Lists | passed | passed |
| 6 Column headers | passed | passed |
| 7 Anything else noticeable | see below | see below |

## 1 Window

**Light: failed.**
`desktop-1-hell.png`, `desktop-1b.hell.png`, `desktop-1c.hell.png`, `desktop-1d.hell.png`.

- The window surface has round corners, but around the window lies a thin gray line with square corners (also at the
  bottom).
- The shadow is missing after launch. It appears only when you switch the look and switch back, and not always
  then.
- It disappears as soon as the window is inactive.
- When it appears, it is sometimes only on the right (`desktop-1b.hell.png`), sometimes all around, but with a
  rectangular break at the top (`desktop-1c.hell.png`, `desktop-1d.hell.png`: vertical edge at the top border).

**Dark: failed.** `desktop-1.dunkel.png`, `desktop-2.dunkel.png`.

- Round corners and the same gray square line around the window. Without a striped window behind it and without a
  shadow (first screenshot).
- On `desktop-2.dunkel.png` the shadow is only on the right and bottom; it is missing at the top and left. There,
  console text lay behind the window, not the striped window.

## 2 Click through the shadow

**Light and dark: passed.** A click into the shadow activates the window behind. The cross-check (2 pt inside the
edge) activates the NewGUI window. In light, the cross-check already takes effect on the gray border line, i.e.
slightly outside the window surface. Screenshots: `desktop-2.dunkel.png`; for light there is no separate screenshot
(`desktop-1c.hell.png` shows the shadow).

## 3 Menu

**Light and dark: passed, with limitations.** `desktop-1d.hell.png`, `desktop-3.dunkel.png`.

- The window has no menu of its own. The menu comes from macOS's menu bar at the top of the screen ("Text": „Normal“
  (Plain), „Fett“ (Bold), „Groß“ (Large), „Rot“ (Red)).
- It has round corners and a shadow, is translucent, and the items react to the mouse and can be triggered.
- In Dark Mode the menu stays light because macOS's menu bar follows the system appearance, not `NGUI_COLOR_SCHEME`.
- Checking the hover edges against a shadow offset in NewGUI's own menu is **not checkable** (no menu in the
  window).

## 4 Overlay scroll bar

- **Light: passed.** `desktop-4.hell.png` (mouse over the bar). The bar appears when scrolling, fades out after about
  1 s, and widens when the mouse is on it. The track is barely visible because the list background is also gray.
  `mouse-over-scrollbar-track.png` shows a detail with a wide bar and a light track on mouse contact (added by the
  user).
- **Dark: passed.** `desktop-4.dunkel.png`. Bar and track are visible.

## 5 Lists

**Light and dark: passed.** `desktop-5.hell.png`, `desktop-5.dunkel.png`.

- On the left "Interface Kit" is inset, round, and gray; on the right the row is blue across the full width and
  square.
- The chevron points right (collapsed) or down (expanded) and expands and collapses.
- With an inactive window both selections are gray (`desktop-5.dunkel.png` shows this state). When clicking back, the
  selection of the list with focus turns blue again (the user's observation, not documented by a screenshot).

## 6 Column headers

**Light and dark: passed.** `desktop-6.hell.png`, `desktop-6.dunkel.png`.

- The header bar is plain, with short separators and a line below. "Name" is bold, with a caret pointing up on the
  right.
- A click on "Name" and "Size" switches caret, bold type, and order as expected. A header held pressed and column
  dragging behave as expected (the darkening is unmeasured).
- The selected row is blue across the full width, square, with white text.

## 7 Anything else noticeable

- **Dark, drawing error:** The vertical divider between the columns of the page „Bedienelemente“ (Panels) is white
  (`desktop-1.dunkel.png`, `desktop-4.dunkel.png`), likewise in „Listen“ (`desktop-5.dunkel.png`). Behind the
  progress bar lies a white area.
- **Font:** On the page „Notizen“ (Notes) the text shows boxes instead of the Arabic and Asian characters
  (`desktop-2-hell-notizen.png`): system fonts do not take effect.
- **Text field, descenders** (added later by the user): In the field "Name", the descender of the "g" in "Otto
  Gugenheim" is cut off (`desktop-1b.hell.png`). The text view was too short for the line of Noto Sans; fixed, see
  `mac-look-measurements.md` (text field).
- **Table „Dateien“ (Files):** The column „Geändert“ is cut off on the right („Mo. 24 Nov. 202“, see
  `desktop-6.hell.png`).
- **Deviating file names:** `desktop-1-hell.png` and `desktop-2-hell-notizen.png` do not follow the scheme
  `desktop-<punkt>.<hell|dunkel>.png`.
- Not tested: moving and resizing the window.
