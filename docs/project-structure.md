# Projektstruktur auf einen Blick

Ein CMake-Workspace im Layout von P1204R0 (Canonical Project Structure), aufgesetzt nach der Vorlage
[cmake-canonical](https://github.com/dirkjink/cmake-canonical) wie NewGUI. Er hat ein Paket, den Look
`libmaclook`, und bringt NewGUI als Submodul mit. Diese Seite ist die Kurzfassung. Die Gründe und Nachweise
hinter jeder Regel stehen im
[CMake-Strukturleitfaden der Vorlage](https://github.com/dirkjink/cmake-canonical/blob/main/docs/cmake-project-structure-p1204r0-guide.md).
Für den Code gelten NewGUIs Regeln
([`CONVENTIONS.md`](https://github.com/dirkjink/NewGUI/blob/main/CONVENTIONS.md)).

## Aufbau

```
NewGUI-macOS-Liquid-Glass/
├── CMakeLists.txt              # setzt libmaclook mit NewGUIs Paket libngui zusammen, sonst nichts
├── CMakePresets.json           # die ganze Build-Politik: Warnungen, -Werror, statisch/gemeinsam, Sanitizer
├── vcpkg.json                  # die Abhängigkeiten (nur die Tests haben welche: Skia, Blend2D, GoogleTest)
├── vcpkg-configuration.json    # die Baseline der Registry, NewGUIs; NewGUIs Overlay-Ports
├── libmaclook/                 # das Bibliothekspaket
│   ├── CMakeLists.txt          # nennt jede Quelle und jeden Header
│   ├── cmake/                  # Compiler-Optionen, Code-Referenz, Paketkonfiguration
│   ├── docs/libmaclook.dox     # die Startseite der Code-Referenz
│   ├── libmaclook/             # Quellen und Header nebeneinander = Include-Präfix
│   │   ├── MacLook.hpp         # #include <libmaclook/MacLook.hpp>, die öffentliche Schnittstelle
│   │   ├── Version.hpp.in      # wird zu <libmaclook/Version.hpp>
│   │   ├── MacControlLook.cpp
│   │   ├── MacControlLook.fuzz.cpp  # Fuzz-Ziel neben dem Code
│   │   ├── MacLookPlugin.cpp   # nur im Look-Plugin
│   │   └── private/            # interne Header, nie installiert
│   ├── fuzz/                   # Gerüst der Fuzz-Ziele und ihre Korpora
│   └── tests/                  # Funktionstests, ein eigenes Projekt
│       ├── look/               # der Look gegen die Referenzbilder und Snapshots
│       ├── blend2d/            # der Look auf beiden Backends
│       ├── support/            # Hilfen der Tests (Referenzbilder lesen und vergleichen)
│       ├── snapshots/          # die Referenzen der Snapshots
│       └── embedding/          # CMake-Projekte: Einbindung neben dem NewGUI einer Anwendung
├── external/NewGUI/            # git-Submodul: das Toolkit
├── mac-reference/              # Referenzbilder und Messwerte der nativen macOS-Controls
├── tools/                      # Programme, die sie unter macOS erzeugen; nicht Teil des Builds
├── docs/                       # die Doku-Site (mkdocs.yml)
└── build/<Preset>/             # alles, was ein Build erzeugt; ignoriert
```

## Die Regeln in Kürze

- **Das Paket ist die Einheit.** `libmaclook` hat ein eigenes `project()` und konfiguriert, baut, testet und
  installiert für sich, auch gegen ein installiertes NewGUI (Job „Standalone“ im Build-Workflow).
- **Includes immer mit dem Paketpräfix**, auch im Paket: `#include <libmaclook/private/MacColors.hpp>`.
- **Dateimengen bestimmen die Sichtbarkeit:**
  - `FILE_SET HEADERS` enthält nur `MacLook.hpp`;
  - `generated` enthält `Version.hpp` und den Export-Header `export.hpp`;
  - `private` enthält die Klassen des Looks (`MacControlLook`, `MacWindowDecorator`) und wird nie
    installiert.

  Was nicht installiert wird, ist keine API.
- **Namen:**

  | Was | Name |
  | --- | --- |
  | Ziel | `libmaclook` |
  | Datei | `libmaclook.a` |
  | Export und Alias | `maclook::maclook` |
  | Makros | `LIBMACLOOK_*` (Export: `LIBMACLOOK_EXPORT`) |
  | Namensraum | `maclook` |
  | Look-Plugin: Ziel und Alias | `libmaclook_plugin`, `maclook::plugin` |
  | Look-Plugin: Datei | `ngui-look-mac-liquid-glass.so` (unter Windows `.dll`) |
  | Look-Plugin: Export-Makro | `LIBMACLOOK_PLUGIN_EXPORT` |

  Das Plugin kompiliert die Quellen des Looks selbst, denn eine gemeinsame `libmaclook` exportiert nur die
  öffentliche Schnittstelle.
- **Export-Makros:** Jede Bibliothek bekommt ein eigenes Makro, das CMake erzeugt (`generate_export_header`):
  - `LIBMACLOOK_EXPORT` steht in `<libmaclook/export.hpp>` und wird installiert.
  - Das Plugin hat `LIBMACLOOK_PLUGIN_EXPORT` in `<libmaclook/private/plugin_export.hpp>`, nicht installiert.
    Mit ihm exportiert es seine drei Funktionen. NewGUIs Makro `NGUI_LOOK_PLUGIN()` bestimmt dabei nur die
    C-Bindung; den von Hand geschriebenen Export `NGUI_LOOK_PLUGIN_EXPORT` ersetzt das Plugin durch sein
    eigenes Makro (`MacLookPlugin.cpp`).
  - Die Klassen hinter der öffentlichen Schnittstelle exportieren nichts (Sichtbarkeit `hidden`).
  - Das statisch gelinkte NewGUI exportiert das Plugin ebenfalls nicht. NewGUI ist selbst mit `hidden`
    übersetzt, und ein statischer Build lässt seine Export-Makros leer (NewGUIs ADR-131). Was das Plugin
    außer seinen drei Funktionen noch exportiert, sind Template-Instanzen der Standardbibliothek: Deren
    Header geben ihnen Sichtbarkeit `default`.
- **Pakete kennen einander nur über Exportnamen:**
  `if(NOT TARGET ngui::ngui) find_package(libngui 0.1 CONFIG REQUIRED)`. Derselbe Code baut dann im Workspace,
  neben dem NewGUI einer Anwendung und gegen eine Installation.
- **Die Build-Politik steht in den Presets, nie im `CMakeLists.txt` des Pakets:** keine Warn-Flags, kein
  `-Werror`, kein `CMAKE_CXX_STANDARD` (stattdessen `target_compile_features`).
- **Tests:**
  - Unit-Tests (`*.test.cpp`) hat der Look keine. Seine Tests sind Funktionstests in `tests/`: Sie benutzen
    nur die öffentliche Schnittstelle und das Plugin und laufen auch gegen die Installation.
  - Eine Gruppe ist ein Testprogramm (`libmaclook-tests.look`, `libmaclook-tests.blend2d`).
  - Die Zeichenmethoden und der Fensterrahmen haben je ein Fuzz-Ziel `*.fuzz.cpp`. Es läuft in jedem Testlauf
    als Regressionstest über seinen Korpus und nachts mit libFuzzer.
  - Jeder Test beginnt mit einem Begründungsblock (*Was wird getestet*, *Woran wird Erfolg gemessen*,
    *Warum ist es wichtig*). Daraus entsteht der Test-Nachweis der Doku-Site.
- **Abhängigkeiten** kommen aus vcpkg (Manifest im Wurzelverzeichnis, [VCPKG.md](VCPKG.md)) und erreichen das
  Paket nur über `find_package`.
- **Das Submodul** `external/NewGUI` bindet nur das Wurzelverzeichnis ein, und zwar ohne Warnungen und
  clang-tidy, mit seinen Headern als System-Headern. Geprüft wird NewGUI von seiner eigenen CI. In ihm wird
  nichts geändert; was der Look von NewGUI braucht, kommt als PR in NewGUI.

## Abweichungen von der Vorlage

- **Das Submodul steht auf einem Commit von NewGUIs `main`, nicht auf einem Release-Tag.** Der Look wird mit
  NewGUI zusammen entwickelt und folgt dessen Stand: Dependabot schlägt jeden neuen Commit als PR vor, und der
  Look wird dagegen gebaut und getestet. NewGUI ist trotzdem ein Submodul und kein Paket hier: Es ist ein
  eigenes Repository mit eigener CI.
- **Kein Programmpaket, kein `third_party/`.**
- **Die Fuzz-Ziele findet CMake per `file(GLOB … CONFIGURE_DEPENDS)`**, wie in NewGUI. Quellen und Header
  stehen einzeln im `CMakeLists.txt`.
- **Kein clang-format:** Haikus tabellarische Klassendeklarationen kann es nicht erzeugen (NewGUIs
  `CONVENTIONS.md`, Abschnitt 4.5). `.github/scripts/check-editorconfig.py` prüft Spalten und Leerraum.

## Presets

| Preset | Wofür |
| --- | --- |
| `dev` | die tägliche Arbeit, clangd (`.clangd` zeigt hierher) |
| `ci` | Release, Warnungen als Fehler, als Workflow: `cmake --workflow --preset ci` |
| `ci-msvc` | dasselbe mit MSVC |
| `shared` | gemeinsame Bibliotheken: Exporte und RPATH |
| `multi` | Debug und Release in einem Baum |
| `tidy` | clang-tidy auf jeder Datei (CMake 3.30+) |
| `asan` | AddressSanitizer und UndefinedBehaviorSanitizer |
| `docs` | Coverage, Testbericht und Code-Referenz für die Doku-Site |
| `fuzz` | die Fuzz-Ziele mit libFuzzer (Clang) |
| `package` | der Look, wie er ausgeliefert wird (Release, ohne Tests); reproduzierbar |

```sh
git submodule update --init
export VCPKG_ROOT=~/vcpkg
cmake --workflow --preset ci
cmake --preset tidy && cmake --build --preset tidy
```

Die unterstützten Versionen der Werkzeuge stehen in [TOOLSET.md](TOOLSET.md).

## Code hinzufügen

- **Eine Quelle oder ein Header:** in `libmaclook/CMakeLists.txt` eintragen, kein `file(GLOB)`. Eine Quelle
  des Looks kommt in `libmaclook_sources`, damit auch das Plugin sie kompiliert. Ein interner Header kommt
  nach `private/` in die Dateimenge `private`.
- **Ein Test:** in die passende Gruppe unter `libmaclook/tests/` und in deren Liste in
  `libmaclook/tests/CMakeLists.txt`, mit Begründungsblock ([libmaclook/tests/README.md](../libmaclook/tests/README.md)).
- **Ein Fuzz-Ziel:** `<Name>.fuzz.cpp` neben den Code, mit `MACLOOK_FUZZ_TARGET(Name)`. Der Korpus kommt nach
  `libmaclook/fuzz/corpus/libmaclook.<Name>.fuzz/`.
- **Ein Unterverzeichnis:** Seine Quellen stehen im `CMakeLists.txt` des Pakets. Es eröffnet einen
  verschachtelten Namensraum nur, wenn es ein öffentlicher Teil der API ist, und nur eine Ebene tief.
