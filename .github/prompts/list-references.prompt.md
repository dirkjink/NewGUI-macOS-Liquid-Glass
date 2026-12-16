---
description: Create and measure reference images and measurements of tables, outlines, column headers and color wells on macOS 26
mode: agent
---

# References for lists, outlines and color wells

## Goal

Next, the macOS look is to draw lists (NewGUI's `widgets::ListView`), outlines (`widgets::OutlineListView`), lists with columns
(`widgets::ColumnListView`) and color selection (`widgets::ColorControl`). Reference images for them are missing. Create them on this
Mac with the reference tool `tools/mac-reference/` and measure them.

**Images and measurements only:** no changes to the look and its tests (`libmaclook/`) or to `external/NewGUI`. The
implementation follows in a PR of its own.

## Preparation

- **macOS version:** `sw_vers -productVersion` must start with `26.`; otherwise stop and report.
- **„Systemeinstellungen“ (System Settings):** accent color blue, normal contrast, „Transparenz reduzieren“ (Reduce
  transparency) off. Report deviations.
- **Report along the way:** If you get stuck at some point (build, rendering, an empty image), stop there and tell the
  user what is missing. Do not stop without a message and without data.
- **Read:**
  - `tools/mac-reference/README.md`, `MacReference.swift` (controls), `MacReferenceWindow.swift`, `analyze.py`;
  - `docs/mac-look-measurements.md` (structure of the tables, section 5);
  - the task `.github/prompts/measure-unmeasured-states.prompt.md`: how to store, measure and document there.

## What to render

New entries in `MacReference.swift`, light and dark, 1x and 2x, with public AppKit API only. Do not change existing
entries and file names. Content in each case the rows „Eins“, „Zwei“, „Drei“, „Vier“ (one to four), the second one
selected.

| File | What |
|---|---|
| `table-plain` | `NSTableView`, style `.plain`, one column without header, 160 × 110 |
| `table-inset` | the same in style `.inset` (macOS's default for tables) |
| `table-inset-unfocused` | `table-inset`, but the table is not the first responder (selection without focus) |
| `table-columns` | `NSTableView` with header (`NSTableHeaderView`), two columns „Name“ and „Größe“ (size), sorted ascending by „Name“, 220 × 120 |
| `outline-inset` | `NSOutlineView`, style `.inset`: „Eins“ expanded with two children, „Zwei“ collapsed (with children), one child selected |
| `outline-sourcelist` | the same in style `.sourceList` |
| `colorwell-default`, `colorwell-minimal`, `colorwell-expanded` | `NSColorWell` in the three styles, color red (#FF0000) |

Rendering with `tools/mac-reference/run.sh` needs **no permission**: the programs draw their own windows into images
(`cacheDisplay`). On this Mac, „Bildschirmaufnahme“ (Screen Recording) and „Bedienungshilfen“ (Accessibility) cannot
be turned on; do not use `screencapture` and do not ask for these permissions.

If `cacheDisplay` does not capture a part (e.g. the selection, if macOS draws it as a layer of its own; check every
image with Pillow), then:

1. Show it in a demo window: extend `tools/mac-reference/MacReferenceDemo.swift`, started with
   `tools/mac-reference/demo.sh`.
2. Ask the user for a screenshot with ⇧⌘4, space bar and a click on the window (macOS's own tool, no permission
   needed). Give the user the file name under `mac-reference/screenshots/` and say what to set in the window
   beforehand (light or dark, which row selected, focus).
3. Check that the file is there and shows the right thing before you go on.

## What to measure

Light and dark, in points, with colors as hex:

- **Rows:** row height; distance of the text from the left edge; font size, as far as measurable.
- **Selection, with and without focus:**
  - color and text color of the selected row;
  - inset left and right, corner radius;
  - whether consecutive selected rows are joined, if this can be shown without effort.
- **Outline:**
  - disclosure chevron collapsed and expanded: size, stroke width, color, position;
  - indentation per level.
- **Source list:** background; differences from the inset table.
- **Column header:**
  - height, background, text color and weight;
  - separators between columns and below the header;
  - sort arrow: size, position, color.
- **Color well:** size, radius, border (width, color), inset of the color fill, for `.expanded` the button next to it.

## Storage and documentation

1. **Images:** `tools/mac-reference/run.sh`, then copy the **new** images and the updated `metrics*.txt` and
   `colors.txt` to `mac-reference/`. If existing images change: stop and report, do not overwrite.
2. **`docs/mac-look-measurements.md`:** a new section "Lists, outlines, column headers, color wells" with the
   measured values in tables, each with the image file as its source. What was not measurable: "not measurable
   (reason)".
3. **`tools/mac-reference/README.md`:** the new entries, if necessary a section for new screenshots.
4. **PR:** against `main` on a branch of its own, e.g. `look/list-references`.

## Rules

- **No private AppKit API.**
- **Limits:** no changes to `libmaclook/` (the look and its tests), `external/NewGUI`, `vcpkg.json` or the workflows.
- **Staging:** stage files one by one, no `git add -A` or `git add .`; do not check in built programs.
- **Language:** commit message and PR text in German, comments in the Swift code in English, in the style of the file
  (tabs).
- **Do not guess:** do not enter values you have not measured as measured.

## Acceptance

- [ ] The new images come from macOS 26; the existing ones are unchanged.
- [ ] Every entry of the table above is rendered, or noted with a reason as not renderable.
- [ ] The measured values are in `docs/mac-look-measurements.md`, with their source.
- [ ] The CI is green (the images do not change any tests).
