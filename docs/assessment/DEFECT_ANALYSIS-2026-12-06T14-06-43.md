# Code & Defect Analysis: NewGUI-macOS-Liquid-Glass (macOS look "mac-liquid-glass" for NewGUI)

1. Identification of the codebase
   - **Repository:** `https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass.git`
   - **Commit (full object ID, SHA-1 object format):** `5040061fbdf84eb17679fe0e9c009b45c475d417`
   - **Reference (branch/tag):** `refs/heads/main` (merge of PR #91); no tag. Submodule `./external/NewGUI` at `1daea393750c259603f10b703868c1b1bb3abb9a`.
   - **Working tree:** clean (`git status --porcelain` empty); the analyzed state is reconstructable from the commit above.
2. Scope of the analysis
   - **Included:** `./src/`, `./include/maclook/`, the build description (`./CMakeLists.txt`, `./src/CMakeLists.txt`, `./cmake/`) and the embedding check `./tests/embedding/CMakeLists.txt` as part of the build description.
   - **Excluded:** `./external/NewGUI/` (vendored dependency; read only where a path of the look leads into it), `./tools/`, `./build/` (generated), documentation, CI scripts.
   - **Test-scope variant:** (b). `./tests/` and `./tests/fuzz/` are consulted as coverage evidence only; test quality is not assessed.
3. Analysis environment & tools
   - **Target environment:** GCC 13.3.0 with libstdc++ 13, `-std=c++23`, x86_64 Linux. The CI also builds with GCC 14, Clang 19/20 (Ubuntu 24.04), Apple Clang on `macos-15` and MSVC 2022 on `windows-2022` (`./.github/workflows/build.yml`). The exact Apple Clang version and the MSVC language switch are [MISSING - please supply].
   - **Build system:** CMake 3.28.3 (minimum 3.27) + Ninja 1.11.1, vcpkg manifest (`./vcpkg.json`; the feature `tests` brings Skia, Blend2D, GoogleTest, libpng).
   - **Analyzed build configuration:** preset `ci`, `RelWithDebInfo`: `-O2 -g -DNDEBUG -Wall -Wextra -Wpedantic -Wdate-time -Werror`, exceptions and RTTI on, no sanitizers, no `-ffast-math`, no standard-library hardening. Flags from `./build/ci/compile_commands.json`. The shipped configuration is the preset `package` (`Release`) for the plugin.
   - **Analysis tools used:** manual review, `grep`, the compiler warnings above.
     - The look has no clang-tidy configuration.
     - The CI runs ASan + UBSan (job `Linux (asan, gcc-13)`) and libFuzzer with both sanitizers (`./.github/workflows/fuzz.yml`, targets `LookDraw` and `WindowFrame`) on every PR and nightly. On this commit's PRs and on `main`, run 47648* and later, all were green; executed, result green.
     - No local build or execution was made for this analysis; Phase 3 needs a go-ahead.
4. Placement & Output
   - **Working directory (workdir):** `/home/dirk/IdeaProjects/NewGUI-macOS-Liquid-Glass` (absolute reference point; all relative paths refer to it)
   - **Report output path:** `./docs/assessment/DEFECT_ANALYSIS-2026-12-06T14-06-43.md` (relative to the workdir; prefix + ISO 8601 timestamp). Predecessors, left unchanged: `./docs/assessment/DEFECT_ANALYSIS-2026-12-06T01-32-28.md` and its follow-up `…T10-05-19.md`.
   - **Scope root (relative to the workdir):** `./`
   - **Path convention for finding locations:** `<path relative to the workdir>:<line>`

---

## 1. Executive summary

Since the first defect analysis of the day, the look has changed in many places:
- the four findings of the first analysis were fixed;
- the window frame of narrow windows was rewritten;
- emptiness checks were unified on `gfx::Rect::IsEmpty()`, so non-finite rectangles return early;
- the build no longer forces NewGUI's options on an application that brings NewGUI itself;
- the fuzzer reaches every drawing method through NewGUI's test kit.

All four predecessor findings are verified as fixed against the current code (section 2). The code remains small (about 3,900 lines), stateless and single-purpose. It has no threads, I/O, persistence or manual memory management, so most defect classes of the catalog have no place to occur. No undefined behavior and no crash path was found.

One runtime defect remains (finding 1, Medium). The public contract of `maclook::MacPalette()` promises that only an accent other than macOS's blue replaces the measured accent colors, but the code replaces them with any accent. On a Mac whose application follows the system, NewGUI hands over macOS's default blue, so the look shows that blue instead of its measured selection, focus and check-mark tones.

One open question concerns the build: an application that lets the look bring NewGUI cannot switch on NewGUI's Skia backend through the cache, because the look's normal variables override it.

**Test verdict (variant b).** Test quality was not assessed. Per examined risk path:
- **Accent roles in `MacPalette()`:** `./tests/PaletteTest.cpp:79` (`AnAccentColorTakesTheAccentRoles`) asserts that a green accent replaces six roles. No test with macOS's blue as the accent was found in `./tests/`; that would be the case in which the contract asks for the measured colors.
- **Narrow window frame:** `./tests/WindowFrameTest.cpp` (`ANarrowWindowsOutlineFollowsItsContent`) asserts the outline at the content's edge, nothing beside it, and the resize areas.
- **Hash-mark bound:** `./tests/SliderTest.cpp` (`TheTickMarksAreDotsAndTheTriangleIsTheThumb`) asserts 71 dots for 72 marks and 142 for `INT32_MAX` on both sides; fuzz seed `./tests/fuzz/corpus/LookDraw/method-39`.
- **Non-finite rectangles:** `./tests/MacLookTest.cpp` (`ANonFiniteRectangleDrawsNothing`) asserts that no drawing method the look draws itself hands the canvas a discarded operation.
- **Embedding next to an application's NewGUI:** `./tests/embedding/CMakeLists.txt` asserts that no `NGUI_` cache entry changes; CI job "Embedding". No check was found for an application that lets the look bring NewGUI (open question 2).

## 2. Scope & methodology

- **Analyzed:** targets `maclook_look` and `maclook_plugin`, the build description and the embedding check. **Not analyzed:** NewGUI, tools, documentation, CI scripts.
- **Test-scope variant:** (b). Test files were searched by name (`*Test.cpp`) and content (`grep` for the method or type) in `./tests/` and `./tests/fuzz/`.
- **Review depth:** all files in scope were read in full. The code was re-read after today's changes, with the six questions of the defect heuristic applied to each changed function: `MacWindowDecorator::Draw()`, `_BodyFrame()`, `ResizeAreas()`, `_DrawButtonBackground()`, `_DrawLines()`, `DrawCheckBox()`, `DrawRadioButton()`, `DrawMenuItemMark()`, `DrawScrollBarBackground()`, `DrawScrollBarThumb()`, `DrawOverlayScrollBar()`, `DrawSliderHashMarks()`, `MacPalette()`, and the root `CMakeLists.txt`.
- **Stack:**
  - concurrency: none of its own; the look is `const` and stateless (rule L4), called from many window threads; no function-local or global mutable statics in `./src/`, checked with `grep static`;
  - error model: none needed (drawing is `void`; `std::optional` for absent values);
  - memory: `std::shared_ptr`/`std::unique_ptr` as NewGUI prescribes; one `new` in the plugin factory, required by `NGUI_LOOK_PLUGIN`;
  - no I/O, persistence or messaging.
- **Static and dynamic analysis:** warnings as errors in all CI configurations (executed, green). ASan + UBSan over the test suite, and libFuzzer with ASan + UBSan over `LookDraw` (now including case 47: every method of NewGUI's test kit) and `WindowFrame`. Both configured, executed on the PRs of this state, green.
- **Verified against the predecessor reports** (re-read at this commit):

  | Predecessor finding | State now | Evidence |
  |---|---|---|
  | 1 unbounded hash marks | fixed | `./src/MacControlLook.cpp:1235-1239`, at most as many dots as fit |
  | 2 fuzzer misses 8 methods | fixed | `./tests/fuzz/LookDrawFuzz.cpp` cases 39-47 |
  | 3 narrow window frame | fixed | `./src/MacWindowDecorator.cpp` `_BodyFrame()`, `Draw()`, `ResizeAreas()` |
  | 4 lines over 100 columns | fixed | CI job "EditorConfig" checks it |
  | open question 5 (non-finite rectangles) | resolved, now also early return | `IsEmpty()` throughout, test above |
  | systemic pattern (comparison-only emptiness checks) | gone | no `x0 >= x1 \|\| y0 >= y1` left in `./src/` (`grep`) |

- **Local verification:** none for this analysis (Phase 3 requires a go-ahead).
- **Blind spots:**
  - the macOS-specific value of `controlAccentColor` was not measured (finding 1 holds for any value, see there);
  - no consumer project was built for open question 2;
  - the plugin was not loaded into an application from another NewGUI commit (see the architecture review, open question 3).

## 3. Statistics

| Finding type | 🔴 Critical | 🟠 High | 🟡 Medium | 🟢 Low | Total |
|---|---:|---:|---:|---:|---:|
| Runtime defect | 0 | 0 | 1 | 0 | 1 |
| Build/link defect | 0 | 0 | 0 | 0 | 0 |
| Coverage gap | 0 | 0 | 0 | 0 | 0 |
| Maintainability risk | 0 | 0 | 0 | 0 | 0 |
| Convention deviation | 0 | 0 | 0 | 0 | 0 |
| **Total** | **0** | **0** | **1** | **0** | **1** |

- **Open questions:** 1 (not counted above).
- **Systemic patterns:** 0.

The missing test with a blue accent is part of finding 1's evidence, not a separate coverage gap.

## 4. File-ranking table

| File | Score | Rationale | Review depth |
|---|---:|---|---|
| `./src/MacControlLook.cpp` | 4 | 2,500 lines of geometry and color arithmetic; many changes today (emptiness, NaN, insets, hash marks) | full |
| `./src/MacWindowDecorator.cpp` | 4 | window geometry, new branch for narrow windows, hit areas | full |
| `./CMakeLists.txt` | 4 | the boundary to an application's NewGUI, changed today | full |
| `./src/MacPalette.cpp` | 3 | the colors an application shows, the accent rule | full |
| `./include/maclook/MacLook.h` | 3 | the public contract | full |
| `./src/MacControlLook.h`, `./src/MacWindowDecorator.h` | 2 | declarations and documentation | full |
| `./src/MacColors.h`, `./src/MacLookPlugin.cpp`, `./src/CMakeLists.txt`, `./cmake/*.cmake`, `./tests/embedding/CMakeLists.txt` | 1 | helpers, the plugin entry, build files | full |

## 5. Findings

### 🔴 Critical

None.

### 🟠 High

None.

### 🟡 Medium

- [ ] 1. [./src/MacPalette.cpp:98] {Medium} {Confidence: high} {Runtime defect} {correctness}
  - With macOS's blue as the system accent, `MacPalette()` replaces the measured accent colors although its public contract says they stay. A Mac with default settings shows NewGUI's selection, focus ring, check marks and menu selection in the system blue instead of the measured tones.
    - Violated contract/invariant:
      - `./include/maclook/MacLook.h:48-50`: "With an `accent` other than macOS's blue, the accent roles (check marks, progress, focus, selection) take it as it is". So with macOS's blue they keep the measured values.
      - The same rule stands at `./src/MacPalette.cpp:74`.
      - `DrawListRow()` implements it for the sidebar (`./src/MacControlLook.cpp`, comparison with `kBlueAccent`).
      - The measured values are in `./docs/mac-look-masse.md` section 3: check mark #0077F9 / #067DFF, focus #0067F4 / #1AA9FF, selection #0064E1 / #0059D1, menu selection #1881EF / #246CD9.
    - Feasible path:
      1. An application on macOS with the default `BColorScheme::System` and `BAccentColor::System`.
      2. `ngui::detail::ApplyColorScheme()` reads `platform->AccentColor()` (`./external/NewGUI/src/Application.cpp:700-701`). That is `NSColor.controlAccentColor` in sRGB (`./external/NewGUI/src/platform/sdl3/CocoaAccent.mm:31-42`), which always has a value.
      3. `look->Colors(dark, accent)` (`:706`) calls `MacControlLook::Colors()` and then `MacPalette(dark, accent)`.
      4. `./src/MacPalette.cpp:98-101` sets all seven accent roles to that color, with no comparison against macOS's blue.
    - Triggering condition & premises:
      - always on macOS with the default accent, while the application follows the system (the default);
      - not on Linux and Windows, where the desktops report other colors (the code then behaves as documented);
      - not with `BAccentColor::Look` or an explicit color scheme.

      The defect does not depend on the exact value macOS reports: any value replaces the measured tones, which the contract excludes for blue. The value matters only for the fix.
    - Evidence status: static argument (code facts above). The coverage search in `./tests/` (`PaletteTest`, `AccentTest`, `grep` for `MacPalette(` with an accent) found only a green accent, so no test asserts the blue case.
    - Impact: wrong result against the documented contract. Wrong colors in the look's core purpose, its fidelity to macOS, for every Mac user with default settings; no crash.
  - Fix strategy: in `MacPalette()`, keep the measured roles when the accent is macOS's blue, light and dark, compared with the value `controlAccentColor` actually reports (to be measured: `./.github/prompts/akzentfarbe-messen.prompt.md`). Add a test with that value. Alternatively, if the measured tones are not wanted on the Mac, change the contract instead.

### 🟢 Low

None.

### ❔ Open questions

- [ ] 2. [./CMakeLists.txt:48-56] {Potential severity: Medium}
  - An application that adds only the look, and lets it bring NewGUI, cannot choose NewGUI's options. The look sets `NGUI_WITH_SKIA`, `NGUI_BUILD_TESTS` and the others as normal variables, and with CMP0077 these override the application's cache entries (`-DNGUI_WITH_SKIA=ON`).
    - Missing premise:
      - Is "an application without its own NewGUI that adds the look" a supported configuration?
      - The README documents only the other order ("Benutzen": NewGUI first, then the look), which `./tests/embedding` checks.
      - The comment at `./CMakeLists.txt:44-47` speaks of applications that "have NewGUI already", which suggests the other case is not intended for applications at all.
    - Missing evidence: a statement which configurations are supported. If this one is, a consumer project (the look only, `-DNGUI_WITH_SKIA=ON`, linking `ngui::skia`) configured once would show the failure. Expected: the target `ngui::skia` is missing, because NewGUI's `option(NGUI_WITH_SKIA …)` sees the look's normal variable `OFF` first.
    - Potential impact if confirmed: the application fails to generate (`ngui::skia` not found), or builds without a renderer. The remedy would be to set the values only when the look itself is the top-level project (`PROJECT_IS_TOP_LEVEL`), and to leave an embedding application's choices alone in both orders.

## 6. Systemic patterns

None detected. The predecessor's pattern, emptiness checks by comparison that non-finite values pass, is gone: all checks use `gfx::Rect::IsEmpty()` or a NaN-safe comparison, and a test guards it.

**Total systemic patterns:** 0.

---

## 7. Reproduction and fix of open question 2

Added after the analysis, at the user's request: the configuration is supported, and the sections above are left as they were found.

- **Reproduced (outside the workdir and in the repository's new check):**
  - An application that adds only the look with `-DNGUI_WITH_SKIA=ON` and links `ngui::skia` fails on the first configure with `Target "app" links to: ngui::skia but the target was not found`.
  - `./tests/embedding/look-only/CMakeLists.txt`, the look alone with the application's `NGUI_BUILD_TOOLS=ON` (no packages needed), failed with "Missing target ngui_hey".
- **Fixed:**
  - `./CMakeLists.txt` sets, when the look brings NewGUI, only what its own tests need, and only to `ON`: the test kit, Skia and Blend2D with `MACLOOK_BUILD_TESTS`, NewGUI's fuzzing instrumentation with `MACLOOK_FUZZING`.
  - NewGUI's tests and tools stay off by NewGUI's own defaults for a subproject, and an application's choices hold.
  - Results:
    - both embedding projects and the Skia consumer configure twice without error;
    - a fresh configure of the look itself yields the same NewGUI targets as before (`ngui_skia`, `ngui_blend2d`, `ngui_testkit`; no NewGUI tests or tools);
    - all 95 tests pass.
  - The CI job "Embedding" now configures both projects twice.

## 8. Fix of finding 1

Added at the user's request after Copilot's measurement (PR #93, `./mac-reference/accent-colors.txt`, macOS 26.7.3). `controlAccentColor` is #007AFF in light and dark mode for blue and for "multicolor", and macOS's derived tones for blue are exactly the look's measured ones.

- **Shared table:** `./src/MacColors.h` holds the measured table `kSystemAccents`, eight accents with the accent, the selected row, the focus ring and the text selection, light and dark, and `FindSystemAccent()`.
- **`MacPalette()`:**
  - macOS's blue keeps the measured palette, as the contract says;
  - another of macOS's accents is taken by check mark, progress, highlight and the menu's selection as it is, while the selected row and the keyboard focus take macOS's derived tones;
  - any other color is taken by all seven roles as before.
- **The look:** `TextSelectionBackground()` follows the accent the same way, and `DrawListRow()` finds macOS's blue through the table.
- **Contract and docs:** the public contract in `./include/maclook/MacLook.h`, `./docs/mac-look-masse.md` section 5 and the README describe the three cases.
- **Tests:** `PaletteTest.MacOSsBlueKeepsTheMeasuredColors`, `PaletteTest.AnotherMacOSAccentTakesMacOSsTones` and the extended `TextFieldTest.SelectedTextLiesOnMacOSsBlue`. All three fail without the fix; all 97 tests pass with it.

