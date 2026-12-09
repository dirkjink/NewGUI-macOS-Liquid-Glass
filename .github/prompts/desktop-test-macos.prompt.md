---
description: Measure what is still missing on macOS 26 - reference images (pressed checkbox and radio button, disabled pop-up button, two selected rows) and screenshots (focus ring on checkbox, radio, slider, color well; traffic lights − + and pressed; toolbar hovered)
mode: agent
---

# Measure what is still missing on macOS 26

## Goal

In `docs/mac-look-measurements.md` ("Still open") a few states are not measured yet. This run supplies the images for
them, native from macOS only. Measuring them and taking them into the look happens later.

- **Part R, reference images** (no clicks, `tools/mac-reference/run.sh`):
  - pressed checkbox on and off;
  - pressed radio button;
  - disabled pop-up button;
  - table with two selected rows.
- **Part A, focus ring** on checkbox, radio button, slider and color well, light and dark.
- **Part B, traffic lights:** the symbols − and + (so far covered by a menu) and a pressed button.
- **Part C, toolbar:** an item hovered and pressed.

The result is a short report with the images, **no change to the code**.

## Talking to the user

The user sits at the Mac and does the clicks, mouse movements and screenshots; you build, launch, store the screenshots
and write the report. The user sees only your messages, not this prompt. Therefore:

- **Use the texts below word for word.** For each step, the text for the user follows "Say:". Send it as is
  (replace the placeholders in `<…>`), do not reword it and do not combine several steps.
- **One step per message**, then wait for the answer.
- **Programs and windows:** always name them the way the user sees them:

  | Name in the texts | What the user sees | What it is |
  | --- | --- | --- |
  | **Referenzfenster** | Window titled „Referenzfenster“ (reference window): at the top left „Hell“ (light) and „Dunkel“ (dark), at the top right a pop-up menu „Fokus: …“ (focus), below them „OK“, „Abbrechen“ (Cancel), a checkbox „Option“, a slider, a radio button „Radio“, a red color well; behind it a window „Hintergrund“ (background) with colored stripes | native demo, `tools/mac-reference/demo.sh` |
  | **Werkzeugleiste** | Window titled „Werkzeugleiste“ (toolbar), three icons at the top (Share, Trash, gear), „Hell“ and „Dunkel“ at the bottom | native demo, `tools/mac-reference/demo.sh toolbar` |
  | **Systemeinstellungen** | the app „Systemeinstellungen“ (System Settings) | |

  If a program that a text names is not running, start it first (in the background) and quit the other demo.
  Where a window has to be in front, the text begins with a click into its title bar.
