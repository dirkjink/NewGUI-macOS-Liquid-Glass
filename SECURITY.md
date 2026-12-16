# Security policy

## Supported versions

The macOS look is still being built; there is no release yet. Security fixes go
into `main`. From the first release on, only the latest version receives fixes.

## Reporting a vulnerability

Please do **not** report vulnerabilities as an issue, but confidentially via
[GitHub Security Advisories](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/security/advisories/new).

Helpful are:

- a description of the vulnerability and its impact
- the affected version or commit
- steps to reproduce, if possible with a small program or an input that triggers the
  bug

An acknowledgment of receipt comes within a few days. Please allow reasonable time for a fix
before any disclosure. Bugs that lie in the toolkit belong to
[NewGUI](https://github.com/dirkjink/NewGUI/security/advisories/new).

## Notes on scope

The look draws in every window of an application. It gets the views' bounds, their
state, and their labels as they are: empty, inverted, or huge rectangles and
labels made of arbitrary bytes. As a plugin, an application loads it with its own privileges.
Reports are explicitly welcome about:

- **memory errors** (overflows, use-after-free, undefined behavior) while drawing or
  measuring,
- a **plugin** that NewGUI's loader accepts despite a different build key or a different
  interface version.

Measures already in place:

- **The look draws only through the `look::DrawContext`** (canvas, palette, text system), as NewGUI
  requires of every look (rule L3); it holds no mutable state after it is created
  (rule L4).
- **Dependencies are checked continuously.** The build workflow produces an SBOM (SPDX 2.3) of
  everything the look ships: the vcpkg dependencies (none so far) and NewGUI with the
  commit of the submodule. It fails if one of them is affected by a vulnerability known in
  [OSV](https://osv.dev/), on every change and weekly. Exceptions are listed with a
  rationale and an expiry date in `osv-scanner.toml`. The SBOM is attached to every run as an artifact.
  Dependabot proposes updates of the vcpkg baseline, the NewGUI submodule, the SHA-pinned
  actions, and the Python packages of the docs.
- **The drawing methods and the window frame are fuzzed.** The fuzz target `libmaclook.mac_control_look.fuzz` calls
  the drawing methods in any order with arbitrary rectangles, states, colors, and
  labels; `libmaclook.mac_window_decorator.fuzz` gives the window frame an arbitrary state (size, title,
  flags, buttons) and checks its geometry (`libmaclook/libmaclook/*.fuzz.cpp`, `libmaclook/tests/README.md`). The workflow Fuzz
  examines both every night with AddressSanitizer and
  UndefinedBehaviorSanitizer, NewGUI's code included; every test run replays the
  checked-in findings.
- **Every change runs through AddressSanitizer and UndefinedBehaviorSanitizer.** The
  build workflow also runs all tests in the preset `asan`.
- **The build is reproducible.** The same commit and the same compiler produce a
  byte-identical library and a byte-identical plugin. The build workflow checks this on
  every change.
- **Release assets carry SLSA provenance.** The release workflow builds the source archive, plugin,
  and SBOM from the release tag, attaches them to the GitHub release, and adds an SLSA provenance
  signed with Sigstore (`*.intoto.jsonl`), verifiable with
  [slsa-verifier](https://github.com/slsa-framework/slsa-verifier) (README, section "Release").
- **Static analysis and Scorecard as soon as the repository is public.** CodeQL (C++, the
  workflows, and the Python scripts) and OpenSSF Scorecard are set up; while the
  repository is private, they skip themselves (README, section "Repository visibility and settings").
