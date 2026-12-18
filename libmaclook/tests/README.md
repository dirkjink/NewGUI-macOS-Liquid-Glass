# The tests of the macOS look

Functional tests through the public interface, the plugin and NewGUI's test kit
(`ngui::testkit_main`), rendered with Skia, and for comparison with Blend2D as well (vcpkg feature
`tests`). One test program per group (`libmaclook-tests.<group>`): `look/` for the look itself,
`blend2d/` for the comparison of the backends. They build in the workspace and on their own against
an installed NewGUI and an installed look (`CMakeLists.txt`, job "Standalone").

| File | Contents |
|---|---|
| `look/mac_look_test.cpp` | who the look is, that it can be registered and loaded as a plugin, and that it draws and measures what is not yet drawn in macOS form the way NewGUI's flat look does |
| `blend2d/cross_backend_test.cpp` | the look on both of NewGUI's backends: every drawing method in every state, NewGUI's extensions included (switch, stepper, color well, list rows, menu shadow …), and the window frame, light and dark, at scale 1 and 2, rendered with Skia and Blend2D; both must look the same (`compare_rasterizers()`) |
| `look/accent_test.cpp` | the controls in the system's accent color: default button, checkbox and radio button on, pressed and disabled, focus ring, rendered with Skia |
| `look/button_test.cpp` | the push button: frame, fill, focus ring, label of the default button; with Skia against the reference images in `mac-reference/` and against its snapshot |
| `look/window_frame_test.cpp` | the window frame (`MacWindowDecorator`): geometry with shadow and the content's rounded corners, flags, narrow windows, buttons under the mouse pointer; with Skia against `window-plain-*.2x.png` and against its snapshot; a window in the macOS look on NewGUI's headless platform |
| `look/check_box_test.cpp` | checkbox and radio button: box, mark per value, focus ring; with Skia against the reference images and against their snapshot |
| `look/palette_test.cpp` | the system colors (`mac_palette()`): measured roles light and dark, the accent color, the look brings them to the application |
| `look/slider_test.cpp` | slider and progress bar: fill in the accent color or the application's color, tick marks as dots, the triangle knob as a round knob; with Skia against `slider.*`, `slider-ticks.*` and `progress.*.2x.png` and against their snapshot |
| `look/box_test.cpp` | group box and separator: fill, line, insets, spacing of the content; with Skia against `box.*` and `separator.*.2x.png`; a `widgets::GroupBox` with controls lying on its fill in a window in the macOS look, and its snapshot |
| `look/tab_test.cpp` | the tab bar as a segmented control and the pages below it: segments with a shared pixel, selected segment, white label only on the tab; with Skia against `tabs.*.2x.png`; a `widgets::TabView` in a window in the macOS look as a snapshot |
| `look/pop_up_test.cpp` | the pop-up button (`widgets::MenuField`): frame with focus, fill with and without the double arrow; with Skia against `popup.*.2x.png` and against its snapshot; the pull-down button (`widgets::Button` with a menu) |
| `look/text_field_test.cpp` | the text field: ring, focus ring, inset of the text view, a `widgets::TextField` in a window; with Skia against `textfield.*.2x.png` and against its snapshot |
| `look/scroll_bar_test.cpp` | the scroll bar: track, knob, no arrows, frame of the scroll view; with Skia against `scroller-*-legacy.*.1x.png`; over the content, idle and under the mouse pointer, against crops of `screenshots/overlay-scroller-idle.*.png` and `menu*.png`, fading out; `widgets::ScrollBar` in a window in both styles as a snapshot |
| `look/switch_stepper_test.cpp` | switch, stepper and the measurements of checkbox, radio button and slider knob; with Skia against `switch-*` and `stepper*.2x.png` (on, off, pressed, disabled) and against their snapshot |
| `look/list_test.cpp` | the rows of lists by kind of list and focus, their height, text position and text color, the chevron, the column headers; with Skia against `outline-inset.*`, `table-inset-unfocused.*` and `table-columns.*.2x.png`, the shape of the selection against `screenshots/listen-fokus-tabelle.*.png`; list, outline and column list in a window as a snapshot |
| `look/menu_test.cpp` | the menu: rounded corners, fill with a border (line and highlight edge), over macOS's glass the tint and the shadow only beside the menu, selected row, shadow; with Skia against `menu.*.2x.png`, shadow and border against `screenshots/menu*.png`, and against its snapshot |
| `look/metrics_test.cpp` | the heights of button, pop-up button, text field and tabs (`control_height()`) and the controls together in a window in the macOS look as a snapshot |
| `support/reference.hpp` | reading the reference images, finding the control in them, comparing a rendering with it |
| `snapshots/` | the references of the snapshots (below) |
| `embedding/` | not a test program but a CMake project: an application that embeds NewGUI itself and the package `libmaclook` with it; while configuring, it checks that the look leaves NewGUI's settings of the application unchanged; `embedding/look-only/` does the same for an application without a NewGUI of its own, which embeds the workspace and NewGUI with it (CI job "Embedding") |

