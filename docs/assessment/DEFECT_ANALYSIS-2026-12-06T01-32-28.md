# Code & Defect Analysis: NewGUI-macOS-Liquid-Glass (macOS look "mac" for NewGUI)

1. Identification of the codebase
   - **Repository:** `https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass.git`
   - **Commit (full object ID, SHA-1 object format):** `cf7842b03c965f3dd85d96249f725e2c0def6dbc`
   - **Reference (branch/tag):** `refs/heads/main` (merge of PR #80); no tag
   - **Submodule:** `./external/NewGUI` at `e7dde8d91666c519ccc03a74e480f6b2f8d2a711` (outside the scope, see 2)
   - **Working tree:** clean within the scope (no uncommitted or untracked changes in `./src/`, `./include/`, `./tests/`, `./cmake/`, `./CMakeLists.txt`); the only untracked file is this report. The analyzed state is therefore reconstructable from the commit above.
2. Scope of the analysis
   - **Included:** `./src/`, `./include/maclook/`, `./CMakeLists.txt`, `./CMakePresets.json`, `./cmake/` (relative to the workdir)
   - **Excluded:** `./external/NewGUI/` (git submodule, the toolkit itself, a separate project; only consulted where a path from the look leads into it: `./external/NewGUI/src/Slider.cpp`, `./external/NewGUI/src/ScrollBar.cpp`, `./external/NewGUI/include/ngui/LookPlugin.h`); `./tools/` (Swift and Python measurement programs for macOS, copies of NewGUI tools, not part of the build); `./.github/` (CI workflows and scripts, read only to establish the sanitizer/fuzzing status); `./build/` (generated); `./mac-reference/` and `./tests/snapshots/` (image data)
   - **Test-scope variant:** (b) - `./tests/` and `./tests/fuzz/` consulted as coverage evidence only; test quality not assessed
3. Analysis environment & tools
   - **Target environment:** GCC 13.3.0 (Ubuntu 13.3.0-6ubuntu2~24.04.1, `/usr/bin/c++` → `x86_64-linux-gnu-g++-13`) with libstdc++ 13 (`__GLIBCXX__` 20240904), `-std=c++23` (`CXX_EXTENSIONS OFF`), x86_64 Linux (glibc 2.39). Further supported toolchains per `./.github/workflows/build.yml`: GCC 14, Clang 19 and 20 (Linux), Apple Clang (macOS 15 runner), MSVC 2022 (`/W4 /permissive- /utf-8 /Zc:__cplusplus`; the language switch comes from `cxx_std_23` via CMake and was not taken from an MSVC build log: [MISSING - please supply] the exact `/std:` switch of the MSVC job, as `/std:c++latest` can enable features beyond C++23)
   - **Build system:** CMake 3.28.3 + Ninja 1.11.1; vcpkg manifest mode (builtin-baseline `277978ad2eddc3b05ecf288dcd33071968cd2f79`, local vcpkg checkout `93ad765c7b66ab9ce97469ec23a90b15c3a14ee5`); the look's production code has no package dependencies besides NewGUI's core (tests: GoogleTest, libpng, Skia, FreeType)
   - **Analyzed build configuration:** preset `ci`, `RelWithDebInfo`: `-O2 -g -DNDEBUG -std=c++23 -fPIC -Wall -Wextra -Wpedantic -Wdate-time -Werror -ffile-prefix-map=…`; exceptions and RTTI enabled (no `-fno-exceptions`/`-fno-rtti`), no sanitizers, no `-ffast-math`, no `-fno-strict-aliasing`/`-fwrapv`, no standard-library hardening (`_GLIBCXX_ASSERTIONS` not set); flags taken from `./build/ci/compile_commands.json` (entry for `./src/MacControlLook.cpp`). The shipped configuration is preset `package` (`Release`, `-O3 -DNDEBUG` per `CMAKE_CXX_FLAGS_RELEASE` in `./build/ci/CMakeCache.txt`, without tests); it was not built for this analysis. Semantically the two differ in the optimization level only (`NDEBUG` in both; the look contains no `assert`).
   - **Analysis tools used:** manual review (read-only), `grep`-based searches; compiler warnings as configured (`-Wall -Wextra -Wpedantic -Werror`). No clang-tidy (no `./.clang-tidy`), no cppcheck. No local build or execution for this analysis (Phase 3 requires a go-ahead).
4. Placement & Output
   - **Working directory (workdir):** `/home/dirk/IdeaProjects/NewGUI-macOS-Liquid-Glass` (absolute reference point; all relative paths refer to it)
   - **Report output path:** `./docs/assessment/DEFECT_ANALYSIS-2026-12-06T01-32-28.md` (relative to the workdir; prefix + ISO 8601 timestamp)
   - **Scope root (relative to the workdir):** `./` (production code in `./src/` and `./include/`)
   - **Path convention for finding locations:** `<path relative to the workdir>:<line>` (e.g. `./src/MacControlLook.cpp:1238`)

---

## 1. Executive summary

The macOS look is a small, stateless C++23 library: about 3,800 lines of production code, of which `./src/MacControlLook.cpp` (2,458 lines) and `./src/MacWindowDecorator.cpp` (521 lines) carry nearly all logic. The look draws through NewGUI's `DrawContext`/`Canvas` and holds no mutable state after construction: no `mutable`, `static` or `thread_local` state, no threads, no I/O, no owning raw pointers besides the plugin factory, whose ownership contract NewGUI documents. Whole defect classes are therefore absent: data races, lifetime defects across callbacks, resource leaks and persistence. The remaining risk is concentrated in geometry and arithmetic on caller-supplied rectangles and counts. Two runtime defects were confirmed statically:
- an unbounded loop over the slider's hash-mark count, which comes unchecked from the public `BSlider` API (Medium: hang or memory exhaustion on absurd input);
- the window frame of a window narrower than its three title-bar buttons, whose outline, shadow and resize areas follow the title bar's width instead of the content's, contrary to the contract its own test documents (Low, visual and hit-area inconsistency).

The fuzzer, the look's safety net for arbitrary geometry, does not reach eight drawing methods, among them the hash-mark loop, and generates only finite coordinates. Whether non-finite geometry can reach the look is an open question. CI builds with `-Werror` on five toolchains. CI runs ASan/UBSan and libFuzzer with ASan/UBSan, both demonstrably executed and green on code identical to the analyzed commit.

**Test verdict (variant b):** test quality was not assessed; per examined risk path:
- **Hash-mark loop:** covered only with 11 marks (`SliderTest`, `MetricsTest`); no test or fuzz case with a large count was found within `./tests/` and `./tests/fuzz/`.
- **Narrow window frame:** `WindowFrameTest.ANarrowWindowKeepsRoomForItsButtons` asserts the title bar, the bounds, the button and `RegionAt()`, but neither the drawn outline nor `ResizeAreas()`. `WindowFrameFuzz` draws random sizes but asserts only that the areas lie inside the bounds.
- **Menu shadow over a material:** `MenuTest.OverAMaterialItsShadowStaysBesideIt` asserts that no pixel lands on the menu.
- **Focus rings:** `ButtonTest.TheFocusRingReachesOverTheBezel`, `CheckBoxTest.OnlyAnEnabledBoxShowsTheFocus` (including `MarkFocusInsets()`), `SliderTest.TheFocusRingLiesAroundTheThumb` and `TextFieldTest.TheFieldIsARoundedRingAroundTheText` assert the geometry of the rings.

## 2. Scope & methodology

- **Analyzed:** `./src/` (static library `maclook_look`, plugin `maclook_plugin` → `ngui-look-mac`), `./include/maclook/MacLook.h`, the build descriptors `./CMakeLists.txt`, `./src/CMakeLists.txt`, `./cmake/MacLookCompilerOptions.cmake`, `./CMakePresets.json`.
- **Not analyzed:** `./external/NewGUI/` (submodule; only the call sites leading into the look were followed), `./tools/`, `./.github/scripts/`, generated and data directories (see metadata 2).
- **Test-scope variant:** (b). Tests and fuzz targets were searched by method name (`grep` over `./tests/*.cpp` and `./tests/fuzz/*.cpp`) and read where they cover an examined risk path.
- **Review depth achieved:** all files with score 3 to 5 were read completely; `./src/MacControlLook.h` was reviewed in a targeted way (class documentation, private section, declarations of the methods examined); the remaining low-score files were read completely (see table 4).
- **Detected stack:**
  - **Toolchain:** see metadata 3.
  - **Language features:** C++23 mode, but no C++23-only library features in the look (no `std::expected`, `std::print`, `std::flat_map`, ranges adaptors or `[[assume]]`); designated initializers, `std::optional`, `std::numbers`.
  - **Concurrency model:** none in the look. NewGUI may call the same look object from several window threads; this is safe because every method is `const`, the look is stateless, and the base look `fBase` is a `std::shared_ptr<const ControlLook>` without state (`./src/MacControlLook.h:531`, documentation lines 85-86). `MacWindowDecorator` is created per window (`./src/MacControlLook.cpp:2411-2415`).
  - **Error model:** none; drawing methods return early on degenerate rectangles.
  - **Memory model:** values and `std::shared_ptr`/`std::unique_ptr`. The plugin factory returns a raw `new` object (`./src/MacLookPlugin.cpp:16-19`). NewGUI's `NGUI_LOOK_PLUGIN` contract documents creation with `new` and destruction by the plugin's own `ngui_destroy_control_look()` with `delete` (`./external/NewGUI/include/ngui/LookPlugin.h:86-89`), so allocation and deallocation stay in the same module.
  - **Persistence and messaging:** none.
- **Static and dynamic analysis:**
  - **Compiler warnings:** `-Wall -Wextra -Wpedantic -Wdate-time -Werror` (MSVC `/W4 /WX`), configured in preset `ci` and executed in CI on GCC 13 and 14, Clang 19 and 20, Apple Clang and MSVC 2022.
  - **ASan + UBSan (without `vptr`, Debug):** configured (preset `asan`, job "Linux (asan, gcc-13)"); demonstrably executed in run `47586643544` on commit `22e55a4`, whose `./src/`, `./include/`, `./cmake/` and `./CMakeLists.txt` are identical to the analyzed commit and whose submodule tree is identical; result: success.
  - **libFuzzer with ASan + UBSan (Clang):** configured (`./.github/workflows/fuzz.yml`, nightly and on PRs; targets `LookDraw` and `WindowFrame`); demonstrably executed in run `47587233335` on commit `8926889`; result: success. The fuzzer's method coverage and value range are limited (finding 2, open question 5).
  - **CodeQL (c-cpp):** configured; results not assessed.
  - **clang-tidy, cppcheck, TSan, MSan:** not present. TSan is not needed for the look's own code (no shared mutable state).
- **Local verification:** none (no go-ahead for Phase 3). All findings are static arguments.
- **Limitations and blind spots:**
  - The Canvas, the Skia backend and the window logic in `./external/NewGUI/` were not analyzed.
  - Windows, macOS and Clang-specific behavior was not examined beyond the source.
  - The shipped `-O3` configuration was not built.

## 3. Statistics

| Finding type | Critical | High | Medium | Low | Total |
|---|---:|---:|---:|---:|---:|
| Runtime defect | 0 | 0 | 1 | 1 | 2 |
| Build/link defect | 0 | 0 | 0 | 0 | 0 |
| Coverage gap | 0 | 0 | 1 | 0 | 1 |
| Maintainability risk | 0 | 0 | 0 | 0 | 0 |
| Convention deviation | 0 | 0 | 0 | 1 | 1 |
| **Total confirmed** | 0 | 0 | 2 | 2 | 4 |

- **Open questions:** 1 (not counted above).
- **Systemic patterns:** 1.

## 4. File-ranking table

| File | Score | Rationale | Review depth |
|---|---:|---|---|
| `./src/MacControlLook.cpp` | 4 | about 90 drawing and metric methods on caller-supplied rectangles, counts and font sizes; loops, clipping (`Save`/`Restore`), radius arithmetic; hot path of every redraw; stateless | full |
| `./src/MacWindowDecorator.cpp` | 4 | hit-testing (`RegionAt`, `Footprint`, `ResizeAreas`) and drawing of the window frame; geometry for degenerate and narrow content; per-window state from the base class | full |
| `./src/MacLookPlugin.cpp` | 3 | shared-library entry point, ownership across the module boundary | full |
| `./src/MacPalette.cpp` | 2 | table-driven palette, one loop over constants | full |
| `./src/MacControlLook.h` | 2 | declarations, member `fBase` | targeted (class documentation, private section, declarations of the examined methods) |
| `./src/MacWindowDecorator.h` | 2 | declarations | full |
| `./src/MacColors.h` | 1 | `constexpr` color helpers | full |
| `./include/maclook/MacLook.h` | 1 | public declarations | full |
| `./CMakeLists.txt`, `./src/CMakeLists.txt`, `./cmake/MacLookCompilerOptions.cmake`, `./CMakePresets.json` | 2 | build configuration, flags, sanitizer and fuzz setup | full |

## 5. Findings

### 🔴 Critical

None.

### 🟠 High

None.

### 🟡 Medium

- [ ] 1. [./src/MacControlLook.cpp:1238] {Medium} {Confidence: high} {Runtime defect} {robustness}
  - Unbounded drawing loop on a caller-supplied count → `DrawSliderHashMarks()` emits one rounded rectangle per hash mark, up to `INT32_MAX` per side, so an absurd `BSlider::SetHashMarkCount()` makes every redraw of the slider take billions of canvas operations.
    - Violated contract/invariant: drawing a control must finish in bounded time and memory for any value the public API accepts; the fuzz harness states this design goal ("views have any size", `./tests/fuzz/LookDrawFuzz.cpp:61-62`). `BSlider::SetHashMarkCount(int32)` accepts any value without a bound (`./external/NewGUI/src/Slider.cpp:899-901`).
    - Feasible path: application → `BSlider::SetHashMarkCount(INT32_MAX)` and `SetHashMarks(Bottom)` → redraw → `./external/NewGUI/src/Slider.cpp:533` → `MacControlLook::DrawSliderHashMarks()` `./src/MacControlLook.cpp:1226` (`marks = max(count, 2)`) → loop `./src/MacControlLook.cpp:1238-1244`, one `FillRRect` per mark into the display list, twice for `BothSides` (`./src/MacControlLook.cpp:1248-1255`).
    - Triggering condition & premises: only on an edge case (a count far beyond the slider's length in points, e.g. from an unvalidated setting); every build configuration; deterministic.
    - Evidence status: static argument.
    - Impact: hang of the window's looper thread and memory exhaustion (display-list growth) on every redraw.
  - Fix strategy: bound the number of dots drawn by what the length can show (e.g. at most one per point, or snap the step to a minimum spacing), independent of the count; optionally validate the count in NewGUI as well.

- [ ] 2. [./tests/fuzz/LookDrawFuzz.cpp:148] {Medium} {Confidence: high} {Coverage gap} {test quality}
  - The look's fuzz target is the safety net for arbitrary geometry and counts, but it does not call eight drawing methods. Among them is the risk path of finding 1.
    - Risk path: `DrawSliderHashMarks()` (`./src/MacControlLook.cpp:1220-1256`, loop over a caller-supplied count); further unfuzzed methods: `DrawSplitter()` (`:1294`), `DrawBorder()` (`:1318`), `DrawScrollViewFrame()` (`:1091`), `DrawInactiveTab()` (`:1281`), `DrawTabFrame()` (`:1482`), `DrawArrowShape()` (`:1105`, delegates to the flat look), `MarkFocusInsets()` (`:945`).
    - Search scope: method names searched with `grep` in `./tests/*.cpp` and `./tests/fuzz/*.cpp`; the fuzzer's method dispatch in `./tests/fuzz/LookDrawFuzz.cpp` (the `switch` at line 148, all `look->` calls enumerated) and the assertions of `./tests/fuzz/WindowFrameFuzz.cpp` (lines 113-149) read. The unit tests found (`./tests/SliderTest.cpp`, `./tests/MacLookTest.cpp`, `./tests/BoxTest.cpp`, `./tests/TabTest.cpp`, `./tests/ScrollBarTest.cpp`, `./tests/CheckBoxTest.cpp`) call these methods with fixed, sane inputs only (e.g. 11 hash marks).
    - Result: no test found within the searched scope that calls these methods with large, empty, inverted or extreme inputs.
    - Evidence status: static argument (search).
    - Impact: concealed defect; finding 1 was not caught by the nightly fuzzing.
  - Fix strategy: add the eight methods to the fuzz target's method list, with the hash-mark count drawn from the full `int32` range.

### 🟢 Low

- [ ] 3. [./src/MacWindowDecorator.cpp:317] {Low} {Confidence: high} {Runtime defect} {correctness}
  - The window frame of a window narrower than its buttons is drawn wrong. For content narrower than 78 pt, the outline ring, the shadow and the resize areas enclose the title bar's width. Content, `RegionAt()` and `Footprint()` end at the content's width, so a strip below the title bar is enclosed by the outline without being part of the window. The resize areas on the right lie beside that strip, not at the content's edge.
    - Violated contract/invariant: the outline beside and below the content keeps the content's width ("the right side at 40, a point right of it below the title bar is no part of the frame", `./tests/WindowFrameTest.cpp:167-170`). The class documentation says the title bar extends beyond the window's right edge for such windows (`./src/MacWindowDecorator.h:29-31`).
    - Feasible path: application → `BWindow` with `BWindowFrames::Look`, content width below 78 pt (created so or resized; NewGUI keeps even an empty content, `./tests/WindowFrameTest.cpp:172-173`) → `MacWindowDecorator::_Frame()` returns `x1 = _BarWidth() + 1` (`./src/MacWindowDecorator.cpp:162`, `_BarWidth()` = `max(content width, 78)` `:384-387`). From there:
      - `Draw()` draws the outline ring around that rectangle (`:309-319`).
      - `_DrawShadow()` uses the same rectangle (`:348-362`).
      - `ResizeAreas()` puts the right-border, right-top and bottom areas at `f.x1` (`:174-186`).
      - By contrast, `RegionAt()` reports `RightBorder` at the content's width (`:244-261`, asserted at `./tests/WindowFrameTest.cpp:182`), and `Footprint()` takes the mouse at the content's right edge (`:215-216`).
    - Triggering condition & premises: only for windows whose content is narrower than 78 pt; deterministic; every build configuration.
    - Evidence status: static argument (not rendered; the test cited asserts the geometry methods only, not the drawing).
    - Impact: wrong result (visual): an outlined transparent strip with a shadow; the frame's hit areas disagree on where the right edge is.
  - Fix strategy: draw the outline and shadow as the union of the title bar (at `_BarWidth()`) and the content's outline (at the content's width), and derive the resize areas below the title bar from the content's width, as `RegionAt()` and `Footprint()` already do.

- [ ] 4. [./src/MacControlLook.h:81] {Low} {Confidence: high} {Convention deviation} {maintainability}
  - Three lines exceed the documented line length.
    - Rule: `max_line_length = 100` for C/C++ sources (`./.editorconfig:14`), tab width 4 (`./.editorconfig:13`).
    - Deviation: `./src/MacControlLook.h:81` (131 columns), `./src/MacControlLook.cpp:2207` (102), `./src/MacWindowDecorator.cpp:479` (101), with tabs expanded to 4.
    - Evidence status: static argument (`expand -t4` and column count).
    - Impact: maintainability.
  - Fix strategy: rewrap the three lines; optionally let CI check the limit.

### ❔ Open questions

- [ ] 5. [./src/MacControlLook.cpp:1133] {Potential severity: Low} {Open question} {robustness}
  - Non-finite geometry. Eight methods reject non-finite rectangles explicitly (`IsFinite()`, e.g. `./src/MacControlLook.cpp:1914`, `:2146`, `:2307`). The other 23 guards test only `x0 >= x1` / `y0 >= y1`, which a `NaN` coordinate passes (e.g. `DrawSliderBar()` `./src/MacControlLook.cpp:1133`, `DrawMenuBackground()` `:913`, `DrawTextControlBorder()` `:1362`). In `DrawSliderBar()`, `std::clamp` passes a `NaN` `sliderScale` through to the clip rectangle (`:1138-1143`).
    - Missing premise: whether NewGUI can hand the look non-finite rectangles, scales or positions at all (e.g. `BView::ResizeTo()`/`MoveTo()` with `NaN`, layout with infinite sizes), and how `gfx::Canvas` and the backends treat non-finite coordinates.
    - Missing evidence: NewGUI's validation of view frames and canvas operations, or a fuzz run of the look with non-finite inputs. The current fuzz generator produces only finite coordinates in ±4096 quarter points (`./tests/fuzz/LookDrawFuzz.cpp:63-71`).
    - Potential impact if confirmed: garbage drawing or, depending on the backend, undefined behavior inside it; the look itself performs no UB-prone conversion of such values.

## 6. Systemic patterns

- **Degenerate-geometry guards differ in strength.** The drawing methods protect themselves against unusable rectangles in two ways:
  - an explicit `IsFinite()` check plus an emptiness check (8 occurrences);
  - an emptiness check by comparison only, which non-finite values pass (23 occurrences, e.g. `./src/MacControlLook.cpp:913`, `:986`, `:1133`, `:1164`, `:1268`, `:1302`, `:1362`, `:1666`, `:1775`, `:1822`).

  Counting basis: `grep` over `./src/MacControlLook.cpp` for `IsFinite()` and for `x0 >= …x1` / `!(… x1 > … x0)`. The pattern documents a distribution of risk, not a defect at each occurrence; whether it matters depends on open question 5. A shared helper for "usable rectangle" would make the behavior uniform.

**Total systemic patterns:** 1.

---

## 7. Fixes

Added after the analysis, on the same branch, at the user's request; the sections above are left as they were found. Fixes 1 to 3 each come with a test that fails without them, and the full suite (92 tests, including the fuzz corpus replay) passes with all of them.

| Finding | Commit | Fix | Test |
|---|---|---|---|
| 1 (Medium, runtime defect) | `be333bf` | `DrawSliderHashMarks()` draws at most as many dots as fit a dot's width apart along the bar (71 on a 140 pt bar), at least the two ends; usual counts are unchanged. A non-finite length draws nothing. | `SliderTest.TheTickMarksAreDotsAndTheTriangleIsTheThumb`: 71 and 72 marks give 71 dots, `INT32_MAX` on both sides 142. |
| 2 (Medium, coverage gap) | `daf2eaf` | `LookDrawFuzz` calls the eight missing methods, `DrawSliderHashMarks()` with a count from the full `int32` range and a bound on the recorded operations; a seed per method and palette in `./tests/fuzz/corpus/LookDraw/`. The method byte now selects `% 48`; with `% 39` the `default` branch (insets) had been unreachable. | Seed `method-39` against the look before fix 1 ends in `std::bad_alloc`. |
| 3 (Low, runtime defect) | `18e541a` | For a window narrower than its buttons the outline goes around the title bar and the content, the shadow around the content, and the right and bottom resize areas lie at the content (`_BodyFrame()`); wider windows draw as before (snapshots unchanged). | `WindowFrameTest.ANarrowWindowsOutlineFollowsItsContent`: outline at x = 40.5, nothing at 78.5, right border area `{40, 0, 45, 7}`. |
| 4 (Low, convention deviation) | `ae494c0` | The three lines rewrapped; no change in behavior. No line in `./src/`, `./include/` is over 100 columns. | — |

Open question 5 needs no fix: the follow-up report `./docs/assessment/DEFECT_ANALYSIS-2026-12-06T10-05-19.md` resolves it (the Canvas drops non-finite operations).

Not changed: the systemic pattern of section 6 (comparison-only emptiness checks). It is no defect, since the Canvas drops non-finite operations; a shared helper would be a cleanup without a change in behavior.
