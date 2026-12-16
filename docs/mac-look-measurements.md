# Measurements of the macOS look

Measured values of the native AppKit controls of **macOS 26.7 (Liquid Glass)**, the reference for a look of our own, `mac`. The values are internal points of comparison; the look is drawn independently. The reference images they come from are in `mac-reference/` (for comparison only, not assets of the look).

**Source and repetition:** `tools/mac-reference/run.sh` renders the controls (light/dark, 1x/2x, window active) to `build/mac-reference/`; the checked-in state is in `mac-reference/`. `analyze.py` measures the PNGs (Pillow and numpy required). Lengths in points (pt), colors sRGB.

**Accuracy:** Radii are estimated by a circle fit on the 2x images (±0.5 pt). For text fields the visible bounds include the 1-pt border line, for sliders the shadow.

## 1. Dimensions and radii

| Control | Frame size (pt) | Visible (pt) | Radius (pt) | Shape |
|---|---|---|---|---|
| Push button | Height 24, width = text + 24 | 65 × 24 | 6 | Rectangle with rounded corners |
| Pop-up button | 94 × 24 | 94 × 24 | 6 | like the button (#EBEBEB / #303030); double arrow on the right, center 13.75 pt from the right edge: two chevrons of 6 × 3 pt each, 3.2 pt apart, 1.4 pt thick, in the color of the control text (#242424 / #DFDFDF) |
| Segmented control | Height 24 | 148 × 24 (3 segments) | 6 | Track #EBEBEB / #303030 (over the tab view: black or white 8 % over the background); selected segment full height in the accent color (#0077F9 / #067DFF), radius 6, label white |
| Stepper | 20 × 26 | 20 × 26 | 6 | two halves in the color of the button, between them a line of 0.5 pt (#D4D4D4 / #444444); chevrons of ≈ 10 × 4 pt each in the color of the control text |
| Checkbox | Box 16 × 16 | 16 × 16 | 4.5–5 | check mark white on accent color |
| Radio button | Circle 16 × 16 | 16 × 16 | 8 | dot white on accent color |
| Switch | 54 × 24 | 54 × 24 | 12 | capsule in the accent color (on); knob 32 × 20, inset 2 pt, white (dark: white 85 % over the track, #DAECFF), with a soft shadow below it |
| Slider (horizontal) | Height 24 | track 6 pt thick, knob 20 × 16 | track 3, knob 8 | capsule track, accent on the left (#0077F9 / #067DFF), #E6E6E6 / #343434 on the right; knob white with a soft shadow, dark #DDDDDD with a dark edge at the bottom |
| Progress bar | Height 12 | bar 8 pt high | 4 | capsule; track #F0F0F0 / #303030 with a 0.5-pt border #DFDFDF / #383838, fill #007AFF without a border |
| Text field | 140 × 22 | 142 × 24 | 6 (outside) | ring 1 pt outside the frame, document color inside; the text selection starts 6 pt to the right of and 3 pt below the frame |
| Search field | 160 × 22 | 162 × 26 | 13 | capsule |
| Combo box | 140 × 24 | 142 × 26 | 6–7 | like the text field |
| Group box | any | – | 11.5 | fill #F7F7F7 / #252525, no border, title above (box 160 × 80: title 12 pt, surface 160 × 68) |
| Tab view (surface) | any | – | 5 | fill #F7F7F7 / #252525 with a soft border (1 pt: outside #ECECEC / #404040, inside #F4F4F4 / #313131); the tabs as a segmented control centered on the top edge, the surface starts at their middle |
| Separator | 1 pt | 1 pt | 0 | `separator` color |
| Scroll bar | Width 17 (standard) | track 11 pt, knob 8 pt thick | knob capsule | see 4 |
| Slider tick marks | – | 2 × 2 pt | ≈ 0.5 | squares #BDBDBD / #565656 with a lighter border, 4 pt below the track, 14 pt apart across the knob's travel |
| System font | SF, 13 pt (small 11, label 10) | | | |

## 2. Lines

| Element | Width | Color light / dark |
|---|---|---|
| Text field border | 1 pt | #E8E8E8 / #272727 (then the fill) |
| Search field border | 1 pt | #E8E8E8 / #313131 |
| Scroll view border | 1 pt | #E5E5E5 / #353535 |
| Separator | 1 pt | #E6E6E6 / #343434 |
| Buttons, checkbox, radio, segmented | **no** border line, only the fill | – |
| Tab surface | 0–1 pt, soft gradient toward the edge | #ECECEC → #F7F7F7 / #404040 → #252525 |
| Group box | none (fill up to the edge, `box.*.2x.png`) | – |

## 3. Colors

| Role | Light | Dark |
|---|---|---|
| Window background | #FFFFFF | #1E1E1E |
| Document/text field background | #FFFFFF | #1E1E1E |
| Button (normal) | #EBEBEB | #303030 |
| Button (pressed) | #D4D4D4 | #444444 |
| Button (disabled) | #F5F5F5 | #262626 |
| Default button | #007AFF | #007AFF |
| Checkbox/radio off | #E6E6E6 | #343434 |
| Checkbox/radio on | #0077F9 | #067DFF |
| Checkbox disabled (on) | #8FC2FB | #154981 |
| Switch on | #0077F9 | #067DFF |
| Progress | #007AFF | #007AFF |
| Group box / tab surface | #F7F7F7 | #252525 |
| Accent (system) | #007AFF | #007AFF |
| Selection (content) | #0064E1 | #0059D1 |
| Selection (inactive) | #DCDCDC | #464646 |
| Text field text selection | #B3D7FF | #3F638B |
| Text | #000000 | #FFFFFF |
| Text (control) | #000000 85 % | #FFFFFF 85 % |
| Text (disabled) | #000000 25 % | #FFFFFF 25 % |
| Placeholder, secondary | #000000 50 % | #FFFFFF 55 % |
| Separator | #000000 10 % | #FFFFFF 10 % |
| Link | #0068DA | #419CFF |
| Keyboard focus (ring) | #0067F4 50 % | #1AA9FF 50 % |

All surfaces are **solid** (no vertical gradient). The macOS 26 look does without bevels: depth comes only from the fill color and the shadows of the slider knob and the switch.

### System accent color (`controlAccentColor`)

#### Multicolor

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: not set

| Color | Light | Dark |
|---|---|---|
| controlAccentColor (what NewGUI reads) | #007AFF | #007AFF |
| selectedContentBackgroundColor (list selection) | #0064E1 | #0059D1 |
| unemphasizedSelectedContentBackgroundColor (selection without focus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (focus ring) | #0067F4 50 % | #1AA9FF 50 % |
| selectedTextBackgroundColor (text selection) | #B3D7FF | #3F638B |
| linkColor (link) | #0068DA | #419CFF |

#### Blue

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: 4

| Color | Light | Dark |
|---|---|---|
| controlAccentColor (what NewGUI reads) | #007AFF | #007AFF |
| selectedContentBackgroundColor (list selection) | #0064E1 | #0059D1 |
| unemphasizedSelectedContentBackgroundColor (selection without focus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (focus ring) | #0067F4 50 % | #1AA9FF 50 % |
| selectedTextBackgroundColor (text selection) | #B3D7FF | #3F638B |
| linkColor (link) | #0068DA | #419CFF |

#### Green

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: 3

| Color | Light | Dark |
|---|---|---|
| controlAccentColor (what NewGUI reads) | #62BA46 | #62BA46 |
| selectedContentBackgroundColor (list selection) | #4DA033 | #43932A |
| unemphasizedSelectedContentBackgroundColor (selection without focus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (focus ring) | #4EAB30 50 % | #8DF56C 50 % |
| selectedTextBackgroundColor (text selection) | #D0EAC8 | #5C7654 |
| linkColor (link) | #0068DA | #419CFF |

With Multicolor and with Blue, `controlAccentColor` returns the same value (#007AFF, light and dark alike); all other rows are identical as well. With Blue, `selectedContentBackgroundColor` (#0064E1 / #0059D1) and `keyboardFocusIndicatorColor` (#0067F4 / #1AA9FF, 50 % each) match the measured values of the color table above; there is no deviation.

With Green, macOS derives the shades from the accent color: selection #4DA033 / #43932A and focus ring #4EAB30 / #8DF56C (50 % each) for `controlAccentColor` #62BA46; so the selection is darker than the accent, and the focus ring differs between light and dark. `unemphasizedSelectedContentBackgroundColor` and `linkColor` stay unchanged.

#### Purple

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: 5

| Color | Light | Dark |
|---|---|---|
| controlAccentColor (what NewGUI reads) | #953D96 | #A550A7 |
| selectedContentBackgroundColor (list selection) | #7D2A7E | #803482 |
| unemphasizedSelectedContentBackgroundColor (selection without focus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (focus ring) | #842685 50 % | #DC78DE 50 % |
| selectedTextBackgroundColor (text selection) | #DFC5E0 | #705771 |
| linkColor (link) | #0068DA | #419CFF |

#### Pink

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: 6

| Color | Light | Dark |
|---|---|---|
| controlAccentColor (what NewGUI reads) | #F74F9E | #F74F9E |
| selectedContentBackgroundColor (list selection) | #D93B86 | #C93379 |
| unemphasizedSelectedContentBackgroundColor (selection without focus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (focus ring) | #EC398D 50 % | #FF77D4 50 % |
| selectedTextBackgroundColor (text selection) | #FDCBE2 | #89576E |
| linkColor (link) | #0068DA | #419CFF |

#### Red

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: 0

| Color | Light | Dark |
|---|---|---|
| controlAccentColor (what NewGUI reads) | #E0383E | #FF5257 |
| selectedContentBackgroundColor (list selection) | #C4262B | #D13539 |
| unemphasizedSelectedContentBackgroundColor (selection without focus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (focus ring) | #D32127 50 % | #FF7A80 50 % |
| selectedTextBackgroundColor (text selection) | #F6C4C5 | #8B5759 |
| linkColor (link) | #0068DA | #419CFF |

#### Orange

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: 1

| Color | Light | Dark |
|---|---|---|
| controlAccentColor (what NewGUI reads) | #F7821B | #F7821B |
| selectedContentBackgroundColor (list selection) | #D96B0A | #C96003 |
| unemphasizedSelectedContentBackgroundColor (selection without focus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (focus ring) | #EC7002 50 % | #FFB33A 50 % |
| selectedTextBackgroundColor (text selection) | #FDDABB | #896647 |
| linkColor (link) | #0068DA | #419CFF |

#### Yellow

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: 2

| Color | Light | Dark |
|---|---|---|
| controlAccentColor (what NewGUI reads) | #FFC726 | #FFC600 |
| selectedContentBackgroundColor (list selection) | #E1AC15 | #D19E00 |
| unemphasizedSelectedContentBackgroundColor (selection without focus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (focus ring) | #F4B90E 50 % | #FFFF1A 50 % |
| selectedTextBackgroundColor (text selection) | #FFEEBE | #8B7A3F |
| linkColor (link) | #0068DA | #419CFF |

#### Graphite

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: -1

| Color | Light | Dark |
|---|---|---|
| controlAccentColor (what NewGUI reads) | #989898 | #8C8C8C |
| selectedContentBackgroundColor (list selection) | #808080 | #696969 |
| unemphasizedSelectedContentBackgroundColor (selection without focus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (focus ring) | #99999E | #C3C3C3 50 % |
| selectedTextBackgroundColor (text selection) | #E0E0E0 | #696969 |
| linkColor (link) | #0068DA | #419CFF |

For the other accents, too, the selection is derived darker than the accent. Red, Purple, Yellow and Graphite return **different** `controlAccentColor` values for light and dark (Red #E0383E / #FF5257, Purple #953D96 / #A550A7, Yellow #FFC726 / #FFC600, Graphite #989898 / #8C8C8C); Pink, Orange, Green and Blue return the same value in both appearances. For Graphite the script prints the light focus ring as #99999E without a percentage.

## 4. Window frame, menu, scroll bar, hover

Source: `MacReferenceWindow.swift` (frame and menu from the real AppKit views, scroll bar parts drawn by hand).

**Title bar (window with a title):**

| Measure | Value |
|---|---|
| Height without toolbar | 32 pt (66 pt with toolbar) |
| Traffic light buttons | Ø 14 pt, centers at x = 16, 39, 62 pt (spacing 23 pt), y = 16 pt (with toolbar x = 26, 49, 72, y = 26) |
| Traffic light colors, active | red #FF5C5F, yellow #FAC800, green #34C759 (measured at the center) |
| Traffic light ring | 0.5 pt, darker: red #FF2025 / #EF1015, yellow #F8B300 / #E8A400, green #00B21C / #00A30C (light / dark) |
| Traffic lights, inactive | all three #DCDCDC light, #414141 dark; ring #CFCFCF / #4D4D4D |
| Traffic lights, hovered | × − + in the color of the button, darkened by half, also where the strokes cross (#763433 on #EC6765 in the screenshot, light and dark the same); the × 7 pt wide, strokes about 2 pt with round ends (`screenshots/desktop-ampel-nativ.*.png`, 2x); the − 8 pt long, equally thick (#7A6522 on #F2CA44, `desktop-ampel4.*.png`). On macOS the green button shows the full-screen symbol (two triangles); NewGUI's button zooms, and the look draws a + as long as the −. Against the screenshot, 99.1 % of the pixels around the × match (before, with 6 pt and 1.25 pt in black at 50 %: 79.7 %) |
| Traffic lights, pressed | the button 17 % darker (#C45554 instead of #EC6765), the symbol half of that (#622B2A), light and dark (`desktop-ampel4-gedrueckt.*.png`) |
| Separator below the bar | 1 pt, #E6E6E6 light / #232323 dark (only without toolbar) |
| Title | bold (SF Bold 13 pt), left-aligned from x = 84.5 pt (window 320 pt wide, text 51 pt long), baseline at y ≈ 21.5 pt; color active #1F1F1F light / #9A9A9A dark, inactive #858585 / #5F5F5F |
| Dark | at the top a highlight edge of 1 pt: 0.5 pt #4B4B4B, below it 0.5 pt #353535 |
| Window background | #FFFFFF light, #1E1E1E dark |
| Window corner | radius ≈ 18 pt (manual screenshot, 2x), the same at the top and bottom |
| Window shadow | black, offset downward, fading out linearly (`screenshots/window-*.png`, 2x): at the sides of the frame ≈ 19 % light / 33 % dark over ≈ 31 pt, at the top ≈ 6 % / 11 % over ≈ 22 pt, at the bottom ≈ 31 % / 55 % over ≈ 50 pt |
| Window border, dark | 1 pt outer line ≈ #525554, outside it 0.5 pt nearly black; inside, a surface ≈ #272B29 (material over the background, #1E1E1E in the rendered window) |
| Window border, light | 0.5 pt outer line, black at about 20 % opacity (from the manual screenshot, separated from the shadow) |
| Menu (material) | radius ≈ 13–14 pt; background translucent with blur (light ≈ #F8FBF9 over content, dark ≈ #282C2B); 1 pt border, light ≈ #B2B2B2, dark ≈ #060706 with a light inner border |
| Menu shadow | soft, ≈ 18 pt spread, stronger at the bottom |
| Menu row selection | 130×24 pt, 5 pt spacing at the sides, radius ≈ 7; light #6BA0F9, dark #315FC4 (translucent accent blue, not #007AFF) |

**Menu (selected row, "hover"):**

| Measure | Value |
|---|---|
| Menu width (3 items) | 135 pt, height 117 pt (4 rows, 1 separator) |
| Row height | 24 pt |
| Side spacing of the selection | 5 pt left and right, selection 125 × 24 pt |
| Radius of the selection | 7 pt |
| Color of the selection | light #1881EF, dark #246CD9 (accent mixed with the menu material) |
| Text on the selection | white |
| Keyboard shortcuts | right-aligned, same font |
| Menu background, shadow, menu radius | **not captured** (glass material, separate layer) |

**Scroll bar (legacy style, measured on the 1x images; the 2x images contain the same drawing at 1x):** Width 17 pt, no arrows, no border. The track is a band of 11 pt, 3 pt from the sides and ends of the bar, inside #FAFAFA / #2B2B2B (dark slightly shaded) with a 1 pt edge each: #EFEFEF / #2C2C2C at the top or right, #EAEAEA / #3B3B3B at the bottom or left. The knob is a capsule of 8 pt, 1 pt from the lighter edge (4 pt from the top edge of the horizontal bar, 5 pt from the left edge of the vertical one), #7D7D7D / #959595, dark with a darker rim. In the overlay style the track is invisible; the length and minimum length of the knob are not reliable.

**Hover:** Ordinary AppKit buttons, checkboxes and sliders have **no** hover state of their own. Hover exists for menu rows (see above), toolbar buttons, traffic light buttons (the symbols × − + appear, measured, see above) and the overlay scroll bar (gets wider). Toolbar (`screenshots/desktop-toolbar.*.png`, `desktop-toolbar-gedrueckt.*.png`, 2x, macOS 26): the items sit without a fill in a glass capsule; when hovered, a circle of 27 pt lies around the symbol, light black at ≈ 5 % (#F2F2F2 on white), dark white at ≈ 9 % (#3A403F on #262C2B), pressed black 10 % (#E6E6E6) or white 15 % (#494F4E). The look draws flat buttons (`look::ControlState::flat`) this way, as a capsule over their rectangle (a circle around a symbol). The overlay scroll bar is not measured.

## 5. Gaps and consequences for the implementation

- **Window background, light:** `windowBackgroundColor` returns #FFFFFF here; in a real window the system may show a different value with material. Check against a screenshot.
- **Checkbox and radio button:** The look draws the corners of the checkbox with a 5.5 pt circle radius;
  the check mark (polyline (3.95 | 8.7) – (6.95 | 12.05) – (11.8 | 4.65), 2 pt, round ends), the dash
  (6.5 × 2 pt) and the dot (Ø 5 pt) are fitted to the reference images (points in the 16-pt box).
  Not measured: off and disabled (the look takes the off color at 50 % opacity), pressed
  (off like the pressed button, on like the pressed default button). The disabled mark
  is white at 50 % opacity (measured).
- **Window frame:** The look draws the outer line 1 pt wide (light black 20 %, dark #525554)
  as a ring with 18 pt at all corners; NewGUI clips the content at the bottom to 17 pt (`content_shape()`,
  NewGUI specification 18.16). The shadow is a set of 16 rings with linearly falling
  opacity, 22 pt above, 31 pt beside and 50 pt below the frame, 19 % light and 33 %
  dark at the frame; macOS draws it soft and stronger at the bottom than at the sides. Clicks on the shadow go to
  the window below where the window system knows an input shape. For the symbols × − + under the mouse pointer, see
  the table above (measured on the ×). For pressed, see the table above. Not measured: the bar of a floating window (like the
  normal one) and where the window changes its size (the look: at the bottom right across the whole rounding of the corner, 18 pt into the content (in a small window
  at most a third of the content), and 5 pt out into the shadow; with 3 pt in the content the area lay entirely in the
  transparent rounding and could not be hit, with 8 pt the inner part of the rounding did nothing, both
  `desktop-test-macos.md`, the second case documented with `frame-trace.txt`; at the other edges and corners, like macOS, from
  the outer line to 4 pt out into the shadow, the bottom left corner also across the rounding, the top 8 pt along the
  edges, so that the close button stays free, `resize_areas()`, NewGUI specification 18.9,
  interface version 16; not measured). A window narrower than
  its buttons keeps a bar of 78 pt.
- **Slider and progress bar:** The knob fills the frame that `widgets::Slider` gives it (18 × 14 at a track thickness of 6, macOS 20 × 16). Without a fill color of the application's own, the look fills the part before the knob in the accent color, like macOS. Not measured: the knob's shadow exactly (the look puts rings of 3, 2 and 1.5 % black around it, macOS draws it soft), a disabled slider (fill like a disabled accent, knob halfway toward the window background) and a focused one (ring in the focus color around the knob). The tick marks are dots (squares of 2 pt, slightly rounded, #C1C1C1 / #525252 as the mean of interior and border), 4 pt beside the track, where Haiku puts its tick marks. macOS has only one knob; the look draws Haiku's triangle knob like it.
- **Pop-up button:** `widgets::MenuField` draws the frame around its menu bar (the look: focus ring in the 3-pt margin and 0.5 pt over the fill, as on the button), the bar draws its background with the double arrow. Disabled (`popup-disabled.*.2x.png`): the fill of the disabled button (#F5F5F5 / #262626), the double arrow the text color at 30 % (#B6B6B6 / #5C5C5C, like the chevrons of the disabled stepper); 98.7 % against the image. A button with pop-up behavior (`widgets::Button`, `draw_button_with_pop_up_background()`, a pull-down button) is the push button with a downward chevron in place of the double arrow (not measured; macOS shows one chevron on the pull-down button). The label stays as it is while the menu is open (`highlights_menu_field_label()`); Haiku backs it with the selection color, which in the look was blue.
- **Group box and separator:** The box is a filled surface without a border (radius 11.5 pt as a circle, fitted to `box.*.2x.png`; the circle fit of the table in 1 gave 13), its title sits above it. NewGUI places the views in the box on the surface and puts the title above it, because the look names the surface (`group_background()`, NewGUI specification 18.11). Not measured: the distance of the content from the edge of the surface (the look takes 6 pt, more than the corners need) and the font and position of the title (NewGUI draws it bold like Haiku, from x = 10; macOS regular, smaller). The separator (`widgets::Separator`, a box 1 pt high) and the borders of `draw_border()` (bottom edge of the menu bar, plain tab view) are 1 pt in the border color of the controls.
- **Tab view:** The tabs are a segmented control (track 8 % over the background, selected segment in the accent color with a white label), centered on the top edge of the surface, which runs through their middle; NewGUI arranges them this way because the look asks for it (`tab_bar()`, NewGUI specification 18.12). The pages have the fill of the group box, radius 5 and a soft border of 1 pt (`draw_tab_content_frame()`, NewGUI specification 18.13). The tabs are 24 pt high with a 13 pt font (`control_height()`). Deviations: `widgets::TabView` computes the width of the tabs from the font (macOS: per label); macOS insets the surface 7 pt from the edge of the view, NewGUI does not. Not measured: separators between two unselected segments (the look draws none), a disabled tab (accent as disabled), the focus (NewGUI's line under the label). NewGUI has no standalone segmented control.
- **Text field:** a ring of 1 pt (#E8E8E8 / #272727), rounded 6 pt on the outside, the document color inside; with the keyboard focus, the focus ring in addition (see "Focus ring"). The field therefore lies 2 pt inside the control; the margin takes the part of the focus ring outside it (`control_height()` 4 pt higher, `text_control_insets()` 2 pt more on each side). The text view lies 4 pt from the sides of the field and 3 pt from the top and bottom (`text_control_insets()`, NewGUI specification 18.13), so that the rounded corners stay free; fitted to the spot where macOS starts the selection. If the font's line needs more room, the text view lies in the middle of the field, at the top and bottom at least the ring's width from the edge; if even that is not enough, the field gets taller (`control_height()`). With NewGUI's Noto Sans at 12 pt (line 18 pt, plus 1 pt above and below), the field stays 22 pt high and the text view lies 1 pt from the edge; with 3 pt it cut off the descenders (`desktop-1b.hell.png`). Disabled, the ring is the same, only the text is grayer (`textfield-disabled.*`). NewGUI has no search or combo field (neither does Haiku). Selected text is backed in light blue (#B3D7FF / #3F638B, `text_selection_background()`, NewGUI specification 18.18), and the text keeps its color; NewGUI's default, Haiku's inversion, made the selection black (`desktop-test-macos.md`).
- **Split view:** The divider (`draw_splitter()`) is macOS's thin divider of `NSSplitView`: the background and, in the middle, a line of 1 pt in the color of the other lines (#E6E6E6 / #343434), the same when pressed. Not measured (no reference image); before, NewGUI's flat look drew light edges here, a white bar on a dark page (`desktop-1.dunkel.png`).
- **Scroll bar:** over the content (`scroll_bars_overlay()`, NewGUI specification 18.15), like macOS's default; NewGUI shows it while scrolling and fades it out. Measured in real windows (2x), not on `scroller-*-overlay.*` (`drawKnob` does not know the hovered state):
  - without the mouse (`screenshots/overlay-scroller-idle.{light,dark}.png`, demo window): only the knob, a capsule of 6 pt, 2.5 pt from the edge of the scroll view, #808080 / #9D9E9E, without a rim;
  - hovered (`screenshots/menu.light.png`, `menu-dark.png`): knob and track 11 pt wide, also 2.5 pt from the edge; the knob #7A7A7A / #A2A4A3, the track a capsule #F3F3F3 / #313533 that ends 3 pt before the ends of the scroll view.

  The look draws it this way; it insets the knob by 3 pt at its ends (not measured). If the application chooses the legacy style (`widgets::ScrollBarInfo::style`), it is drawn in the legacy style (see 4), without arrows (`has_scroll_bar_arrows()`), dark with a rim around the knob (#242424); with nothing to scroll, an empty track. The frame of a scroll view is a line of 1 pt in the border color of the controls (measured #E5E5E5 / #353535).
- **Measurements:** With macOS's system font of 13 pt, push and pop-up buttons are 24 pt high, the text field with its ring 24, the tabs 24 (`metrics.txt`), checkbox and radio button 16, the slider knob 20 × 16, the switch 54 × 24. The look tells NewGUI these measurements (`control_height()`, `slider_thumb_size()`, `switch_size()`, NewGUI specification 18.13 and 18.14), scaled with the font (at NewGUI's 12 pt: 22, 15, 18 × 15, 50 × 22); buttons and pop-up buttons get the margin for the focus ring in addition (3 pt per side at 13 pt, scaled and rounded up, so 3 at 12 pt: 28 instead of 22), text fields 2 pt per side (26 instead of 22).
- **Focus ring** (`screenshots/desktop-fokus-*.png`, 2x, desktop test 2026-12-05): 3.5 pt wide, in the focus color at 50 % (#0067F4 / #1AA9FF; #95B3F6 over white in the screenshot, raw values in Display P3). On the button „Abbrechen“ (Cancel) it lies 3 pt outside the fill and 0.5 pt over it (the fill visibly 46 instead of 48 px high, the ring from 386 to 445 px around the fill from 392 to 439 px), on the text field 2 pt outside and 1.5 pt over the border (the field's ring shows through). The look draws it this way: on the button the outer part in the frame (`draw_button_frame()`, `frame_insets()` 3), the inner part over the fill (`draw_button_background()`), on the text field in the space that the control leaves around the field (`draw_text_control_border()`). Before, it was 2 pt, on the button entirely outside, on the text field entirely inside in place of the ring. Other controls (`desktop-fokus3-*.png`, 2x):
  - **Checkbox and radio button:** as on the button, 3 pt outside the box and 0.5 pt over it. The look draws it this way; NewGUI leaves the room for it around the box (`mark_focus_insets()` 3 pt at 13 pt, scaled and rounded up, NewGUI specification 18.14, interface version 23). This makes checkbox and radio button 6 pt wider and taller, and the label moves 3 pt to the right. Before, a ring of 2 pt lay inside the box.
  - **Slider:** 3.5 pt around the knob (`draw_slider_thumb()`); before, a line of 2 pt over its edge.
  - **Color well (standard style):** no translucent ring, but its ring of 3 pt, opaque in the accent (#0077F9 / #067DFF, #3375F0 in the screenshot), as with the color picker open. Minimal and expanded not measured (border of 2 pt in the focus color).
  - Not measured: the pop-up button (the look takes the button's).
- **Switch** (`widgets::Switch`, new in NewGUI): track in the accent color (off: the gray of the checkbox), knob 60 % as wide as the switch, inset 2 pt, with a shadow of two rings (macOS draws it soft). The knob is opaque even when disabled: light #FFFFFF, dark white 85 % over the track (off #E1E1E1, disabled on #DCE4EC, disabled off #DFDFDF); only the track gets paler. Measured (`switch-*.{light,dark}.2x.png`, track in the middle of the left end):

  | State | light | dark | Look |
  |---|---|---|---|
  | on | #0077F9 | #067DFF | matches (accent) |
  | off | #E6E6E6 | #343434 | matches (gray of the checkbox) |
  | disabled on | #8FC2FB | #154981 | matches (like the disabled checkbox) |
  | disabled off | #F2F2F2 | #292929 | matches: gray of the checkbox at 50 % opacity |
  | pressed on | #006DE4 | #1B88FF | light accent 10 % darker; dark 9 % toward white (macOS lightens) |
  | pressed off | #D2D2D2 | #494949 | the measured values |

  Not measurable: the knob of the pressed switch. macOS then draws it as a separate layer that `cacheDisplay` does not capture; it is missing from the image, only the track is reliable. The press arrives at the window as a synthetic `leftMouseDown` (public API); the mouse stays down until the images are taken.
- **Stepper:** The two buttons of a spinner are a stepper (`has_stepper()`), one above the other; the look draws the halves (`draw_stepper_button()`). Measured (`stepper-pressed-up/down`, `stepper-disabled`): when pressed, only the pressed half changes color, #D4D4D4 / #444444 (exactly like `button-pressed`); the other half, the line in the middle and the chevrons stay (in the pressed half the line lies under its color). Disabled: halves #F5F5F5 / #262626 (like `button-disabled`), line #E3E3E3 / #363636, chevrons #B6B6B6 / #5C5C5C, that is ≈ 30 % of the chevron color over the fill (light 0.30, dark 0.29). The look draws both this way.
- **Menu:** corners 13 pt (NewGUI rounds the pop-up, `menu_corner_radius()`, NewGUI specification 18.16), the material: where the platform has materials (macOS, NewGUI specification 18.20), macOS's glass behind the pop-up (`NSGlassEffectView`; in the desktop test of 2026-12-05 the closest to the native menu among five views), over it the tint (`material_tint()`): light black at 3 %, dark white at 4 %. Measured over NewGUI's window (`screenshots/desktop-glas2-nativ.*.png` against `desktop-glas2-glass.*.png`, 2x): over white, macOS's menu shows #F0F6FA to #F3F9FD, the glass without tint #FAFAFA (with: #F2F2F2); over #1E1E1E macOS #222629 to #262A2D, the glass #1D1D1D (with: #262626). macOS's menu probably takes the bluish cast from the desktop; the look tints neutrally. Otherwise opaque in the measured color. The border (`screenshots/menu.light.png`, `menu-dark.png`, `desktop-glas2-nativ.*.png`, 2x): outside, a line of 0.5 pt over whatever lies behind the menu, light black ≈ 20 % (#B2B2B2 over #DDDDDD, #BCBCBC over #E8E8E8, #989898 over #C3C3C3, #B3B3B3 over the shadow beside the menu), dark #060706; inside it a highlight edge, light 0.5 pt #FFFFFF, dark 1 pt white at 28 % (#5D615F and #666C6A over #242726). The look therefore fills the menu only inside the line. Against the screenshots, the three border pixels on the left and right match 82 % (light) and 78 % (dark); the rest is mainly the left highlight edge, through which macOS's glass refracts the green behind it. The selected row inset 5 pt, radius 7, in the selection color of the palette. The shadow (`menu_shadow_insets()`, `draw_menu_shadow()`, NewGUI specification 18.16; measured on `screenshots/menu.light.png` and `menu-dark.png` on the window below): black, at the edge of the menu 9 % at the top, 13.5 % at the sides, 18 % at the bottom (dark 10, 15, 23 %), fading out over about 15–20 pt, light faster than linearly. The look draws 16 rings around the menu, 3 pt smaller and 3 pt lower, 20 pt wide (14 at the top, 17 at the sides, 20 pt at the bottom beyond the menu), the opacity falling light with the square of the distance from 17 %, dark linearly from 21 %; fitted to the screenshots. For this, NewGUI makes the pop-up larger and lets clicks on the shadow through where the window system can. Over the glass the look draws the shadow only beside the menu (`look::DrawContext::materials`): each ring becomes the smallest rounded rectangle around it and the menu; beside the menu it stays as measured. NewGUI no longer takes the window system's shadow (NewGUI #325): macOS 26 draws a dark border of 1 pt around a borderless window (≈ 50 % black at the edge, a light border in dark), which its menus do not have (`screenshots/desktop-glas2-*.png`).
- **Menu items** (`screenshots/menu.light.png`, 2x, from the outer edge of the menu): rows of 24 pt, the label inset 25.5 pt, the check mark a line of 1.9 pt with round ends from (12 | +1.2) through (14.65 | +4.3) to (19.4 | −2.7), y from the middle of the row, in the color of the label. The look tells NewGUI the margins (`menu_item_margins()`: left 25.5, top and bottom such that the row becomes 24 pt high with NewGUI's font, right Haiku's) and draws the check mark (`draw_menu_item_mark()`, NewGUI specification 18.16, interface version 15). The check mark is fitted to the screenshot: 80 % of the pixels where one of the images has ink match; the rest is the edge of macOS's glyph. With Haiku's margin (14 px) the check mark lay on the left edge of the menu (`desktop-test-macos.md`). A menu field opens its menu far enough to the left that the label stays in its place.
- **Lists** (NewGUI specification 18.17, from section 6): The look draws the selected rows itself (`list_rows_by_look()`, `draw_list_row()`). In a list (`widgets::ListView`, macOS's table) the selection is inset 10 pt from the sides and rounded by 8.5 pt; in an outline (`widgets::OutlineListView`) and a list with columns (`widgets::ColumnListView`) it spans the whole row, square. With the focus it has the selection color of the palette (#0064E1 / #0059D1), without it #DCDCDC / #464646; the text is white only with the focus (`list_row_text_color()`). The colors come from the rendered images (`table-inset*.2x.png`, `outline-inset.*.2x.png`), which are sRGB; the screenshots carry the colors in the display's profile (#2A62D9 instead of #0064E1) and provide only the shape. The disclosure chevron of an outline (`draw_disclosure()`) is a chevron, the arms 3.5 pt from the tip to each side and 3.5 pt deep, 1.5 pt thick with round ends, #7F7F7F / #9A9A9A (from `outline-inset.*.2x.png`). The rows are at least 24 pt high (`list_row_height()`, interface version 14), the text in the middle; in a list it starts 19 pt from the left edge, 9 pt inside the selection (`list_row_text_inset()`), in an outline at the label's spacing as before.
- **Column headers** (from section 6, colors from `table-columns.*.2x.png`, sRGB): a bar of 28 pt (`column_title_height()`) on the background of the list, without a button (`draw_column_title_background()`); before each header a line 1 × 16 pt, 6 pt below the top edge (like macOS before the first header and between the headers, none after the last), #E5E5E5 / #424242, below the bar a line of 1 pt, #E5E5E5 / #383838 (`draw_column_title_separator()`). The first sort column has a chevron 7 × 4.5 pt, 1 pt thick, 7 pt left of the line after its header and 0.75 pt below the middle, pointing up for ascending, #7F7F7F / #9E9E9E (`sort_indicator_frame()`, `draw_sort_indicator()`), its title bold (`bold_sorted_column_title()`, macOS: semibold). Against the rendered image, lines and chevron match 99.6 %, the chevron alone 96.5 %.
- **Source List** (NewGUI specification 18.17, interface version 19, from section 6): A list that the application marks as a sidebar (`widgets::ListView::set_sidebar(true)`, also a `widgets::OutlineListView`) is drawn by the look like macOS's Source List:
  - **Background** across the whole list #E4E4E4 / #3A3A3A (`list_background()`; `outline-sourcelist.*.2x.png`, sRGB; the screenshots show #E4E5E4 / #494B4A, tinted, just as the window background there is #292B29 instead of #1E1E1E).
  - **Selection** inset and rounded as in a table; with focus #006FFB / #00A2FF, with a different system accent that one; without focus #DADADA / #464646 with the text in the accent, #007AFF (`draw_list_row()`, `list_item_text_color()`).
  - **Chevron** at the same place as in an outline, but darker: #656565 / #C6C6C6 (`draw_list_latch()`).
  - **Colors of the screenshots:** Their raw values are in Display P3 (macOS's red #FF0000 appears there as #EA3323, exactly the P3 value); converted to sRGB, the table's selection #2A62D9 becomes #0364E1, as `cacheDisplay` shows it (#0064E1). Converted the same way: #006DF2 → #006FFB, #259FFF → #00A2FF, #3478F6 → #007AFF. The gray values stay the same; the selection without focus has, in light and dark, the same distance from the tinted background of the screenshots as it has in the look from the neutral one (estimated, no `cacheDisplay` value).
  - **Deviations:** The scroll view around the list keeps its border; macOS's sidebar has none, the application chooses `B_NO_BORDER`. The translucent material of the sidebar is opaque.
- **Rows of an outline** (NewGUI specification 18.17, interface version 20, `outline_row()`): The look lays out the chevron and the item like macOS: the center of the chevron 18.5 pt from the left edge and 1 pt below the middle of the row (measured open 18 pt and 1.5 pt, closed 19 pt and 0.75 pt; a click hits a square of 14 pt around it), the item from 27 pt (SF's ink starts about 1 pt to the right of it, from 28 pt in the screenshot), 13 pt further per level, 12 pt in the Source List. The text starts at the item without further indentation (`list_row_text_inset()` 0).
- **Color well** (NewGUI `widgets::ColorWell`, specification 18.19, interface version 21, from section 6, `colorwell-*.*.2x.png`, sRGB): `color_well_size()` 48 × 24 pt (Default, Minimal), 72 × 24 pt (Expanded); `draw_color_well()`:
  - **Default:** capsule with a ring of 3 pt, #E6E6E6 / #343434 (the screenshots show #3E403E in dark, tinted), inside it the color as a capsule 42 × 18 pt.
  - **Minimal:** only the color as a capsule.
  - **Expanded:** the color 47 pt wide, rounded by 5 pt, 1 pt gap, a button 24 × 24 pt (rounded 5, fill of the button #EBEBEB / #303030) with a color wheel of 16 pt; the hue runs clockwise from red on the right, but not evenly over the angle (measured every 45°: 9°, 42°, 66°, 93°, 168°, 213°, 288°, 324°, linear in between), linearly to white toward the center.
  - **Border of the color:** 1 pt, 10 % darker (black at 10 %), in all styles; no separate stroke beyond it.
  - **States, measured** (`colorwell-*-{disabled,active}.*.2x.png`, reference tool, `activate(true)` for open):
    - **Disabled:** the whole well at 50 % opacity: ring #F2F2F2 / #292929 on the window background, red #FF7F7F / #8F0F0F, the button #F5F5F5 / #262626. In the color wheel only the colors fade toward the button (light to ≈ #FBFBFB, 50 %), the white center stays; in dark this is clearly visible.
    - **Open (picker):** Default: the ring in the checkbox's accent (`control_mark`, #0077F9 / #067DFF), not in the blue of the default button. Expanded: only the button darker or lighter, #DFDFDF / #3A3A3A; the color without a border. Minimal: unchanged.
  - **States, not measurable:** pressed (a press holds the mouse captive in the tool): ring and button in the color of the pressed button; with focus (`cacheDisplay` draws no focus ring, the images with focus equal those without): the ring or a border of 2 pt in the color of the focus ring.
  - **Picker:** NewGUI's pop-up with Haiku's `widgets::ColorControl`, not macOS's color palette or grid.
- **Deviations of the lists:** The text of the headers and fields of a column list starts at NewGUI's spacing (8 pt). That fits the first column (ink in the image 9 pt behind the line before it, so from 8 pt with SF's spacing), not the second (11 pt): macOS insets the columns differently, and a uniform value (earlier here "10 pt") would fit neither of them better. A header only becomes bold, not semibold: Haiku's `text::FontFace` knows no semibold, and the test fonts have no such face to check it with. Between the rows of a column list the look draws no lines, like macOS (`column_row_dividers()`, interface version 17). Not measured: the pressed chevron (the look draws it like the normal one), the pressed header (6 % darker, lighter in dark), the selection of a `.plain` table.
- **Default button pressed** (`button-default-pressed.*.2x.png`): light #006EE6 (the accent blue 10 % darker, as
  estimated), but dark **lighter**, #1987FF (10 % toward white), just as the normal button gets lighter in dark when
  pressed (#303030 to #444444). The look takes the rule for every pressed accent except the switch (its own measured
  value), so also for the pressed checkbox and the radio button "on" (measured: #006BE1 / #1E8AFF,
  `checkbox-on-pressed.*.2x.png`, `radio-on-pressed.*.2x.png`; the rule holds). The checkbox "off" pressed is the gray
  10 % darker or 10 % toward white, #CFCFCF / #484848 (`checkbox-off-pressed.*.2x.png`; the estimate was #D4D4D4 /
  #444444).
- **Still open:** Window/menu values come from manual screenshots, accuracy ±1 pt. The traffic light symbols appear in NewGUI's window live and in the screenshot (`desktop-ampel2.*.png`, `desktop-ampel3.*.png`); in the first attempt they were missing because a menu was open and held the mouse.
- **Distance to the menu bar (accepted):** A window can only be dragged up to 24 pt below the menu bar. macOS keeps the window's frame below it, and with the shadow (`shadow_top`, 22 pt) the frame reaches beyond the title bar. macOS's dragging does not ask `constrainFrameRect:toScreen:` (NewGUI #321, removed again with #322; desktop test 2026-12-05).
- **Still open, other platforms:** The look draws the same everywhere (Skia), but on the desktop it has been checked only under macOS. Under **Windows** the shadow of windows and menus is probably clipped: there NewGUI specifies the area that takes the mouse with `SDL_SetWindowShape()`, and SDL sets it with `SetWindowRgn()`, which also clips what is drawn (under macOS it was the same cause, fixed with NewGUI #304). Remedy in NewGUI: under Windows, the click area natively instead of via `SDL_SetWindowShape()`, followed by a desktop test under Windows; the approaches (`HTTRANSPARENT` alone is not enough) are in `docs/memo-deferred.md`, as is the glass sidebar. Under X11, SDL sets only the input shape (`ShapeInput`), so the shadow should remain there; unchecked.
- **Palette** (`maclook::mac_palette()`, implemented): The roles from 3 and 4 are mapped to `look::ColorRole`. Window, document, list and title bar #FFFFFF / #1E1E1E; text #000000 / #FFFFFF; text of controls and menus 85 % (opaque on the window: #262626 / #DDDDDD); title of the title bar active and inactive; outer line (light: 20 % black on white = #CCCCCC); button #EBEBEB / #303030; border of the controls like the separator; menu material #F8FBF9 / #282C2B, selected menu row #1881EF / #246CD9; selection #0064E1 / #0059D1; checkbox on #0077F9 / #067DFF; progress and highlight #007AFF; keyboard focus #0067F4 / #1AA9FF; link #0068DA / #419CFF. **Not measured**, hence Haiku's color: tooltip, desktop, shine and shadow, scroll bar knob, link states (hover, visited, active), success, failure, navigation pulse. With the system's accent color (section 3, "System accent color"; table `system_accents` in `libmaclook/libmaclook/private/mac_colors.hpp`):
- **macOS's blue** (also „Mehrfarbig“ (Multicolor), #007AFF) keeps the measured colors; they are exactly macOS's shades for it.
- **Another macOS accent color:** checkbox on, progress, highlight and selected menu row take it unchanged. Selected rows, keyboard focus and text selection take the shades that macOS derives from it. How macOS colors checkboxes and menu rows with it is not measured.
- **A foreign color** (the accent color of another system) is taken unchanged by all accent roles; the text selection stays macOS's blue. The look takes the accent colors from the palette: default button `control_highlight`, checkbox and radio button on `control_mark`, keyboard focus `keyboard_navigation` at 50 %. Pressed, an accent is 10 % darker in light and 10 % lighter in dark (measured on the default button: #006EE6 / #1987FF); disabled, it lies at 44 % over the window background (fitted to `checkbox-disabled.*.2x.png`: light #8FC3FC instead of the measured #8FC2FB, dark #134881 instead of #154981). The other colors of the controls (button gray, box off) and of the window frame remain the measured fixed values.
- **Drawing:** With `fill_rrect`, capsules, `fill_ring` and alpha, core profile C2 is sufficient (no gradients needed); only shadows (slider knob, menu, window) require `blurFilter` or a substitute drawing with stacked alpha surfaces.

## 6. Lists, outlines, column headers, color wells

Source: `MacReference.swift` (`table-*`, `outline-*`, `colorwell-*`, light/dark, 1x/2x, `NSTableView`, `NSOutlineView`, `NSColorWell` with public API) and the manual screenshots `screenshots/listen-fokus-{tabelle,gliederung,sourcelist}.{light,dark}.png` (2x, window „Listen“ (Lists) from `demo.sh lists`; rows „Eins“ (One) to „Vier“ (Four), the second selected, or in the outlines the first child of „Eins“).

**What `cacheDisplay` does not carry:** It draws the selection differently from the real window (inset without indentation and rounding, Source List black, color #0064E1 instead of #2A62D9). Therefore all values for the **selection, the column header and the color well** come from the screenshots (raw values in the Mac's display profile, as with the menu; hence e.g. the selected red #EA3323 instead of #FF0000; window background in dark there #292B29 instead of #1E1E1E). Row spacing and text positions are in the `*.2x.png` and match the screenshots. Lengths in pt, borders ± 0.5 pt.

### Rows

| Measure | Value | Source |
|---|---|---|
| Row height | 24 pt (row spacing and selection band), all styles | `table-*.2x.png`, screenshots |
| Text position `.plain` | text starts 11 pt from the left edge of the table | `table-plain.*.2x.png` |
| Text position `.inset` | text starts 19 pt from the left edge (10 pt inset of the selection + 9 pt) | `table-inset.*.2x.png`, screenshots |
| Font | SF 13 pt, ascenders 10 pt high; color light #272727, dark #DEDFDF | `*.2x.png`, screenshots |

### Selection

| State | Light | Dark |
|---|---|---|
| Inset table, with focus | fill #2A62D9, text #FFFFFF | #2457C9, text #FFFFFF |
| Inset table, without focus | fill #DCDCDB, text as unselected (#222121) | #464645, text #E3E3E3 |
| Outline `.inset`, with focus | #2962D9, text #FFFFFF | #2457CA, text #FFFFFF |
| Outline `.inset`, without focus | #DCDCDC | #464646, text #E3E3E2 |
| Source List, with focus | #006DF2, text #FFFFFF | #259FFF, text #FFFFFF |
| Source List, without focus | #DADBDA, text in accent blue (#3478F6) | #545655, text #3478F6 |

Source: `screenshots/listen-fokus-*.png`.

| Measure | Value |
|---|---|
| Inset left and right, inset table and Source List | 10 pt (selection 280 × 24 in the 160 pt wide table, 320 × 24 in the 180 pt wide Source List) |
| Corners, inset table and Source List | radius ≈ 8 pt (circle fit at the corner, 2x) |
| Outline `.inset` | **no** inset, **no** rounding: the selection fills the row up to the edge (`outline-inset` in the screenshot) |
| Table with column header | also without inset and rounding, selection across the whole width |
| Joined selection of consecutive rows | `table-inset-multi.*.2x.png`: each row rounded on its own (notches at the corners at the seam), the bottom point of the upper row 10 % lighter (#1A74E4 / #1A6AD6 instead of #0064E1 / #0059D1). The look draws it this way: each row rounded on its own, and if the row comes with `look::ControlState::selected_below` (NewGUI specification 18.17, interface version 23), the last point between the corners in white at 10 %. Against the image 98.8 %, the seam 327 or 328 of 328 pixels |
| `.plain` table, selection | not measurable (`cacheDisplay` draws the selection wrong, the screenshot window has no plain table) |
| Selection in `cacheDisplay` | see above, not to be used |

### Outline and Source List

| Measure | Value |
|---|---|
| Chevron (disclosure) closed | 5 × 8.5 pt, center 19 pt from the left edge of the outline, 0.75 pt below the middle of the row |
| Chevron open | 8 × 5 pt, center 18 pt from the left edge, 1.5 pt below the middle of the row |
| Stroke width | ≈ 1.5 pt (from the cross-section profile, rough) |
| Color `.inset` | #7F7F7F light / #9F9F9F dark |
| Color `.sourceList` | #656565 light / #C6C7C6 dark (the same without and with focus) |
| Indentation per level | 13 pt: ink of the text „Eins“ from 28 pt, of the child from 41 pt, in the window as in `cacheDisplay` (earlier here "11 pt, Eins at 30": misread, remeasured in `listen-fokus-tabelle.*.png`) |
| Source List, background | #E4E5E4 light / #494B4A dark, opaque over the whole surface (no border); window background #FFFFFF / #292B29 |
| Source List, difference from the inset outline | background tinted; selection with 10 pt inset and 8 pt rounding (the inset outline has neither); darker chevrons; text „Eins“ from 28 pt, children from 40 pt (indentation 12 pt; inset: 41 pt) |

Source: `outline-*.*.2x.png`, `screenshots/listen-fokus-*.png`.

### Column header

| Measure | Value |
|---|---|
| Height | 28 pt (27 pt header + 1 pt line below it) |
| Background | none: window color (#FFFFFF / #292B29) |
| Line below the header | 1 pt, #E5E5E5 light / #434543 dark, across the whole width |
| Separators between columns | 1 pt, 16 pt high (6 pt spacing at the top and bottom), #E5E5E5 / #4D4F4D; before „Name“ at 9 pt and after the column at 134 pt from the left edge |
| Text | „Name“ (sorted column) semibold, #222221 light / #FFFFFF dark; „Größe“ (Size) regular, #212120 / #FFFFFF; first text 19 pt from the left edge |
| Sort arrow (ascending) | chevron 7 × 4 pt, color #7F7F7E light / #A9ACAA dark, 7 pt before the separator on the right in the column (x 120–127 pt) |

Source: `screenshots/listen-fokus-tabelle.*.png`. The row „Eins“ lies under the header in both kinds of image (the table starts under the floating header); only „Zwei“ (Two) to „Vier“ are measured.

### Color well (red, #FF0000 set)

| Style | Size | Shape |
|---|---|---|
| `.default` | 48 × 24 pt | capsule (radius 12), ring #E6E6E6 light / #3E403E dark, color area 42 × 18 pt with a 3 pt inset all around, radius 9 (capsule) |
| `.minimal` | 48 × 24 pt | capsule (radius 12), only the color, no ring |
| `.expanded` | 72 × 24 pt | color area 48 × 24 pt, radius ≈ 6, then 0.5 pt gap and a button 24 × 24 pt, radius ≈ 6, fill #ECECEC light / #393B39 dark, with the color wheel (Ø ≈ 16 pt) |

Border of the color area (width, color) with `.default`: ring 3 pt (see above); with `.minimal` and `.expanded` no border (the edge is 1–2 pixels darker than the area, ≈ #D32E1F on #EA3323, so no separate stroke). Source: `colorwell-*.*.2x.png`, `screenshots/listen-fokus-tabelle.*.png`.
