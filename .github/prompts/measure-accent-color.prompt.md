---
description: Read the accent color of macOS 26 the way NewGUI gets it, for the default blue and one other color
mode: agent
---

# Measure the accent color of macOS

## Goal

If a NewGUI application follows the system, NewGUI reads macOS's accent color
(`NSColor.controlAccentColor`, in sRGB, each channel rounded to one byte) and passes it to the look. With the
**default blue**, the macOS look is meant to keep its measured shades, but today it replaces them with the color it
receives. To correct that, it must be known **exactly which value macOS supplies for the default blue**, light and
dark. Also: which shades macOS itself derives from it for the list selection and the focus ring.

This is a measurement only. The look is **not** changed; that happens afterwards in a PR of its own.

## Preparation

- `sw_vers -productVersion` must start with `26.`; otherwise **do not continue**, and report.
- The Command Line Tools must be present (`swift --version`). A build of the look is **not** needed.
- The script is already there: `tools/mac-reference/AccentColors.swift`. It prints a Markdown table; it computes light
  and dark itself, so the system appearance does not have to be switched for it.

## Talking to the user

The user sits at the Mac and changes the accent color; you run the script and write down the results.
The user sees only your messages, not this prompt. Therefore:

- **Use the texts below word for word.** For each step, the text for the user follows "Say:". Send it as is,
  do not reword it and do not combine several steps.
- **One step per message**, then wait for the answer. If the user answers briefly or unclearly ("fine"), ask once
  what exactly they set.
- **Programs:** Only one appears.

  | Name in the texts | What the user sees |
  | --- | --- |
  | **Systemeinstellungen** | the app „Systemeinstellungen“ (System Settings) (gear icon in the Dock) |

- This task needs no screenshots.

## Steps

1. **Multicolor (default).**

   Say: "Please open **Systemeinstellungen** (System Settings) and click **Erscheinungsbild** (Appearance) on the
   left. On the right there is the row **Akzentfarbe** (Accent color) with a row of colored circles. Click the
   **first circle on the far left**, the one with all the colors (it is called **Mehrfarbig** (Multicolor); the name
   appears when you keep the mouse on it). Answer **done** when it is selected, or **does not exist** if there is no
   such circle."

   Then run `swift tools/mac-reference/AccentColors.swift` and record the complete output. If the first line shows a
   value for `AppleAccentColor`, the setting was not Multicolor: ask once more.

2. **Blue.**

   Say: "Please now click the **blue circle** (the second from the left) under **Akzentfarbe** in
   **Systemeinstellungen**. Answer **done** when it is selected."

   Run the script again and record the output. The first line should show `AppleAccentColor: 4`.

3. **Green** (for later: how macOS derives shades from another color).

   Say: "Please click the **green circle** under **Akzentfarbe**. Answer **done** when it is selected."

   Run the script again and record the output.

4. **Reset.**

   Say: "Thank you, that was all. Please set **Akzentfarbe** in **Systemeinstellungen** back to the **first circle
   on the far left (Mehrfarbig)** or to whatever you had before. Answer **done**."

## Result

- In `docs/mac-look-measurements.md`, section 3 "Colors", after the color table, add a subsection
  **"System accent color (`controlAccentColor`)"**. For each of the three settings, insert the script's table, with a
  heading (Multicolor, Blue, Green), the macOS version and the value of `AppleAccentColor`.
- Below it, two sentences of comparison: Does `controlAccentColor` supply the same value for Multicolor and for Blue?
  Do `selectedContentBackgroundColor` and `keyboardFocusIndicatorColor` for Blue match the measured values of the
  table above (selection #0064E1 / #0059D1, keyboard focus #0067F4 / #1AA9FF)? Name deviations with both values.
- Also store the raw output of the three runs as `mac-reference/accent-colors.txt`.
- Open a PR "Measured the accent color of macOS", with the three tables in its text.

## Do not

- Do not change `libmaclook/` (the look, its public header and its tests) and `external/NewGUI`.
- Change the script only if it does not run; then give the reason for the change in the PR.
- Do not estimate or round any values that the script does not print.