A control in macOS form gets a test file of its own, and its methods go into
`mac_style` in `look/mac_look_test.cpp`: from then on the test no longer compares them with the flat
look. Where there is a reference image, the test checks the pixels outside the label against it
(macOS sets the label in SF, NewGUI in a different font).

`LIBNGUI_EXPECT_IMAGE_SNAPSHOT` from the test kit compares snapshots: the references lie under
`libmaclook/tests/snapshots/mac-liquid-glass/<scheme>/`, one per color scheme, as NewGUI keeps them;
a gallery that draws light and dark side by side is checked as its two halves
(`support/scheme_half.hpp`); new or changed ones are written with `--update-snapshots` when the
test program is run (or `NGUI_UPDATE_SNAPSHOTS=1 ctest --preset <preset>`); a failed comparison
puts its report into `build/<preset>/snapshot-report/`, in CI into the artifact
`snapshot-report-<job>`. A new snapshot is looked at before it is checked in.

## Rationale block

As the template's `CONVENTION.md` (section 9) asks, every test begins with three comments in exactly this order:
`What is tested:`, `Success criteria:`, `Why it matters:`. A label may span several lines; there
is no fourth one. If Given/When/Then comments follow, a line containing only `//` comes before
them.

```cpp
TEST(MacLookTest, IdentifiesItselfAsTheMacLook) {
  // What is tested: ...
  // Success criteria: ...
  // Why it matters: ...
  //
  // Given
  ...
}
```

From the blocks and the test run, `.github/scripts/generate-test-catalog.py` generates the page
**Test evidence** of the docs site; the Build workflow checks the form of the blocks in every PR
(`--check`). The generated page is not checked in.

## Fuzzing

Code that processes data from outside gets a fuzz target `<name>.fuzz.cpp` next to the code,
e.g. `libmaclook/libmaclook/mac_control_look.fuzz.cpp`, which defines libFuzzer's
`LLVMFuzzerTestOneInput()` (the template's `CONVENTION.md`, section 9). The target is named like
the file with its path, `libmaclook.mac_control_look.fuzz`. The body checks its invariants with
a `check()` that aborts and carries the same rationale block as a test. For the look, these are its drawing methods: views hand it their bounds, their state and
their labels as they are. `mac_control_look.fuzz` reads its input as a sequence of calls: one
byte picks the method (its top bit the dark palette), the following bytes its arguments; it
reaches every drawing method and measurement the look overrides. The corpus has one input per
method, light and dark (`method-NN`, `method-NN-dark`). `mac_window_decorator.fuzz` gives the window
frame a state (window look, flags, size, focus, title, pressed button, hover) and then asks it
about arbitrary points. A target runs in two ways:

- **Regression, in every test run** and with every compiler, as a test named after the target:
  linked with `libmaclook/fuzz/regression_main.cpp`, it replays the empty input and all files in
  `libmaclook/fuzz/corpus/<target>/`. The program takes other inputs, such as the findings of a
  run, as arguments: `build/<preset>/libmaclook/<target> <file or directory>…`.
- **Fuzzing, nightly** in the workflow `fuzz.yml`: libFuzzer with AddressSanitizer and
  UndefinedBehaviorSanitizer (preset `fuzz`, Clang only, `CC=clang CXX=clang++`), one job per
  target, NewGUI's code included; PRs that change the targets or the look fuzz for one minute per
  target. Locally: `cmake --preset fuzz && cmake --build --preset fuzz`, then
  `build/fuzz/libmaclook/<target> <working directory> libmaclook/fuzz/corpus/<target>`.

A finding (artifact `fuzz-finding-<target>`) goes into `libmaclook/fuzz/corpus/<target>/` and is
thereby a permanent regression input. Then the code is fixed; if the bug lies in NewGUI, there.
