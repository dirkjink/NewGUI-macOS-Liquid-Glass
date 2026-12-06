# Architecture & Appropriateness Analysis: NewGUI-macOS-Liquid-Glass (macOS look "mac-liquid-glass" for NewGUI)

1. Identification of the Codebase
   - **Repository:** `https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass.git`
   - **Commit (full object ID, SHA-1 object format):** `6c8a4ef0480813e2d8845bd028fd45d85117b92a`
   - **Reference (Branch/Tag):** `refs/heads/main` (merge of PR #87); no tag. Submodule `./external/NewGUI` at `e7dde8d91666c519ccc03a74e480f6b2f8d2a711`.
   - **Working tree:** clean within the analyzed scope (`./src/`, `./include/`, `./CMakeLists.txt`, `./cmake/`, `./tests/`). Outside it, but in the repository:
     - modified: `./mkdocs.yml` (one navigation entry);
     - untracked: `./docs/architektur.md`, `./docs/architektur.svg`, `./docs/assessment/COMMENT_AUDIT-2026-12-06T11-04-27.md`.

     None of these is a rule source applied here: the architecture document is a description of this very state, not a decision record. The analyzed scope is reconstructable from the commit; the untracked documents are not part of it.
   - **Applied architectural rules:**
     - NewGUI's specification `./external/NewGUI/docs/canvas-core-profil-spezifikation.md`, section 18 "Looks" (rules L1-L15; 18.6 plugins, 18.9 window frames, 18.10 colors, 18.20 materials);
     - NewGUI's ADRs in `./external/NewGUI/docs/adr/`: ADR-028 Skia as target backend, ADR-029 Blend2D as permanent second backend, ADR-054 system colours. All are at submodule commit `e7dde8d…`, status Accepted.
     - The look's own documented intent: `./README.md` (usage, release, the per-design-generation rule).

     The look repository has no ADRs and no architecture-conformance configuration of its own.
2. Scope of the Analysis
   - **Included:**
     - targets `maclook_look` (`./src/`, `./include/maclook/`) and `maclook_plugin` (`./src/MacLookPlugin.cpp`);
     - the build description `./CMakeLists.txt`, `./src/CMakeLists.txt`, `./cmake/`;
     - the release packaging `./.github/scripts/release-assets.sh`, as part of the distribution model.
   - **Excluded:**
     - `./external/NewGUI/` (vendored dependency; read as the interface the look implements);
     - `./tools/` (reference programs and copies of NewGUI tools outside the build, `./README.md:59`);
     - `./build/` (generated), documentation, the remaining CI scripts (read only for the baseline).
   - **Test code:** not an analysis subject in depth. Testability, the shape of the test suite (`./tests/`) and the test-support coupling are read as architecture signals; one test-architecture finding (2) follows from that reading.
3. Analysis Environment & Tools
   - **Target Environment:** GCC 13.3.0 with libstdc++ 13, `-std=c++23 -O2 -g -DNDEBUG -Wall -Wextra -Wpedantic -Wdate-time -Werror` (preset `ci`, `RelWithDebInfo`); language level and flags from `./build/ci/compile_commands.json`.
   - **Supported toolchain matrix (per target):**
     - `maclook_look` incl. the public header: GCC 13/14 and Clang 19/20 on Ubuntu 24.04, Apple Clang on `macos-15`, MSVC 2022 on `windows-2022` (`./.github/workflows/build.yml`). `cxx_std_23` is `PUBLIC`, so consumers need C++23 (`./cmake/MacLookCompilerOptions.cmake`).
     - `maclook_plugin`: the same matrix; the shipped binary only from GCC 13/libstdc++ (`./.github/scripts/release-assets.sh:18-19`).
     - Exact Apple Clang version and the MSVC language switch: [MISSING - please supply].
   - **Distribution model & compatibility promises:**
     - `maclook_look`: a static library for applications that add the repository with `add_subdirectory()` and link `maclook::look` (`./README.md`, section "Benutzen"). There are no install rules and no exported CMake package (`grep install(` over the build description: no hit), hence no ABI promise. Consumers build from source.
     - `maclook_plugin`: a `MODULE` library `ngui-look-mac-liquid-glass` with NewGUI's C entry points (`NGUI_LOOK_PLUGIN`). It links `libngui` statically. Promise in `./README.md:219-221`: "Das Plugin muss mit demselben Compiler und derselben NewGUI-Version gebaut sein wie die Anwendung, sonst lehnt NewGUI es ab".
     - Release assets (`./.github/scripts/release-assets.sh`): the source archive and a prebuilt `linux-x86_64` plugin. No release has been published yet (`gh release list`: empty).
   - **Build system:** CMake 3.28.3 (local; minimum 3.27) + Ninja 1.11.1, vcpkg manifest (`./vcpkg.json`, feature `tests` with Skia and Blend2D).
   - **Analysis tools used:** text search over `#include` and the CMake descriptions; compile times from the existing `./build/ci/.ninja_log` (read only, no build run for this analysis); `git log`. No `cmake --graphviz`, no consumer compile check: these need a build outside the workdir and the go-ahead. No architecture-conformance tool is configured, so there is nothing to execute.
4. Placement & Output
   - **Working directory (workdir):** `/home/dirk/IdeaProjects/NewGUI-macOS-Liquid-Glass` (absolute reference point; all relative paths refer to it)
   - **Report output path:** `./docs/assessment/ARCHITECTURE_REVIEW-2026-12-06T13-01-03.md` (relative to the workdir; prefix + ISO 8601 timestamp). Existing analysis documents in `./docs/assessment/` were left untouched.
   - **Scope root (relative to the workdir):** `./`
   - **Path convention for findings:** `<path relative to the workdir>:<line>`; findings about whole units name the target or directory instead.

---

## 1. Executive Summary

The architecture fits its problem well. The look is a small, stateless library (about 3,800 lines) that implements one externally defined interface (NewGUI's `ControlLook` and `WindowDecorator`).
- It is cut the way NewGUI cuts its own looks: one class per look, one per window frame, of the same size as NewGUI's flat look (2,181 lines) and Haiku look (3,936).
- It depends only on NewGUI's public core headers and draws only through the `DrawContext` (L1). That makes it backend-, platform- and thread-agnostic.
- Composition with the flat look (`fBase`) is the proportionate way to stay complete while the macOS shapes replace the flat ones method by method. It is load-bearing, not ceremony.

There is no over-engineering to speak of: no home-grown facilities, no speculative abstractions, no layers beyond the interface.

The mismatches sit at the edges, all under-engineering of a boundary:
- **CMake embedding (finding 1):** the root `CMakeLists.txt` force-writes six of NewGUI's cache options even when an application already brings NewGUI. On the next configure, this silently switches off the host's Skia and NewGUI tests on the documented integration path.
- **Interface enumerations in the tests (finding 2):** three hand-kept lists of the look interface, one of them borrowed from NewGUI's private test tree. They let new interface methods escape fuzzing and comparison unnoticed; this already happened once.
- **Prebuilt plugin (open question 3):** the release asset ships a plugin whose binary dependencies on NewGUI reach further than NewGUI's build key checks.

The runtime view is simple and owned. The look holds no resources and no threads; the window owns each frame and keeps its look alive (L13/L14); a failed plugin load is NewGUI's error path.

**Test verdict.**
- **Testability of the architecture:** very good. A look is a pure function from (rectangle, state, palette) to recorded canvas operations, so every drawing method can be verified in isolation without a window, platform or backend. Rendering, cross-backend comparison and window-level scenarios are added only where they say something.
- **Utilization and pyramid:** used well. One test executable (92 test cases) mixes recorded-list tests, rendered comparisons against macOS reference images, snapshots, a few headless-window scenarios, fuzz-corpus replays and the backend comparison. The weight is on isolated tests; the window tests are deliberate integration checks.
- **Gaps and anomalies:**
  - three hand-kept enumerations of the look interface (`EveryLookCall()` from NewGUI's private test tree, `NewGUIsCalls()`, the fuzz switch), so coverage of new interface methods depends on memory (finding 2);
  - the shipped embedding configuration, the look as a subproject of an application with its own NewGUI, is built by no test or CI job; that is why finding 1 went unnoticed.

## 2. Problem baseline & methodology

**Core domain.**
- The look draws NewGUI's controls and window frame like macOS 26 (Liquid Glass) on every platform NewGUI runs on (source: `./README.md`).
- 100 `override` declarations in `./src/MacControlLook.h`, overloads included; 15 calls forward to the flat look (`fBase->`, `./src/MacControlLook.cpp`).
- Code mass: 3,817 lines in `./src/` and `./include/` (`wc -l`), of which 2,466 in `./src/MacControlLook.cpp` with 164 `constexpr` measurement constants.

**Real requirements and scale.**
- **Fidelity to macOS:** measured against reference images; 97.40 % mean agreement (source: `./README.md`, "Übereinstimmung mit macOS").
- **Platforms:** Linux, Windows, macOS (CI matrix).
- **Performance:** no latency or memory budget is documented (assumption: per-frame drawing of a few dozen controls, where the cost is in the backend, not in the look).
- **Team:** one human maintainer plus AI assistants (source: `git log` authors and trailers).
- **No release yet**, version 0.1.0 (`./CMakeLists.txt:15`, `./vcpkg.json`).

**Distribution, compatibility and toolchain constraints.**
- Static library consumed from source via `add_subdirectory()`: no ABI promise, no installed package.
- Plugin consumed binarily by NewGUI's loader. The loader checks the interface version (23) and a build key: NewGUI's major.minor, compiler family and major version, standard library, and on MSVC runtime and iterator debug level (`./external/NewGUI/include/ngui/LookPlugin.h:42-70`).
- All toolchain constraints in force are current; no workaround for a toolchain outside the matrix was found.

**Documented architectural intent.**
- NewGUI's look rules: L1 draw only through the `DrawContext`; L4 const and stateless; L6 the rectangle by reference; L8 new methods only at the end with a default; L9 conformance check; L12 the plugin's version check; L13/L14 frame ownership; L15 colors.
- ADR-028 (Skia default), ADR-029 (Blend2D kept as second backend), ADR-054 (system colours).
- The look's README: one repository per Apple design generation.

The code conforms to all of these (checked by reading: `const` everywhere, `fBase` set only in the constructor, no global object used except `Palette::Default()`/`Dark()` as constant tables).

**Technology coherence.**
- No concurrency of its own (stateless, called from many window threads; L4).
- No error model needed: drawing is `void`, absent values are `std::optional`.
- Ownership: `std::shared_ptr<const ControlLook>` and `std::unique_ptr<WindowDecorator>` as NewGUI prescribes; the plugin's raw pointer from `new` as `NGUI_LOOK_PLUGIN` requires.
- Standard library only; no third-party foundation in the shipped code.

**Physical structure.**
- Two targets. `maclook_plugin` links `maclook_look`, which links `ngui::ngui` `PUBLIC`.
- The look's sources include only NewGUI's public headers (26 distinct includes, none from `./external/NewGUI/src/`), so there is no cycle and no god header.
- Compile times from `./build/ci/.ninja_log`: `MacControlLook.cpp` 5.9 s, `MacWindowDecorator.cpp` 4.9 s, `MacPalette.cpp` 2.2 s, `MacLookPlugin.cpp` 4.4 s.
- The tests include NewGUI's *private* test sources through `"${PROJECT_SOURCE_DIR}/external/NewGUI/tests"` (`./tests/CMakeLists.txt:39-41`; used by `./tests/MacLookTest.cpp:27` and `./tests/CrossBackendTest.cpp`).

**Runtime flows (traced).**
- **Normal:** application → `RegisterMacLook()` → `LookRegistry::Register()` → `SetCurrent()` (L9 check) → a window's view calls `Look().Draw…()` with its `DrawContext` → `MacControlLook` records onto the window's `gfx::Canvas` → the backend renders the DisplayList. Colors: `BApplication` → `LookRegistry::Current()->Colors()` → `MacPalette()`.
- **Failure / shutdown:**
  - A plugin with the wrong interface version or build key is rejected by `LookRegistry::LoadPlugin()` with an error and stays unloaded (L12).
  - Non-finite geometry is dropped by the Canvas (defect analysis).
  - On a look change, a window keeps the look that made its frame until the frame is destroyed (L14).

  The look owns nothing that needs stopping.

**Architecture enforcement.**
- None in this repository: no dependency rules, no include checker, no clang-tidy.
- NewGUI's own boundary check (`sdl-boundary`) does not cover the look.
- The CI enforces warnings as errors, the `.editorconfig` rules and the test-rationale form (run 47644777973 on this commit: green).

**Test topology.**
- One executable `maclook_tests` linking `maclook::look`, `ngui::skia`, `ngui::blend2d` and `ngui::testkit_main` (`./tests/CMakeLists.txt`).
- 92 `TEST`s in 18 files plus fuzz-corpus replays.
- The seam is the `DrawContext`: tests record into a `gfx::Canvas`, compare dumps, or render with Skia/Blend2D and compare against reference images.
- A few tests open a window on NewGUI's headless platform.
- No preprocessor seams, no mocks needed.
- Libfuzzer targets in the same tree (`./tests/fuzz/`).

**Review depth.** All score-4/5 units were read in full; see section 4.

**Blind spots.**
- No consumer project was built: finding 1 rests on CMake's documented cache semantics and the code, not on a reproduced configure.
- No `cmake --graphviz`.
- The plugin's binary dependencies (open question 3) were traced in the headers, not measured with a symbol diff.

## 3. Statistics

| Severity | Over-engineering | Under-engineering | Total |
|---|---:|---:|---:|
| 🔴 Critical | 0 | 0 | 0 |
| 🟠 High | 0 | 1 | 1 |
| 🟡 Medium | 0 | 1 | 1 |
| 🟢 Low | 0 | 0 | 0 |

- **Open questions:** 1 (not counted above).
- **Systemic patterns:** 1.

## 4. Ranking table

| Unit | Score | Rationale | Review depth |
|---|---:|---|---|
| Build integration (`./CMakeLists.txt`, `./src/CMakeLists.txt`) | 5 | the seam between the look and a host's NewGUI; options of another project are set here | full |
| `MacControlLook` (`./src/MacControlLook.h`, `.cpp`) | 4 | the central class, 2,466 lines, about 100 overrides, delegation to the flat look | full (read for the earlier analyses of this day, re-checked for structure) |
| Plugin target and release packaging (`./src/MacLookPlugin.cpp`, `./.github/scripts/release-assets.sh`) | 4 | a binary boundary across which C++ types and statically linked toolkit code meet | full |
| Test architecture (`./tests/CMakeLists.txt`, `./tests/MacLookTest.cpp`, `./tests/CrossBackendTest.cpp`, `./tests/fuzz/LookDrawFuzz.cpp`) | 4 | as a signal: seams, link footprint, coupling to NewGUI's test tree | targeted (structure, includes, enumerations) |
| Public header `./include/maclook/MacLook.h` | 3 | the API applications see | full |
| `MacWindowDecorator` (`./src/MacWindowDecorator.h`, `.cpp`) | 3 | the second implemented interface, with state | full |
| `./src/MacPalette.cpp`, `./src/MacColors.h` | 1 | a color table and a helper | full |
| `./tools/` copies, CI scripts copied from NewGUI/Beezer | 1 | outside the build; copying is the documented setup practice (template rule) | skimmed |

## 5. Findings

### 🔴 Critical

None.

### 🟠 High

- [ ] 1. [./CMakeLists.txt:40] {High} {Confidence: high} {Under-engineering} {Physical Design & Build Topology}
  - Embedded in an application that already has NewGUI, the look overwrites six of NewGUI's cache options and so reconfigures the host's NewGUI on the next CMake run.
    - Actual structure:
      - `./CMakeLists.txt:40-49` sets `NGUI_BUILD_TESTS`, `NGUI_BUILD_TOOLS`, `NGUI_BUILD_TESTKIT`, `NGUI_WITH_SKIA`, `NGUI_WITH_BLEND2D` and `NGUI_FUZZING` with `set(… CACHE BOOL "" FORCE)`. The values come from the look's own options; `MACLOOK_BUILD_TESTS` defaults to `PROJECT_IS_TOP_LEVEL`, so a subproject gets `OFF`.
      - The guard at `:50-54` ("An application that adds the look with add_subdirectory() and has NewGUI already keeps its own") skips only `add_subdirectory(external/NewGUI)`, not the cache writes before it.
    - Solved problem / justifying force: for the look's own build, the options select a lean NewGUI (core only, Skia and Blend2D for the tests). That force covers the case where the look builds NewGUI itself. For a host that already has NewGUI, there is no force: the comment at `:50-51` states the opposite intent.
    - Cost:
      - The documented integration (`./README.md`, "Benutzen": NewGUI and the look via `add_subdirectory()`) works on the first configure, because NewGUI's options were already evaluated.
      - On every later configure, the forced cache values apply: the host's NewGUI is built without Skia (`NGUI_WITH_SKIA=OFF`) and without its tests. Targets the host links (`ngui::skia`) disappear, or the application runs without its renderer.
      - The failure appears one configure later than its cause and points into NewGUI, not at the look.
    - Evidence:
      - `set(<var> … CACHE … FORCE)` replaces an existing cache entry, and `option()` does not override an existing cache entry. That is CMake's documented behavior, unchanged by CMP0077, which concerns only normal variables.
      - The edge: `./CMakeLists.txt:43` writes `NGUI_WITH_SKIA`; `./external/NewGUI/CMakeLists.txt:33` reads it as an `option()` on the next configure.
      - Not reproduced with a consumer project, which needs a build outside the workdir and the go-ahead.
    - Proportionate alternative: write these values only when the look builds NewGUI itself, inside the `if(NOT TARGET ngui::ngui)` block. Use normal variables instead of forced cache entries; with `cmake_minimum_required(3.27)`, CMP0077 is NEW and `option()` honors them. A consumer project in CI (an application with NewGUI that adds the look, configured twice) would keep the boundary tested. No cost beyond a few lines; the look's own build stays as it is.
    - Reversibility: cheap, local to `./CMakeLists.txt`; no consumer depends on the current behavior.

### 🟡 Medium

- [ ] 2. [./tests/CMakeLists.txt:39] {Medium} {Confidence: high} {Under-engineering} {Testability & Test Architecture}
  - The look interface is enumerated three times by hand in the tests, one of them from NewGUI's private test tree. None of the lists fails when NewGUI adds a method.
    - Actual structure:
      - `test::EveryLookCall()` from NewGUI's `tests/look/LookCalls.h`, which is not part of the test kit `ngui::testkit` (`./external/NewGUI/include/ngui/test/` has no such header). It is reached through the include path `./tests/CMakeLists.txt:39-41` and lists the 28 methods of Haiku's interface; it was last changed with the Haiku port.
      - `NewGUIsCalls()` in `./tests/CrossBackendTest.cpp` adds 25 calls for NewGUI's extensions.
      - `./tests/fuzz/LookDrawFuzz.cpp` has its own 48-case `switch`.
      - `MacLookTest` ("every method draws or delegates", `./tests/MacLookTest.cpp:141-160`) sees only the first list.
    - Solved problem / justifying force: completeness checks over the interface are load-bearing; they are how the look's tests notice an unhandled method. The force carries one list, not three, and not a private copy that does not track the interface.
    - Cost:
      - Every interface version bump (23 so far, `ControlLook::kInterfaceVersion`) needs three manual edits in the look repository.
      - A forgotten edit is silent. It happened once: the defect analysis of 2026-12-06 found 8 methods never fuzzed (finding 2, fixed in `daf2eaf`).
      - The coupling to NewGUI's private test tree means a reorganization of NewGUI's tests breaks the look's build without a contract.
    - Evidence: the three locations above; the include path; the fuzz gap as a realized cost.
    - Proportionate alternative: one complete list of the interface where the interface lives. Ideally that is NewGUI's test kit, as a public `ngui/test` header extended in the same PR as each interface method, and consumed by all three places. Cost: one NewGUI PR and moving the look's two private lists onto it. Benefit: new methods reach the fuzzer, the backend comparison and the completeness test automatically.
    - Reversibility: test code only; no consumer affected.

### 🟢 Low

None.

### ❔ Open questions

- [ ] 3. [target `maclook_plugin`, `./.github/scripts/release-assets.sh:16-19`] {Potential severity: High}
  - Does the prebuilt plugin in the release have a consumer for which NewGUI's build key is a sufficient compatibility check?
    - Affected unit/scope: the release asset `newgui-macos-liquid-glass-<version>-linux-x86_64.tar.gz` and the promise in `./README.md:219-221`.
    - Unresolved premise:
      - The plugin links `libngui` statically and runs its own copy of NewGUI's non-virtual code on the host's objects. That covers recording into the host's `gfx::Canvas`, reading the `DrawContext`, returning a `Palette` by value from `Colors()`, and reading a `BControl` in `Flags()` via the flat look. So it depends binarily on the object layout of these types.
      - The loader checks the interface version, which covers the `ControlLook` vtable, and a build key with NewGUI's major.minor. It does not check NewGUI's commit or an ABI hash.
      - Before 1.0, NewGUI changes daily within 0.1. A host built from another 0.1 commit with a changed `Canvas` or `Palette` layout but the same interface version would load the plugin and run into undefined behavior.
      - No release exists yet, so no concrete consumer is known.
    - Needed evidence: who is meant to use the prebuilt plugin (applications built from the same tag only, or any NewGUI 0.1 application); then a symbol and layout comparison of the affected types between two NewGUI commits, or a statement from NewGUI that layout changes within a minor version bump the interface version.
    - Potential impact: with external consumers on other NewGUI commits, silent memory corruption in the drawing path (High). Restricted to the same tag, none. The remedy would lie in NewGUI (a finer build key) or in the release notes (asset only for applications built from the same tag).

## 6. Systemic patterns

- **Hand-kept enumerations of the look interface.** NewGUI's interface grows at the end with every version (L8). The look's repository mirrors it by hand in several places that no compiler or test ties to the interface:
  - three test-side lists (finding 2);
  - the class comment of `MacControlLook`, which lists about 60 overrides (comment audit 2026-12-06T11-04-27, finding 5; code-style analysis, finding 2).

  Four occurrences, counted by reading `./tests/` and `./src/MacControlLook.h`. Two of them have already drifted once.
  - Strategy: one checked list in NewGUI's test kit for the tests; a rule statement instead of a list in the class comment.

**Total systemic patterns:** 1.

---

## 7. Reproduction and fixes

Added after the analysis, at the user's request; the sections above are left as they were found.

- **Finding 1, reproduced (after the go-ahead, outside the workdir):** a consumer project that adds NewGUI with `NGUI_WITH_SKIA=ON`, then the look, and links `ngui::skia`. Configure only, Skia from the existing vcpkg tree.

  | Configure | `NGUI_WITH_SKIA` after NewGUI | target `ngui::skia` | cache after the look | result |
  |---|---|---|---|---|
  | first | `ON` | present | `OFF` | succeeds |
  | second, nothing changed | `OFF` | missing | `OFF` | `Target "app" links to: ngui::skia but the target was not found` |

- **Finding 1, fixed (`a8c906d`):**
  - The six values are set only when the look adds NewGUI itself, as normal variables that NewGUI's `option()`s take (CMP0077).
  - `./tests/embedding/CMakeLists.txt` is an application with its own NewGUI (NewGUI's tools on, no packages needed) that fails when the look changes an `NGUI_` cache entry. Before the fix it failed on the first configure (`NGUI_BUILD_TOOLS: ON -> OFF`); after it, both configures pass.
  - The CI job "Embedding" runs it twice as part of the required check `Build`.
  - A fresh configure of the look itself still yields the same NewGUI targets (`ngui_skia`, `ngui_blend2d`, `ngui_testkit`; no NewGUI tests or tools). All 94 tests pass.
- **Open question 3, answered by documentation:** The prebuilt plugin is meant for applications built from the same NewGUI commit as the release (the tag's submodule) with GCC 13 and libstdc++.
  - `./README.md` ("Benutzen" and "Release") now says so and why: NewGUI's loader checks the version and the compiler, not the commit, while the plugin runs its own copy of NewGUI's code on the application's objects.
  - `./.github/scripts/release-assets.sh` puts a `README.txt` naming that NewGUI commit into the plugin archive.
  - A finer build key (NewGUI's commit or an ABI hash) would be a change to NewGUI's plugin mechanism. It is not made here.
- **Finding 2, fixed:**
  - NewGUI #341 moved the list into the test kit as `<ngui/test/LookCalls.h>`, added `EveryAddedLookCall()` (NewGUI's 25 additions) and a `static_assert` on `ControlLook::kInterfaceVersion` that makes a new interface version add its methods there.
  - In the look, after the submodule bump: `MacLookTest` and `CrossBackendTest` use the header, the backend comparison drops its own list, and the include path into `./external/NewGUI/tests` is gone. `LookDrawFuzz` has case 47, which draws every method of both lists with fuzzed rectangles and states, so a method NewGUI adds is fuzzed without a case of its own.
  - Remaining hand-kept: the method-specific fuzz cases, which fuzz the arguments beyond rectangle and state, on purpose.