- **Screenshots:** Every text with a screenshot says under "In the picture" what must be visible and what must not. It
  asks the user to check that before taking the shot. macOS saves screenshots under a name of its own; **you choose the
  name**: afterwards, look for the newest image file in macOS's storage location (`defaults read
  com.apple.screencapture location`, otherwise `~/Desktop`; `ls -t <location>/*.png | head -1`), move it to
  `mac-reference/screenshots/<Name>` and tell the user the name. macOS only saves the file once the small thumbnail at
  the bottom right has disappeared; that is why every text asks whether it is gone. If the file is missing: ask once
  more, otherwise "screenshot missing".
- **Check every screenshot yourself** before you go on: open the file and see whether it shows what "In the picture"
  asks for. If not: tell the user what is missing and repeat the step once.
- **Unclear answer:** If the user answers a question with several parts briefly ("fine", "ok"), ask exactly once more,
  part by part, with the possible answers from the text. If it stays unclear: "not checkable (answer unclear)".
- **If the user does not understand something**, explain it with what they see on the screen, not with terms from this
  prompt.

## Preparation

- **macOS version:** `sw_vers -productVersion` must start with `26.`; otherwise stop and report.
- **Repository:** on `main` (`git pull`).
- **Without permissions:** „Bildschirmaufnahme“ (Screen Recording) and „Bedienungshilfen“ (Accessibility) cannot be
  turned on on this Mac. Use neither `screencapture` nor simulated clicks, and do not ask for them.
- **Keyboard navigation** (for part A): read `defaults read -g AppleKeyboardUIMode` and remember the value (if the key
  is missing: "not set"). If it is not 2 or 3:

  > Say: "Please open **Systemeinstellungen** (System Settings), click 'Tastatur' (Keyboard) on the left, and turn on
  > 'Tastaturnavigation' (Keyboard navigation) at the top right. This lets checkboxes, sliders and color wells get the
  > keyboard focus too; I need that for screenshots. We will turn it off again at the end. Tell me 'done' when the
  > switch is on."

  Then read it again; go on only at 2 or 3.

## R Reference images (no clicks)

1. Run `tools/mac-reference/run.sh` (builds with `swiftc`; windows appear briefly during the run, the user should not
   touch them; tell the user that beforehand in one sentence). If the build fails: put the error message in the
   report, stop.
2. Copy these files from `build/mac-reference/` to `mac-reference/`, each `.light` and `.dark`, `1x` and `2x`:
   `checkbox-on-pressed`, `checkbox-off-pressed`, `radio-on-pressed`, `popup-disabled`, `table-inset-multi`.
   Only these; do not touch the other images there.
3. **Check:** Do the pressed ones differ from the unpressed ones? `cmp` against `checkbox-on.light.2x.png`,
   `checkbox-off.light.2x.png`, `radio-on.light.2x.png` in `mac-reference/`. If they are the same, the press did not
   take effect: put that in the report. Open `table-inset-multi.light.2x.png`: Do two rows have a blue background?

## A Focus ring (light, then dark)

The focus ring is the blue frame around the control that currently receives keyboard input.
Start `tools/mac-reference/demo.sh` in the background.

> Say: "Two windows have opened: **'Hintergrund'** with colored stripes and in front of it the **'Referenzfenster'**.
> Click into the title bar of the Referenzfenster, then on **'<Hell|Dunkel>'** at its top left. At the top right there
> is a pop-up menu 'Fokus: …' and below it a small line: Does it say **'Tastaturnavigation an'** or, in red,
> **'Tastaturnavigation aus'**?"

If „aus“ (off): go back to the preparation (keyboard navigation), then quit the demo and start it again.

Then one message per control, `<Item>` / `<Control>` / `<Name>` from the table:

| Item | Control (where in the Referenzfenster) | Name |
| --- | --- | --- |
| Fokus: Option | the checkbox „Option“ at the bottom left | `desktop-fokus3-checkbox` |
| Fokus: Radio | the radio button „Radio“ at the bottom in the middle | `desktop-fokus3-radio` |
| Fokus: Slider | the slider to the right of „Option“ | `desktop-fokus3-slider` |
| Fokus: Farbe | the red color well to the right of „Abbrechen“ | `desktop-fokus3-farbfeld` |

> Say: "In the **Referenzfenster**, choose **'<Item>'** in the pop-up menu at the top right. Then **<Control>** gets a
> blue frame.
>
> In the picture: only <Control> with a little space around it, with the blue frame. No menu open.
>
> If it has no blue frame: tell me, no screenshot. Otherwise press ⇧⌘4 and drag a frame around it; say 'done' when
> the thumbnail at the bottom right is gone."

File: `<Name>.<hell|dunkel>.png`.

## B Traffic lights (light, then dark)

The traffic lights are the three round buttons at the top left of a window (red, yellow, green).

**B1 Symbols under the mouse pointer:**

> Say: "Please do not leave any menu open. Hold the mouse over the **yellow button** at the top left of the
> **Referenzfenster** until × − + appear in the three buttons, and leave it there.
>
> In the picture: the whole Referenzfenster, × − + in the three buttons, nothing in front of it.
>
> Then, without moving the mouse: press ⇧⌘4, then the **space bar** (the pointer turns into a camera), then click.
> Say 'done' when the thumbnail is gone."

File: `desktop-ampel4.<hell|dunkel>.png`. Check the image: Are − and + fully visible?

**B2 Pressed** (the whole screen, because the mouse button stays pressed meanwhile):

> Say: "Now with the mouse button held down, without the window closing: Press the mouse button on the **red
> button** of the **Referenzfenster** and **keep it pressed**. Then press **⇧⌘3** with your other hand (that captures
> the whole screen). After that, with the button still pressed, drag the mouse far away from the red button, into the
> middle of the window, and only let go there. That way the window does not close.
>
> If it closed anyway: tell me, I will start it again. Otherwise say 'done' when the thumbnail is gone."

File: `desktop-ampel4-gedrueckt.<hell|dunkel>.png`. Check the image: Is the red button darker than in the image from
B1? Then quit the demo.

## C Toolbar (light, then dark)

Start `tools/mac-reference/demo.sh toolbar` in the background.

> Say: "The window **'Werkzeugleiste'** has opened, with three icons at the top (Share, Trash, gear).
> Click **'<Hell|Dunkel>'** at the bottom of the window.
>
> Then hold the mouse over the **trash can** at the top until it gets a background, and leave it there.
>
> In the picture: the whole window 'Werkzeugleiste', the trash can with a background.
>
> Then, without moving the mouse: ⇧⌘4, **space bar**, click. Tell me: Does the trash can under the mouse have a
> **background, yes or no**? And say 'done' when the thumbnail is gone."

File: `desktop-toolbar.<hell|dunkel>.png`.

> Say: "Now pressed: Press the mouse button on the **trash can** and **keep it pressed**, then **⇧⌘3**. After that,
> with the button still pressed, drag the mouse away from the trash can, into the middle of the window, and let go
> there. Say 'done' when the thumbnail is gone."

File: `desktop-toolbar-gedrueckt.<hell|dunkel>.png`. Then quit the demo.

## Finally

If `AppleKeyboardUIMode` had a different value before the run:

> Say: "Finished. Please turn 'Tastaturnavigation' off again in **Systemeinstellungen** under 'Tastatur' (that is
> how it was before)."

## Report

- In `docs/desktop-test-macos.md`, a new section at the top with the date. In it:
  - macOS version;
  - revision: `git rev-parse --short HEAD`;
  - part R: which files were copied, the result of `cmp` (pressed same or different), whether two rows are
    selected;
  - for each step in A to C "done", "failed" or "not checkable (reason)", the user's answers in their own words,
    the names of the screenshots and what you saw on them when checking.
- The images go into the PR: the reference images in `mac-reference/`, the screenshots in `mac-reference/screenshots/`.
- A PR against `main` on a branch of its own, e.g. `docs/mac-messungen-offen`.

## Rules

- **No changes** to `libmaclook/` (the look and its tests), `external/NewGUI`, `tools/` or workflows.
- **Staging:** stage files one by one, no `git add -A` or `git add .`.
- **Language:** report in English (US); commit message and PR text in German.
- **Do not guess:** What cannot be observed is "not checkable (reason)".
