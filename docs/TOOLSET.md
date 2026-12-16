# Toolset

Supported versions of the toolchain. *Supported* means: the workspace
configures, builds, tests and passes every check with that version. The
*Tested* column names the versions that were run against this workspace in
December 2026: locally on Ubuntu 24.04.5 LTS, and in CI on the GitHub runner
images named under [Platforms](#platforms) (`.github/workflows/build.yml`).
A lower bound is given with the reason a test showed for it, or with where it
comes from when it was not tested here. The rules on language and compilers
of the cmake-canonical template apply to the code
([`CONVENTION.md`](https://github.com/dirkjink/cmake-canonical/blob/main/CONVENTION.md), section 2); the look
builds NewGUI along with it, so NewGUI's lower bounds are the look's as well:
NewGUI's public headers need C++23 (`std::expected`).

## Build tools

| Tool | Supported | Tested | Lower bound because |
| --- | --- | --- | --- |
| CMake | 3.28 or newer (policies up to 4.4) | 3.28.3 (locally, Ubuntu package; preset `ci`, all tests pass), 3.31.6 (CI: Linux, Windows), 4.5.1 (locally; CI: macOS) | `cmake_minimum_required(VERSION 3.28...4.4)` and the presets' `cmakeMinimumRequired`; file sets (`FILE_SET`), `block()` and `add_subdirectory(... SYSTEM)` |
| CMake for the `tidy` preset | 3.30 or newer | 3.31.6 (CI) | Before 3.30, `GenerateExportHeader` writes `#if 0` without `NOLINT`, which clang-tidy reports (found in the cmake-canonical template, not re-tested here) |
| CMake presets schema | 6 | 6 | Workflow presets (`cmake --workflow`) |
| Ninja | 1.11 or newer | 1.11.1 (locally), 1.13.2 (CI) | Generator of all presets; 1.11 is the Ubuntu 24.04 package, older versions were not tested |
| Git | with current security fixes (see below) | 2.43.0 (locally, Ubuntu package 1:2.43.0-1ubuntu7.5), 2.56.1 (CI) | Not determined; older versions were not tested |
| vcpkg | tested version only | tool 2026-11-30 (locally), 2026-10-29 (CI, pinned by the baseline); registry baseline `277978a` (2026-11-22), the same as NewGUI | Not determined; see [VCPKG.md](VCPKG.md) |

The presets turn off CMake's scanning for C++ modules
(`CMAKE_CXX_SCAN_FOR_MODULES=OFF`): neither the look nor NewGUI uses modules,
and Clang would otherwise need `clang-scan-deps` for it.

vcpkg builds the ports with its own CMake, pinned by the baseline (4.4.5), not
with the CMake that configures the workspace; see `.github/actions/setup-vcpkg`.

Git and submodules: NewGUI is a submodule (`external/NewGUI`), and recursive
clones had a critical vulnerability (CVE-2024-32002), fixed upstream in
2.39.4, 2.40.2, 2.41.1, 2.42.2, 2.43.4, 2.44.1 and 2.45.1. Distributions
backport such fixes without changing the upstream version (Ubuntu 24.04: from
package 1:2.43.0-1ubuntu7.1), so check the package version, not only
`git --version`.

The release assets (`.github/scripts/release-assets.sh`) need more than that:

- `git ls-files --recurse-submodules` for the source archive, with the
  submodule's files;
- GNU tar for `--format=gnu` and a reproducible archive (tested: 1.35), and
  `realpath -m` from GNU coreutils (tested: 9.4).

Ubuntu, the tested platform ([Platforms](#platforms)), ships both.

## Compilers

| Compiler | Supported | Tested | Notes |
| --- | --- | --- | --- |
| GCC | 13, 14 | 13.3.0 (locally and CI), 14.2.0 (CI) | |
| Clang | 19, 20 | 19.1.1 (CI), 20.1.2 (locally and CI) | NewGUI requires Clang 19: 17 and 18 have no `std::expected` with the GNU standard library |
| MSVC | Visual Studio 2022 (17.x) | 19.44.35230 (Visual Studio 2022 17.14, CI, preset `ci-msvc`) | Own preset with `/W4` instead of the GCC/Clang flags |
| Apple Clang | Xcode 16 or newer | 17.0.0 (Xcode 16.4, CI) | Lower bound not tested; Xcode 16.4 is the default of the runner image |

## Code quality tools

| Tool | Supported | Tested | Lower bound because |
| --- | --- | --- | --- |
| clang-format | 20 | 20.1.2 (locally and CI, job "Format, spelling and submodules"); no changes | The version CI checks with; the template supports 15 or newer (14 does not know `InsertBraces`), not re-tested here |
| clang-tidy | 20 | 20.1.2 (locally and CI, preset `tidy`); no findings | The version with which the look has no findings; the configuration is the template's (`.clang-tidy`); others were not tested |
| codespell | 2.3 or newer | 2.4.3 (locally and CI, pinned in `.github/requirements.txt`) | 2.2.6 does not know the inline `codespell:ignore` comment (found in the cmake-canonical template) |
| libFuzzer (preset `fuzz`) | Clang 20 | 20.1.2 (Ubuntu: `libclang-rt-20-dev`) | The version the Fuzz workflow uses; GCC has no libFuzzer, its test runs replay the corpus instead |
| Python (scripts in `.github/scripts`) | 3.12 | 3.12.3 (locally and CI) | The version of Ubuntu 24.04; older versions were not tested |

Formatting is clang-format's (`.clang-format`, the template's); CI fails on
any difference. The copies of NewGUI's tools in `tools/hey` and
`tools/replay` are checked as well: NewGUI formats with the same
configuration.

## Documentation tools

The docs site (preset `docs`, `.github/workflows/docs.yml`). The Python tools
are pinned by hash in `.github/docs-requirements.txt`; CI uses exactly those
versions.

| Tool | Supported | Tested | Lower bound because |
| --- | --- | --- | --- |
| Doxygen | 1.9.8 or newer | 1.9.8 (locally and CI) | Not determined below; 1.9.8 is the Ubuntu 24.04 package CI uses, and `libmaclook/cmake/libmaclook-api-docs.cmake` asks for it |
| gcovr | pinned version | 8.9 | Reads the coverage notes through the `gcov` of the compiler that wrote them (`gcov-13` for GCC 13) |
| MkDocs | pinned version | 1.6.1 | Builds the site from `mkdocs.yml`, with the hook `.github/scripts/mkdocs_links.py` |
| MkDocs Material | pinned version | 9.8.2 | The theme of the site |

## Reference programs (macOS)

`tools/mac-reference` renders and measures native AppKit controls; it runs on
a Mac, not in CI ([README](../tools/mac-reference/README.md)).

| Tool | Supported | Tested | Notes |
| --- | --- | --- | --- |
| macOS | 26 | 26.7.3 | The look is measured against macOS 26 (Liquid Glass) |
| Swift (`swiftc`, `swift`) | from the Command Line Tools | version not recorded | Xcode is not needed |
| Python with Pillow and numpy | – | versions not recorded | Only for `analyze.py`, in a venv of its own |

## Platforms

| Platform | Status | Runner image in CI |
| --- | --- | --- |
| Linux (Ubuntu 24.04.5 LTS) | tested locally and in CI | `ubuntu-24.04` 20261129.29.1 |
| Windows (Windows Server 2022) | tested in CI | `windows-2022` 20261129.381.1 |
| macOS (macOS 15.8.2, Apple Silicon) | tested in CI (optional job, not required for a merge) | `macos-15-arm64` 20261130.0572.1 |

The runner images change every week or two, and with them CMake, Ninja, Git
and the compilers of the Windows and macOS jobs. A job's log names its image
under "Runner Image"; the image's software report lists the versions.

## Changing a version

Run every check of the Build workflow (presets `ci`, `ci-msvc`, `multi`,
`shared`, `asan`, `tidy`, `docs`, `fuzz`, codespell, and the standalone build
against an installation), then update this file. For vcpkg, also the recipes
in [VCPKG.md](VCPKG.md).
