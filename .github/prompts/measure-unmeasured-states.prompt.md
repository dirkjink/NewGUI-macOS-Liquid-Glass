---
description: Render and measure unmeasured states of the macOS look on a Mac with macOS 26 and record them as reference tests
mode: agent
---

# Measure the unmeasured states of the macOS look

## Goal

The macOS look draws several states by estimate, because there are no reference images of them. These states are to
be rendered on this Mac with the reference tool `tools/mac-reference/`, measured and compared with the look. If the
look deviates, it is adjusted; every state gets a reference comparison as a test.

| State | in the look today (estimate) | Place in `docs/mac-look-measurements.md` |
|---|---|---|
| Switch off | track in the gray of the checkbox | "Switch" |
| Switch disabled (on and off) | disabled accent, knob half transparent | "Switch" |
| Switch pressed | accent 10 % darker | "Switch" |
| Stepper pressed (upper and lower half) | like the pressed button | "Stepper" |
| Stepper disabled | chevron at 25 % | "Stepper" |
| Menu border in light mode | black 15 % | "Menu" |
| Overlay scroll bar without mouse | knob as with mouse, 7 pt | "Scroll bar" |

## Preparation

- **macOS version:** `sw_vers -productVersion` must start with `26.`. The look is measured against macOS 26 (Liquid
  Glass); on any other version **do not continue**, but report.
- **„Systemeinstellungen“ (System Settings):**
  - accent color blue (default), normal contrast, „Transparenz reduzieren“ (Reduce transparency) off.
  - „Scrollbalken einblenden“ (Show scroll bars): automatically.
  - Report deviations.
- **Repository:**
  - Check out with the submodule: `git submodule update --init`.
  - The build needs vcpkg (`VCPKG_ROOT`), see `README.md`.
  - The first build builds Skia (15–20 minutes).
- **Tool:**
  - Needs the Command Line Tools.
  - `analyze.py` needs a venv with Pillow and numpy (see `tools/mac-reference/README.md`).

## Background (please read first)

- `README.md`, `libmaclook/tests/README.md`, `docs/mac-look-measurements.md` (section 5 "Gaps and consequences for the
  implementation" with the "Not measured" places).
- `tools/mac-reference/README.md`, `MacReference.swift` (controls), `MacReferenceWindow.swift` (scroll bars, menu),
  `demo.sh` (demo window for screenshots), `analyze.py`.
- Existing reference comparisons as a model: `libmaclook/tests/look/switch_stepper_test.cpp`,
  `libmaclook/tests/look/menu_test.cpp`, `libmaclook/tests/look/scroll_bar_test.cpp` (`OverOtherContentOnlyTheThumbShows`),
  helpers in `libmaclook/tests/support/reference.hpp`.
- The look: `libmaclook/libmaclook/mac_control_look.cpp` (`draw_switch()`, `draw_stepper_button()`, `draw_overlay_scroll_bar()`,
  `draw_menu_background()`).
- `external/NewGUI` is a submodule (the toolkit). **Do not change it.** If the look needs something there, describe it
  in the PR and stop.

## Steps

1. **Extend `MacReference.swift`**, with public AppKit API only:
   - `switch-off`: `NSSwitch` with `.off`.
   - `switch-disabled-on` and `switch-disabled-off`.
   - `switch-pressed`, if AppKit lets the pressed state be drawn without private API.
   - `stepper-disabled`.
   - `stepper-pressed-up` and `stepper-pressed-down`, if possible (e.g. via `NSStepperCell`).
   - Do not change existing entries and file names.
2. **Extend `MacReferenceWindow.swift`: overlay knob without mouse.**
   - Without the mouse, the knob of an overlay `NSScroller` is drawn narrower than with it.
   - Store it as `scroller-{v,h}-overlay-idle.*`.
   - Do not change the existing `scroller-*-overlay.*` (with mouse).
3. **Menu border and material in light mode:**
   - `cacheDisplay` does not capture the layers of the menu window, which is why `menu.light.*` is transparent outside
     the selected row.
   - On this Mac it works via screenshot. The way from `tools/mac-reference/README.md` (section "Window corner, shadow
     and menu background"): `demo.sh`, open the pop-up, window screenshot, or `screencapture -l <window ID>`.
   - Store under `mac-reference/screenshots/`, with a descriptive name.
   - If `screencapture` needs the permission „Bildschirmaufnahme“ (Screen Recording): ask the user, do not work
     around it.
4. **Regenerate and take over:**
   - Run `tools/mac-reference/run.sh`.
   - Copy the **new** images and the updated `metrics*.txt`/`colors.txt` to `mac-reference/`.
   - Existing images should not change. If they do (different macOS version, different settings): stop and report,
     do not overwrite.
   - Do not check in built programs (`.gitignore`).
5. **Measure:**
   - With `analyze.py` and your own Pillow/numpy evaluations: colors, widths, insets, opacity, light and dark.
   - Do not check in evaluation scripts.
6. **One reference comparison per state** in the existing test files, following the pattern of the existing ones:
   - Skia, scale 2 (overlay scroll bar: 1).
   - `Compare(..., 6, region)`.
   - **Set the threshold:** first measure with `at_least(101)`, then put the threshold below the measured value; put the
     measured value and the reason for the remainder in the comment "Success criteria".
   - Every test has the blocks "What is tested / Success criteria / Why it matters".
7. **Adjust the look only where the measurement deviates.**
   - New constants at the top of `mac_control_look.cpp`, with a comment on the source (image file, value).
   - Goal: the same match as with the existing comparisons, at least about 90 %.
8. **Snapshots** (`libmaclook/tests/snapshots/`):
   - Renew only if the look changes visibly: `--snapshot-dir=libmaclook/tests/snapshots --update-snapshots`.
   - Name in the PR which ones and why.
9. **Documentation:**
   - `docs/mac-look-measurements.md`: measured values into the tables; remove the "Not measured" places, or give the
     reason why something was not measurable.
   - Extend `libmaclook/tests/README.md` and `tools/mac-reference/README.md`.

## Rules

- **Branch and PR:**
  - Work on a branch of its own from `main`, e.g. `look/measured-states`; PR against `main`.
  - Stage files one by one, no `git add -A` or `git add .`: local notes are not meant to come along.
- **Language and style:** commit messages and PR text in German, code comments in English. Swift in the style of
  the file (tabs); C++ after the cmake-canonical template's `CONVENTION.md`, formatted with `clang-format`
  (`.clang-format`) and free of clang-tidy findings (preset `tidy`).
- **Warning-free build:** fix warnings, do not suppress them.
- **No private AppKit API.**
- **Limits:** no changes to `external/NewGUI`, `vcpkg.json` or the workflows.
- **Do not guess:** If a state cannot be rendered, it is documented as "not measurable (reason)", not estimated.

## Check before finishing

```sh
cmake --workflow --preset ci
cmake --preset asan && cmake --build --preset asan && ctest --preset asan
python3 .github/scripts/generate-test-catalog.py --check
```

The CI also builds on Linux, Windows and older macOS. The reference tests must pass there just the same; they compare
only images from `mac-reference/`, not the running system.

## Acceptance

- [ ] The new reference images come from macOS 26; the existing ones are unchanged.
- [ ] Every state of the table above has a reference test, or is documented with a reason as not measurable.
- [ ] The thresholds lie below the measured values; the measured values are in the test comments.
- [ ] `docs/mac-look-measurements.md`, `libmaclook/tests/README.md` and `tools/mac-reference/README.md` are up to date.
- [ ] CI is green.
