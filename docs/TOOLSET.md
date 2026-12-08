# Tools

The supported versions of the tools. *Supported* means: the workspace configures, builds, tests, and passes every check with this version. The column *Verified* names where that is shown: in CI (`.github/workflows/build.yml`) or locally on Ubuntu 24.04.5 LTS in December 2026. NewGUI's rules on language and compilers apply to the code ([`CONVENTIONS.md`](https://github.com/dirkjink/NewGUI/blob/main/CONVENTIONS.md), section 1); the lower bounds here are those of NewGUI, which the look builds along with it.

## Build tools

| Tool | Supported | Verified | Lower bound because |
| --- | --- | --- | --- |
| CMake | 3.28 or newer (policies up to 4.4) | 4.5.1 locally; the runners' CMake version in CI | `cmake_minimum_required(VERSION 3.28...4.4)`, file sets (`FILE_SET`), `block()`, and `add_subdirectory(... SYSTEM)` |
| CMake for the preset `tidy` | 3.30 or newer | the runners' CMake version | Before 3.30, `GenerateExportHeader` writes `#if 0` without `NOLINT`, which clang-tidy reports |
| CMake presets schema | 6 | 6 | Workflow presets (`cmake --workflow`) |
| Ninja | 1.11 or newer | 1.11.1 | Generator of all presets |
| vcpkg | the baseline's version | registry commit `277978a` (2026-11-22), the same as NewGUI | see [VCPKG.md](VCPKG.md) |

The presets turn off CMake's scanning for C++ modules (`CMAKE_CXX_SCAN_FOR_MODULES=OFF`): neither the look nor NewGUI uses modules, and Clang would otherwise need `clang-scan-deps` for it.

## Compilers

| Compiler | Supported | Verified | Notes |
| --- | --- | --- | --- |
| GCC | 13, 14 | CI (jobs `Linux (gcc-13)`, `Linux (gcc-14)`), locally 13.3.0 | |
| Clang | 19, 20 | CI (jobs `Linux (clang-19)`, `Linux (clang-20)`), locally 20.1.2 | NewGUI requires Clang 19: 17 and 18 have no `std::expected` with the GNU standard library |
| MSVC | 2022 (17.x) | CI (job `Windows (msvc-2022)`, preset `ci-msvc`) | own preset with `/W4` instead of the GCC/Clang flags |
| Apple Clang | Xcode 16 or newer | CI (job `macOS (apple-clang)`) | |

## Code quality tools

| Tool | Supported | Verified | Lower bound because |
| --- | --- | --- | --- |
| clang-tidy | 20 | 20.1.2, CI (preset `tidy`) and locally | The version with which the look has no findings; the configuration is NewGUI's (`.clang-tidy`) |
| codespell | 2.3 or newer | 2.4.3 | 2.2.6 does not know the comment `codespell:ignore` |
| libFuzzer (preset `fuzz`) | Clang 20 | 20.1.2 (Ubuntu: `libclang-rt-20-dev`) | The version of the fuzz workflow; GCC has no libFuzzer, its test runs replay the corpora instead |

Formatting is not done with clang-format: as in NewGUI, it cannot produce the tabular class declarations of Haiku's style (NewGUI's `CONVENTIONS.md`, section 4.5). `.github/scripts/check-editorconfig.py` checks column count and whitespace instead.

## Documentation

The docs site (preset `docs`, `.github/workflows/docs.yml`). The Python tools are pinned by hash in `.github/docs-requirements.txt`; CI uses exactly these versions.

| Tool | Supported | Verified | Lower bound because |
| --- | --- | --- | --- |
| Doxygen | 1.9.8 or newer | 1.9.8 | the Ubuntu 24.04 package that CI uses; `libmaclook/cmake/libmaclook-api-docs.cmake` requires it |
| gcovr | pinned version | CI | reads the coverage data with the `gcov` of the compiler that wrote it (`gcov-13`) |
| MkDocs Material | pinned version | CI | builds the site from `mkdocs.yml`, with the hook `.github/scripts/mkdocs_links.py` |

## Platforms

| Platform | Status |
| --- | --- |
| Linux (Ubuntu 24.04) | verified in CI |
| Windows (Windows Server 2022) | verified in CI |
| macOS (macOS 15, Apple Silicon) | verified in CI |

## Changing a version

Run all checks of the build workflow (presets `ci`, `ci-msvc`, `multi`, `shared`, `asan`, `tidy`, `docs`, `fuzz`, codespell, and the build against an installation), then update this file. For vcpkg, also the recipes in [VCPKG.md](VCPKG.md).
