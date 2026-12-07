# Werkzeuge

Die unterstützten Versionen der Werkzeuge. *Unterstützt* heißt: Der Workspace konfiguriert, baut, testet und besteht jede Prüfung mit dieser Version. Die Spalte *Geprüft* nennt, wo das nachgewiesen ist: in der CI (`.github/workflows/build.yml`) oder lokal unter Ubuntu 24.04.5 LTS im Dezember 2026. Für den Code gelten NewGUIs Festlegungen zu Sprache und Compilern ([`CONVENTIONS.md`](https://github.com/dirkjink/NewGUI/blob/main/CONVENTIONS.md), Abschnitt 1); die Untergrenzen hier sind die von NewGUI, das der Look mitbaut.

## Build-Werkzeuge

| Werkzeug | Unterstützt | Geprüft | Untergrenze, weil |
| --- | --- | --- | --- |
| CMake | 3.28 oder neuer (Policies bis 4.4) | 4.5.1 lokal; die CMake-Version der Runner in der CI | `cmake_minimum_required(VERSION 3.28...4.4)`, Dateimengen (`FILE_SET`), `block()` und `add_subdirectory(... SYSTEM)` |
| CMake für das Preset `tidy` | 3.30 oder neuer | die CMake-Version der Runner | Vor 3.30 schreibt `GenerateExportHeader` `#if 0` ohne `NOLINT`, was clang-tidy meldet |
| Schema der CMake-Presets | 6 | 6 | Workflow-Presets (`cmake --workflow`) |
| Ninja | 1.11 oder neuer | 1.11.1 | Generator aller Presets |
| vcpkg | die Version der Baseline | Registry-Commit `277978a` (2026-11-22), dieselbe wie NewGUI | siehe [VCPKG.md](VCPKG.md) |

Die Presets schalten CMakes Suche nach C++-Modulen ab (`CMAKE_CXX_SCAN_FOR_MODULES=OFF`): Weder der Look noch NewGUI verwenden Module, und Clang bräuchte dafür sonst `clang-scan-deps`.

## Compiler

| Compiler | Unterstützt | Geprüft | Hinweise |
| --- | --- | --- | --- |
| GCC | 13, 14 | CI (Jobs `Linux (gcc-13)`, `Linux (gcc-14)`), lokal 13.3.0 | |
| Clang | 19, 20 | CI (Jobs `Linux (clang-19)`, `Linux (clang-20)`), lokal 20.1.2 | NewGUI verlangt Clang 19: 17 und 18 haben mit der GNU-Standardbibliothek kein `std::expected` |
| MSVC | 2022 (17.x) | CI (Job `Windows (msvc-2022)`, Preset `ci-msvc`) | eigenes Preset mit `/W4` statt der GCC/Clang-Flags |
| Apple Clang | Xcode 16 oder neuer | CI (Job `macOS (apple-clang)`) | |

## Werkzeuge der Codequalität

| Werkzeug | Unterstützt | Geprüft | Untergrenze, weil |
| --- | --- | --- | --- |
| clang-tidy | 20 | 20.1.2, CI (Preset `tidy`) und lokal | Die Version, mit der der Look befundfrei ist; die Konfiguration ist NewGUIs (`.clang-tidy`) |
| codespell | 2.3 oder neuer | 2.4.3 | 2.2.6 kennt den Kommentar `codespell:ignore` nicht |
| libFuzzer (Preset `fuzz`) | Clang 20 | 20.1.2 (Ubuntu: `libclang-rt-20-dev`) | Die Version des Fuzz-Workflows; GCC hat kein libFuzzer, seine Testläufe spielen stattdessen die Korpora ab |

Formatiert wird nicht mit clang-format: Wie in NewGUI kann es die tabellarischen Klassendeklarationen von Haikus Stil nicht erzeugen (NewGUIs `CONVENTIONS.md`, Abschnitt 4.5). `.github/scripts/check-editorconfig.py` prüft stattdessen Spaltenzahl und Leerraum.

## Dokumentation

Die Doku-Site (Preset `docs`, `.github/workflows/docs.yml`). Die Python-Werkzeuge sind per Hash in `.github/docs-requirements.txt` festgeschrieben; die CI verwendet genau diese Versionen.

| Werkzeug | Unterstützt | Geprüft | Untergrenze, weil |
| --- | --- | --- | --- |
| Doxygen | 1.9.8 oder neuer | 1.9.8 | das Paket von Ubuntu 24.04, das die CI verwendet; `libmaclook/cmake/libmaclook-api-docs.cmake` verlangt es |
| gcovr | festgeschriebene Version | CI | liest die Coverage-Daten mit dem `gcov` des Compilers, der sie geschrieben hat (`gcov-13`) |
| MkDocs Material | festgeschriebene Version | CI | baut die Site aus `mkdocs.yml`, mit dem Hook `.github/scripts/mkdocs_links.py` |

## Plattformen

| Plattform | Status |
| --- | --- |
| Linux (Ubuntu 24.04) | in der CI geprüft |
| Windows (Windows Server 2022) | in der CI geprüft |
| macOS (macOS 15, Apple Silicon) | in der CI geprüft |

## Eine Version ändern

Alle Prüfungen des Build-Workflows durchlaufen lassen (Presets `ci`, `ci-msvc`, `multi`, `shared`, `asan`, `tidy`, `docs`, `fuzz`, codespell und den Build gegen eine Installation), dann diese Datei anpassen. Für vcpkg zusätzlich die Rezepte in [VCPKG.md](VCPKG.md).
