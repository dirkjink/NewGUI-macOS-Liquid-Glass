# macOS look (Liquid Glass) for NewGUI

[![Build](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/build.yml)
[![Docs](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/docs.yml/badge.svg?branch=main)](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/docs.yml)
[![Fuzz](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/fuzz.yml/badge.svg)](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/fuzz.yml)
[![CodeQL](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/codeql.yml)
[![Coverage](https://dirkjink.github.io/NewGUI-macOS-Liquid-Glass/coverage/badge.svg)](https://dirkjink.github.io/NewGUI-macOS-Liquid-Glass/coverage/)
[![OpenSSF Scorecard](https://api.scorecard.dev/projects/github.com/dirkjink/NewGUI-macOS-Liquid-Glass/badge)](https://scorecard.dev/viewer/?uri=github.com/dirkjink/NewGUI-macOS-Liquid-Glass)

A look for [NewGUI](https://github.com/dirkjink/NewGUI), the cross-platform UI toolkit modeled
on Haiku's Interface Kit: it draws the controls like macOS 26 (Liquid Glass).
The measurements and colors it follows are in [docs/mac-look-measurements.md](docs/mac-look-measurements.md),
measured on native AppKit controls ([tools/mac-reference](tools/mac-reference/README.md)).

The look has the id `mac-liquid-glass`. It names Apple's design generation, not a macOS version: small
changes in later macOS versions are re-measured in this look (`look::LookInfo::version` goes up). A new
design from Apple becomes a look of its own in a repository of its own; then it is also checked what the old and the
new look can share. So far it draws in macOS form:

- **Push button:** fill per state, no border line, focus ring; the default button in the
  accent color with a white label.
- **Checkbox and radio button:** box and circle without a border line, on in the accent color with
  a white check mark, dash, or dot.
- **Pop-up button** (`widgets::MenuField`): fill like the button, with a double arrow; the pull-down button
  (`widgets::Button` with a menu) with a downward chevron.
- **Slider and progress bar:** capsules, filled in the accent color, the slider knob white
  with a shadow, tick marks as dots.
- **Text field** (`widgets::TextField`): rounded ring around the document color, focus ring in the
  accent color.
- **Scroll bar:** over the content, visible only while scrolling and fading out (macOS's
  default); in the legacy style without arrows, with a narrow track.
- **Switch and stepper:** the new `widgets::Switch` as a capsule with a white knob; the buttons of a spinner
  as a stepper, one above the other.
- **Menus:** round corners, selected row rounded in the accent color.
- **Lists:** selected row with focus in the accent color, without focus gray; in lists inset and
  rounded, in outlines and lists with columns across the whole row; chevrons instead of triangles;
  rows 24 pt high; column headers as a plain bar with short separators and a chevron for sorting.
- **Group box and separator** (`widgets::GroupBox`, `widgets::Separator`): the box as a filled surface without a
  border, the heading above it, the controls on the surface; the separator 1 pt in the border color
  of the controls.
- **Tab view** (`widgets::TabView`): the tabs as a segmented control, centered on the top edge of the
  surface, the selected segment in the accent color with a white label.
- **Measurements:** buttons, pop-up buttons, text fields, tabs, checkboxes, slider knob, and switch as large
  as on macOS (scaled with the font).
- **Window frame**, when NewGUI draws it (`WindowFrames::look`): title bar with the three
  buttons on the left, which show their symbols when hovered, the title next to them, a fine outer line, round
  corners at the top and bottom, a shadow that lets clicks through to the window below. Also around the
  controls of another look: `Application::set_window_frames(WindowFrames::look,
  "mac-liquid-glass")` or `NGUI_WINDOW_FRAMES=look:mac-liquid-glass`.
- **System colors** (`maclook::mac_palette()`): if it is the application's look, macOS's colors apply,
  light and dark, with the system's accent color: for macOS's blue the measured colors,
  for macOS's other accent colors the shades macOS derives from them for selection, focus ring, and
  text selection (measured on macOS 26.7.3). To keep macOS's blue on Linux and Windows instead of the
  desktop's color: `Application::set_accent_color(AccentColor::look)` or
  `NGUI_ACCENT_COLOR=look`. An accent color of the application's own, also at runtime:
  `Application::set_accent_color(color)` or `NGUI_ACCENT_COLOR=#rrggbb`; if it is one of macOS's
  (such as `#62BA46`), its shades for selection, focus ring, and text selection apply too.

Everything else it still draws like NewGUI's flat look (`ngui::look::create_flat_look()`); the controls
get their macOS form one after another.

The repository is a workspace in the canonical project layout
[P1204R0](https://wg21.link/P1204R0), set up from the template
[cmake-canonical](https://github.com/dirkjink/cmake-canonical) like NewGUI: the top-level
`CMakeLists.txt` puts the package `libmaclook` together with NewGUI; the package also builds on its own,
against an installed NewGUI.

| Part | Contents |
|---|---|
| `libmaclook/` | the library package: the look as the library `maclook::maclook` and as the look plugin `ngui-look-mac-liquid-glass` (`maclook::plugin`) |
| `libmaclook/libmaclook/mac_look.hpp` | the public interface: `maclook::create_mac_look()`, `maclook::register_mac_look()`, and `maclook::mac_palette()` |
| `libmaclook/libmaclook/` | the look's sources (`MacControlLook`, `MacWindowDecorator`, `mac_palette()`), the internal headers in `private/` (namespace `maclook::details`), and the fuzz targets `*.fuzz.cpp` next to the code |
| `libmaclook/tests/` | the functional tests: GoogleTest with NewGUI's test kit, rendered with Skia and checked against the reference images ([libmaclook/tests/README.md](libmaclook/tests/README.md)) |
| `libmaclook/fuzz/` | the fuzz targets' regression main and their corpora |
| `external/NewGUI` | the toolkit, as a git submodule (the look needs only its core, the tests Skia in addition) |
| `mac-reference/` | the reference images and measured values of the native controls that the measurement table comes from |
| `tools/mac-reference` | the programs that produce them on macOS, and their evaluation |
| `tools/hey`, `tools/replay`, `tools/mime` | copies of NewGUI's tools, not part of the build (the originals are in `external/NewGUI/ngui_hey`, `external/NewGUI/ngui_replay`, and `external/NewGUI/libngui/tools/mime`) |

## New compared to Haiku

For this look, NewGUI gained two controls that Haiku does not have. They belong to NewGUI, not to the
look; Haiku's looks draw them as well.

| Control | What it is | NewGUI specification |
|---|---|---|
| `widgets::Switch` | on/off switch with a label next to it, like macOS's `NSSwitch`; toggles like a checkbox by click, Enter, or Space. Haiku's looks draw it as a slider bar with the knob at the end. | 18.14 |
| `widgets::ColorWell` | color well like macOS's `NSColorWell`, in the styles standard, minimal, and expanded; a click opens a picker below it with `widgets::ColorControl` (Haiku's `BColorControl`). | 18.19 |

In addition, existing controls gained new appearances and capabilities. A look can use them; the default
stays as in Haiku:

- **Stepper:** the two buttons of a spinner one above the other as a macOS stepper (18.14).
- **Scroll bars over the content:** visible only while scrolling, fading out afterwards (18.15).
- **Sidebar:** `widgets::ListView::set_sidebar()` marks a list as a source list, with its own background, its own
  selection, and its own chevrons (18.17).
- **Lists:** the look draws the rows itself, depending on the kind of list and with joined selection, plus
  row height, column headers as a plain bar, and the position of the chevrons in outlines (18.17).
- **Menus:** round corners, shadow, margins and check marks of the items (18.16), macOS's glass behind them (18.20).
- **Window frame from the look:** traffic lights, round corners, a shadow that lets clicks through to the window below (18.9,
  18.16).
- **Text selection in color** instead of inverted; the label of a menu field stays unchanged while the menu is open
  (18.18).
- **Measurements:** controls in macOS's heights, room for the focus ring around buttons, text fields, and the box of checkbox and
  radio button (18.13, 18.14).

The numbers refer to NewGUI's specification (`external/NewGUI/docs/canvas-core-profile-specification.md`).

## Match with macOS

The tests render each part with Skia at double resolution at the position where it lies in the macOS 26 reference image,
and compare pixel by pixel: a pixel matches if each color component differs by at most 6 of 255 (for the
lists 2). The part is compared with a little margin, without labels (NewGUI draws those, not the look). The
reference images are rendered by the tool `tools/mac-reference` from real AppKit controls; where it cannot do that (shadows,
glass, focus ring, traffic lights), screenshots from the desktop serve instead. Each test requires a lower bound below the measured value
and fails if the look falls below it.

### Average

Across all 135 measurements in the table (68 light, 67 dark), the look matches macOS by **97.40%** on average (light
97.31%, dark 97.50%). Weighted by the number of pixels compared, it is 98.77%, because large surfaces match
better than small marks. The median is 98.71%; 57 measurements reach at least 99%, 110 at least 95%.
The lowest is the menu's edge over macOS's glass (78.10% dark).

### Why not 100%

- **Anti-aliasing:** Skia and macOS's Core Graphics distribute the coverage on slanted and round edges differently.
  So at every edge a few pixels differ, even when shape and color match.
- **Corners:** macOS rounds its controls with continuous curves ("continuous corners"), NewGUI's canvas with circular arcs.
  At the same radius the corners differ by fractions of a point.
- **Glyphs and images:** check marks, arrows, angles, and chevrons are glyphs of the system font or images on macOS, in the
  look polylines. Their edges never match completely, even when position, size, and weight match.
- **Blur:** macOS blurs shadows softly (Gaussian blur). The canvas's core profile has no
  blur filter, so the look builds shadows from graded rings; the falloff differs.
- **Glass:** macOS's material refracts and tints what lies behind the window. That depends on the background and cannot
  be reproduced; the look only puts macOS's own material underneath and tints it.
- **Color spaces and measurement:** screenshots from the desktop carry the colors in the display's profile (Display P3), the
  reference images sRGB; the tolerance of 6 absorbs most of that, but not all.
- **Deliberate simplifications:** the look does not reproduce some fine details, such as the dark border around the knob
  of the legacy scroll bar.

So the numbers say how many pixels are practically the same, not whether a part looks "right": a check mark at
93.56% is the same as macOS's to the eye.

### Per part

| Part | State | light | dark | What differs |
|---|---|---:|---:|---|
| Push button | normal | 100.00% | 100.00% |  |
|  | default button | 99.20% | 99.31% | Corners: macOS rounds continuously, the look with circular arcs |
|  | pressed | 99.93% | 99.98% |  |
|  | disabled | 100.00% | 100.00% |  |
|  | default button pressed | 99.27% | 99.28% | Corners |
| Checkbox | off | 100.00% | 100.00% |  |
|  | on | 93.56% | 93.56% | Edges of the check mark (a glyph on macOS) |
|  | mixed | 96.00% | 96.00% | Edges of the dash |
|  | disabled | 97.31% | 96.81% | Edges |
|  | off pressed | 99.44% | 100.00% |  |
|  | on pressed | 93.56% | 93.88% | Edges of the check mark |
| Radio button | off | 100.00% | 100.00% |  |
|  | on | 92.94% | 93.06% | Edges of the circle against the blue |
|  | on pressed | 92.38% | 92.56% | Likewise |
| Pop-up button | normal | 98.40% | 98.43% | Edges of the double arrow (glyph) and of the corners |
|  | disabled | 98.70% | 98.75% | Likewise |
| Text field | normal | 99.46% | 99.20% | Corners |
| Slider | track and knob | 98.68% | 98.39% | Corners and shadow of the knob |
|  | tick marks | 98.12% | 98.12% | Corners of the dots |
| Progress bar |  | 99.31% | 99.35% | Ends of the capsule |
| Switch | on | 94.72% | 93.60% | Soft shadow of the knob (macOS blurs, the look draws two rings) |
|  | off | 98.45% | 98.55% |  |
|  | disabled on | 95.81% | 96.86% | Shadow of the knob |
|  | disabled off | 98.40% | 98.52% |  |
|  | pressed on (track) | 100.00% | 100.00% |  |
|  | pressed off (track) | 100.00% | 100.00% |  |
| Stepper | normal | 91.46% | 91.67% | Chevrons (glyphs on macOS) |
|  | top pressed | 91.28% | 91.53% | Likewise |
|  | bottom pressed | 92.85% | 93.06% | Likewise |
|  | disabled | 92.92% | 93.09% | Likewise |
| Scroll bar | legacy horizontal | 99.04% | 98.65% | Ends of the knob; in dark its border |
|  | legacy vertical | 99.18% | 99.18% | Likewise |
|  | over the content (screenshot) | 98.77% | 98.81% | Round end of the knob |
|  | over the content, hovered (screenshot) | 98.53% | 98.58% | Likewise |
| Group box |  | 99.99% | 99.98% | 6 and 8 pixels, respectively, at the corners |
| Separator |  | 100.00% | 100.00% |  |
| Tab view | bar | 98.85% | 98.17% | Ends of the bar and of the selected segment |
|  | pages | 100.00% | 99.98% | A few pixels at the corners |
| Color well | standard | 98.96% | 99.10% | Edge of the capsule |
|  | minimal | 97.57% | 97.68% | Edge of the capsule |
|  | expanded | 98.94% | 98.97% |  |
|  | color wheel | 93.26% | 90.82% | Gradient of the hues |
|  | disabled: standard | 99.42% | 99.57% |  |
|  | disabled: minimal | 98.09% | 99.19% |  |
|  | disabled: expanded | 99.35% | 99.44% |  |
|  | disabled: color wheel | 96.39% | 98.44% | Gradient of the hues |
|  | open: standard | 97.91% | 97.92% |  |
|  | open: minimal | 97.57% | 97.68% | Edge of the capsule |
|  | open: expanded | 98.71% | 98.81% |  |
|  | open: color wheel | 93.16% | 91.02% | Gradient of the hues |
| Lists | selection, outline | 100.00% | 100.00% |  |
|  | selection, table without focus | 99.25% | 99.23% | Corners |
|  | selection, table, shape (screenshot) | 99.86% | 99.82% | Corners |
|  | two consecutive selected rows | 98.78% | 98.81% | Corners |
|  | seam between them | 99.70% | 100.00% | 1 pixel |
|  | chevron of the outline | 96.72% | 96.64% | Edges (an image on macOS) |
|  | source list: background | 100.00% | 100.00% |  |
|  | source list: chevron | 96.72% | 96.53% | Edges |
|  | source list: selection (screenshot) | 99.78% | 99.76% | Corners |
|  | column headers | 99.59% | 99.59% | Edges of the chevron |
|  | chevron of the column headers | 96.47% | 96.47% | Edges (an image on macOS) |
| Menu | selected row | 98.60% | 98.60% | Round ends of the row |
|  | check mark (measured in light only) | 80.34% | – | Edge of macOS's glyph; compared where one of the images has ink |
|  | shadow (screenshot) | 96.14% | 96.58% | Falloff (macOS blurs, the look draws 16 rings) |
|  | edge over the glass (screenshot) | 82.35% | 78.10% | macOS's glass refracts what lies behind it at the edge |
| Window frame | title bar active | 98.38% | 98.35% | Edges of the traffic light buttons; without the title |
|  | title bar inactive | 99.16% | 99.07% | Likewise |
|  | traffic light symbol × (screenshot) | 99.11% | 99.11% |  |

The position of the chevron in outline rows is not measured as a share of equal pixels but as ink coverage
(about 60%, at Haiku's position 0%) and is therefore missing from the table. The origin and details of the values are in
[docs/mac-look-measurements.md](docs/mac-look-measurements.md) and in the tests ([libmaclook/tests/README.md](libmaclook/tests/README.md)).

## Usage

As a library, in an application that includes NewGUI with `add_subdirectory()`:

```cmake
add_subdirectory(external/NewGUI/libngui)
add_subdirectory(external/NewGUI-macOS-Liquid-Glass/libmaclook)
target_link_libraries(app PRIVATE maclook::maclook)
```

Against an installed NewGUI and an installed look, `find_package(libmaclook)` is enough. An
application without its own NewGUI includes the root directory (`add_subdirectory(external/NewGUI-macOS-Liquid-Glass)`), which brings NewGUI along.

```cpp
#include <libmaclook/mac_look.hpp>

auto& looks = ngui::look::LookRegistry::get_default();
if (maclook::register_mac_look(looks).has_value()) {
  (void)looks.set_current(maclook::mac_look_id);
}
```

As a plugin: `ngui::look::LookRegistry::get_default().load_plugin("ngui-look-mac-liquid-glass.so")` (on Windows
`.dll`). The plugin must be built with the same compiler and the same NewGUI state (commit) as
the application. NewGUI rejects it if the compiler or the NewGUI version (major.minor) does not match
(`ngui::look::extension::look_plugin_build_key()`); it does not check the commit. The plugin, however, runs its own copy
of NewGUI's code on the application's objects (canvas, palette, DrawContext), whose layout may
change even within a version before NewGUI 1.0.

The look needs only NewGUI's core profile (conformance level C2) and so runs on every backend
of NewGUI: on Skia, the default, against which it is measured, and on Blend2D
(`NGUI_BACKEND=blend2d`). A test compares every drawing method and the window frame on both
(`libmaclook/tests/blend2d/cross_backend_test.cpp`); they differ only in anti-aliasing.

## Building

The conventions of the cmake-canonical template apply to the code ([CONVENTION.md](https://github.com/dirkjink/cmake-canonical/blob/main/CONVENTION.md)):
`lower_case` names and files, `CamelCase` types, clang-format and clang-tidy as configured in
`.clang-format` and `.clang-tidy`, US English in names and comments. NewGUI follows the same
conventions, so the look's overrides carry NewGUI's names without exception.

CMake 3.28+, Ninja, GCC 13+, Clang 19+ or MSVC 2022,
[vcpkg](https://github.com/microsoft/vcpkg) with `VCPKG_ROOT`; the versions in detail in
[docs/TOOLSET.md](docs/TOOLSET.md), vcpkg in [docs/VCPKG.md](docs/VCPKG.md):

```sh
git submodule update --init
cmake --preset dev
cmake --build --preset dev
ctest --preset dev
```

| Preset | What for |
|---|---|
| `dev` | development (Debug, static) |
| `ci`, `ci-msvc` | `cmake --workflow --preset ci` builds and tests in one step, with warnings as errors (Release); `ci-msvc` the same with MSVC |
| `shared` | with shared libraries |
| `multi` | multi-config, Debug and Release (`cmake --workflow --preset multi`) |
| `asan` | with AddressSanitizer and UBSan |
| `tidy` | with clang-tidy (`cmake --preset tidy && cmake --build --preset tidy`; CMake 3.30+) |
| `docs` | coverage, test run with JUnit output, code reference (`cmake --workflow --preset docs`) |
| `fuzz` | the fuzz targets with libFuzzer (Clang, [libmaclook/tests/README.md](libmaclook/tests/README.md)) |
| `package` | the look as it is shipped (Release, without tests); the plugin is then in `build/package/libmaclook/ngui-look-mac-liquid-glass.so` |

**CI:** The workflow `Build` builds and tests every change on Linux with GCC 13 and 14 and
Clang 19 and 20, on Windows with MSVC 2022, and on macOS with Apple Clang (presets `ci` and
`ci-msvc`; the macOS job is optional: it does not block a merge, because GitHub's macOS runners
are often short), plus with the presets `multi`, `shared`, `asan`, and `tidy`, builds the package on its own
against an installed NewGUI and its tests against the installation (job "Standalone"), checks
the spelling (codespell) and the submodules, and checks that two builds at different
paths are byte-identical and
that the C++ code is formatted as `.clang-format` says (`clang-format-20 --dry-run --Werror`) and that the reference images,
documents, and specification sections that comments name exist
(`check-comment-references.py`). The job "Embedding" embeds the
package like an application next to its own NewGUI (`libmaclook/tests/embedding`) and checks
that it leaves that NewGUI's settings unchanged, and the workspace without its own NewGUI
(`libmaclook/tests/embedding/look-only`), where it brings NewGUI along and the application chooses its
options, such as `-DLIBNGUI_WITH_SKIA=ON`. The build produces an SBOM of everything that is shipped and checks it against [OSV](https://osv.dev/)
(exceptions justified in `osv-scanner.toml`). The workflow `Fuzz` fuzzes every night. More in
[SECURITY.md](SECURITY.md). If a pull request changes only documentation (Markdown files,
`mkdocs.yml`, issue forms), `Build` skips the jobs that build, test, or check code,
and counts them as passed; spelling, formatting, the references in comments, and the docs site keep running.

**Docs site:** The workflow `Docs` builds it with `cmake --workflow --preset docs` (coverage,
test run with JUnit output, code reference) from every commit: the project documents, the
measurement table, the test evidence (each test with its result and rationale, see
[libmaclook/tests/README.md](libmaclook/tests/README.md)), the coverage report with badge, and the code reference
(Doxygen). From `main` it is published to GitHub Pages
(<https://dirkjink.github.io/NewGUI-macOS-Liquid-Glass/>); every run also attaches it as the
artifact `github-pages`.

## Repository visibility and settings

The repository is public, and with it the reference images in `mac-reference/`, the screenshots,
and the whole Git history. It is configured like NewGUI and Beezer, with `.github/scripts/configure-repository.sh`:

| What | Status |
|---|---|
| Branch protection on `main` | required check `Build` (from GitHub Actions), no force push, no deletion, resolved review conversations |
| Auto-merge (`gh pr merge --auto`) | allowed; branches are deleted after the merge |
| Ruleset `protect-main` | the same for `main` as a ruleset, plus changes only via PR (admins exempt); Scorecard reads it |
| Vulnerability reporting | enabled, confidential via GitHub Security Advisories ([SECURITY.md](SECURITY.md)) |
| CodeQL (`codeql.yml`) | runs |
| OpenSSF Scorecard (`scorecard.yml`) | runs |
| GitHub Pages (`docs.yml`, job `Deploy`) | publishes the docs site from `main` to <https://dirkjink.github.io/NewGUI-macOS-Liquid-Glass/> (source: GitHub Actions) |
| SLSA provenance (`release.yml`, job `Provenance`) | writes the provenance with the repository's name to the public transparency log (Rekor) |

The workflows still check whether the repository is private (`github.event.repository.private`).
If it became private again, they would skip CodeQL, Scorecard, and the deployment to Pages; GitHub
does not provide those to a private repository without a paid plan. The provenance would then fail
as long as `private-repository` is not set. Branch protection and auto-merge require
GitHub Pro for a private repository.

## Release

1. **Version commit** (via PR): set the version in `CMakeLists.txt` (`project(... VERSION x.y.z)`)
   and in `vcpkg.json` (`version-semver`). The release workflow aborts if either does not
   match the tag's version (a pre-release tag `vX.Y.Z-rc.N` allows `X.Y.Z`).
2. **Publish the release** on GitHub with the tag `vX.Y.Z` on the merged commit in `main`.
   The workflow `release.yml` builds from the tag and attaches to the release:
   - `newgui-macos-liquid-glass-X.Y.Z.tar.gz`: the sources with NewGUI,
   - `newgui-macos-liquid-glass-X.Y.Z-linux-x86_64.tar.gz`: the plugin `ngui-look-mac-liquid-glass.so`
     (preset `package`, GCC 13) with the licenses of everything it contains, and a `README.txt`.
     It names the NewGUI commit it fits: applications built with GCC 13 and libstdc++ from
     the same NewGUI state; otherwise, build the plugin from the sources,
   - `newgui-macos-liquid-glass-X.Y.Z.spdx.json`: the SBOM,
   - `newgui-macos-liquid-glass-X.Y.Z.intoto.jsonl`: the SLSA provenance signed with Sigstore
     (see "Repository visibility and settings").
3. **Reproducibility:** All timestamps come from the tagged commit
   (`SOURCE_DATE_EPOCH`); a hand-maintained timestamp is not needed. The plugin is built
   twice at different paths and compared before it is packed. Any copy can be
   rebuilt and checked against the release asset (from a checkout of the tag with the submodule,
   with GCC 13):

   ```sh
   .github/scripts/release-assets.sh X.Y.Z /tmp/assets && sha256sum /tmp/assets/*
   gh release download vX.Y.Z --pattern '*.tar.gz' --dir /tmp/release && sha256sum /tmp/release/*
   ```

4. **Verify the provenance** with [slsa-verifier](https://github.com/slsa-framework/slsa-verifier):

   ```sh
   slsa-verifier verify-artifact newgui-macos-liquid-glass-X.Y.Z-linux-x86_64.tar.gz \
   	--provenance-path newgui-macos-liquid-glass-X.Y.Z.intoto.jsonl \
   	--source-uri github.com/dirkjink/NewGUI-macOS-Liquid-Glass --source-tag vX.Y.Z
   ```

## License

MIT, like NewGUI ([LICENSE](LICENSE)).
