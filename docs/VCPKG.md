# vcpkg

Der Look bezieht alle Fremdbibliotheken über [vcpkg](https://learn.microsoft.com/vcpkg/) im Manifest-Modus, wie NewGUI. Der Look selbst braucht nur NewGUIs Kern, der ohne Fremdbibliotheken auskommt; seine Tests rendern ihn mit Skia und vergleichen mit Blend2D (Feature `tests`). Das Preset `base` erbt das Preset `vcpkg`, jedes Preset bekommt damit vcpkgs Toolchain; `VCPKG_ROOT` muss überall gesetzt sein, wo der Workspace konfiguriert wird. Die Presets wählen die Features (`VCPKG_MANIFEST_FEATURES`): `tests` zum Testen, keines für den Look, wie er ausgeliefert wird (`package`), und für das Fuzzing (`fuzz`).

## Einrichtung auf einem neuen Rechner

```sh
git clone --filter=blob:none https://github.com/microsoft/vcpkg.git ~/vcpkg
~/vcpkg/bootstrap-vcpkg.sh -disableMetrics
export VCPKG_ROOT=~/vcpkg PATH=~/vcpkg:$PATH
```

Unter Windows entsprechend `bootstrap-vcpkg.bat -disableMetrics`. `~/vcpkg` aktuell halten mit `git -C ~/vcpkg pull && ~/vcpkg/bootstrap-vcpkg.sh -disableMetrics`; die Baseline der Registry hängt nicht von diesem Checkout ab (Regel V2).

`-disableMetrics` schaltet vcpkgs Telemetrie ab, die sonst an ist; in der CI tut das die Umgebungsvariable `VCPKG_DISABLE_METRICS` ([vcpkg privacy](https://learn.microsoft.com/vcpkg/about/privacy)).

## Regeln

**V1. Ein Manifest, im Wurzelverzeichnis des Workspace.** Das Paket `libmaclook` hat kein eigenes. Neben den Abhängigkeiten nennt das Manifest den Workspace: `name`, `version-semver` (die Release-Version, gleich dem `project()` im obersten `CMakeLists.txt`, vom Release-Workflow geprüft), `description`, `homepage` und `license`. *Warum:* Der Workspace verwendet so von jeder Abhängigkeit eine Version. Ein Paket, das für sich gebaut wird, nimmt dasselbe Manifest über `-DVCPKG_MANIFEST_DIR=<Wurzelverzeichnis>` und die Features über `-DVCPKG_MANIFEST_FEATURES=…` (Rezept unten).

**V2. Die Registry wird in `vcpkg-configuration.json` festgeschrieben, nicht mit `builtin-baseline`.** Die Baseline ist NewGUIs (`external/NewGUI/vcpkg-configuration.json`): Der Look baut NewGUI mit, mit dessen Overlay-Ports, also auch mit dessen Versionen. Sie wird mit NewGUI aktualisiert, in einem eigenen Commit. *Warum:* Mit einer `git`-Registry holt vcpkg die Registry selbst, jeder vcpkg-Checkout funktioniert, auch ein flacher. `builtin-baseline` liest dagegen die Historie des Checkouts in `VCPKG_ROOT`; ein flacher Checkout scheitert dann mit „failed to `git show` versions/baseline.json“.

**V3. Pakete kennen nur `find_package` und Exportnamen.** Kein vcpkg-spezifischer CMake-Code in einem Paket. *Warum:* vcpkg bleibt eine Entscheidung des Workspace in `CMakePresets.json` und im Manifest; dasselbe Paket baut gegen Pakete der Distribution oder eine Installation. Abhängigkeiten kommen als importierte Ziele mit System-Include-Verzeichnissen, ihre Warnungen erreichen den Build nicht.

**V4. Eine exportierte Bibliothek ruft für jede gelinkte Abhängigkeit in der Paketkonfiguration `find_dependency` auf** (`libmaclook/cmake/libmaclook-config.cmake.in`: NewGUI). Wer die Installation benutzt, braucht die Abhängigkeit selbst: aus seinem eigenen vcpkg oder über `CMAKE_PREFIX_PATH`.

**V5. `VCPKG_ROOT` kommt aus der Umgebung, nie aus `CMakePresets.json`.** Shell und CI exportieren es; eine IDE, die die Umgebung der Shell nicht erbt, bekommt es aus einem User-Preset (Rezept unten). *Warum:* Der Pfad ist auf jedem Rechner ein anderer. Ohne ihn bricht das Konfigurieren mit „Could not find toolchain file: /scripts/buildsystems/vcpkg.cmake“ ab.

**V6. Die Overlay-Ports sind NewGUIs** (`external/NewGUI/vcpkg-ports/`, eingetragen in `vcpkg-configuration.json`). Der Look hat keine eigenen. *Warum:* Ein Overlay-Port hat Vorrang vor der Registry; NewGUIs Bibliotheken müssen mit den Ports gebaut werden, mit denen NewGUI sie prüft.

**V7. Die CI hält vcpkgs Caches zwischen den Läufen:** den Binärcache (`VCPKG_BINARY_SOURCES`) je Compiler und Feature-Satz (`.github/actions/setup-vcpkg` und `save-vcpkg`). *Warum:* Ein Lauf mit Cache stellt jede Abhängigkeit wieder her, statt sie zu bauen; Skia allein braucht sonst 10 bis 20 Minuten.

## Was sich im Workspace ändert

- **Vorübergehende Dateien** bleiben unter `build/`: Jedes Preset installiert seine Abhängigkeiten nach `build/<Preset>/vcpkg_installed/`. vcpkgs eigene Arbeitsverzeichnisse liegen in `VCPKG_ROOT`, seine Caches in `~/.cache/vcpkg/`. `/vcpkg_installed/` ist ignoriert, falls jemand `vcpkg install` von Hand im Wurzelverzeichnis aufruft.
- **Presets teilen sich die Binärpakete:** Ein weiteres Preset stellt die Abhängigkeiten aus dem Binärcache wieder her, statt sie erneut zu bauen.
- **Multi-Config** linkt in Debug die Debug-Bibliotheken und in Release die Release-Bibliotheken.
- **Sanitizer** erreichen die Abhängigkeiten nicht: vcpkg baut sie mit den Flags seines Triplets, nicht mit denen des Presets `asan`. NewGUI dagegen baut der Workspace mit, mit den Flags des Presets.
- **Bestand:** Die direkten Abhängigkeiten stehen in `vcpkg.json`, ihre Versionen folgen aus der Baseline. vcpkg schreibt für jeden installierten Port, auch für transitive, eine SPDX-Datei und das Copyright: `build/<Preset>/vcpkg_installed/<Triplet>/share/<Port>/vcpkg.spdx.json`.

## SBOM und Schwachstellen-Scan

`.github/scripts/vcpkg-sbom.py` fasst vcpkgs SPDX-Dateien zu einem SPDX-2.3-Dokument zusammen: Der Look (Version aus dem obersten `CMakeLists.txt`) hängt von NewGUI ab (dem Commit des Submoduls) und von jedem vcpkg-Port, den er ausliefert. vcpkgs Hilfsports (`vcpkg-cmake` …) und reine Host-Werkzeuge fehlen darin, ebenso das Feature `tests`: Das Manifest wird ohne Features installiert. Heute liefert der Look keinen Port aus. Die SBOM ist deterministisch, derselbe Commit ergibt dieselben Bytes.

`.github/scripts/osv-scan.py` fragt die Datenbank [OSV](https://osv.dev/) nach der Upstream-Quelle jedes Ports (Git-Repository und Tag oder Commit, wie vcpkg sie festhält) und schlägt bei einer bekannten Schwachstelle fehl. Der Build-Workflow führt beides bei jedem PR, auf `main` und wöchentlich aus (Job „Dependency vulnerability scan“, außerhalb des Pflicht-Checks: Eine neue Meldung darf keine unabhängigen PRs blockieren); jedes Release bekommt die SBOM als Asset.

Eine Ausnahme kommt nur für eine Schwachstelle, die sich noch nicht beheben lässt und hier nachweislich nicht ausnutzbar ist, mit Begründung und Ablaufdatum in `osv-scanner.toml`; das Gate selbst wird nie entfernt.

```sh
vcpkg install --triplet x64-linux --x-install-root=build/sbom/vcpkg_installed
python3 .github/scripts/vcpkg-sbom.py build/sbom/vcpkg_installed/x64-linux build/sbom/newgui-macos-liquid-glass.spdx.json
python3 .github/scripts/osv-scan.py build/sbom/newgui-macos-liquid-glass.spdx.json
```

## Rezepte

**Eine Abhängigkeit hinzufügen:** den Port in `vcpkg.json` eintragen, für eine Abhängigkeit nur der Tests im Feature `tests`. Dann im Paket:

```cmake
if(NOT TARGET fmt::fmt)
	find_package(fmt CONFIG REQUIRED)
endif()
target_link_libraries(libmaclook PRIVATE fmt::fmt)
```

und in `libmaclook/cmake/libmaclook-config.cmake.in` das passende `find_dependency` (Regel V4).

**Die Baseline aktualisieren:** mit NewGUI (Regel V2), auf dessen Baseline:

```sh
jq -r '."default-registry".baseline' external/NewGUI/vcpkg-configuration.json
```

**Das Paket für sich bauen, gegen ein installiertes NewGUI, dann seine Funktionstests gegen die Installation:**

```sh
TC=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake
ARGS="-G Ninja --toolchain $TC -DVCPKG_MANIFEST_DIR=$PWD -DVCPKG_MANIFEST_FEATURES=tests"
cmake -S external/NewGUI/libngui -B build/libngui $ARGS -DLIBNGUI_BUILD_TESTS=OFF \
	-DLIBNGUI_BUILD_TESTKIT=ON -DLIBNGUI_WITH_SKIA=ON -DLIBNGUI_WITH_BLEND2D=ON
cmake --build build/libngui && cmake --install build/libngui --prefix /opt/ngui
cmake -S libmaclook -B build/libmaclook $ARGS -DCMAKE_PREFIX_PATH=/opt/ngui
cmake --build build/libmaclook && ctest --test-dir build/libmaclook
cmake --install build/libmaclook --prefix /opt/ngui
cmake -S libmaclook/tests -B build/libmaclook-tests $ARGS -DCMAKE_PREFIX_PATH=/opt/ngui
cmake --build build/libmaclook-tests && ctest --test-dir build/libmaclook-tests
```

Der Job `standalone` des Build-Workflows tut genau das.

**`VCPKG_ROOT` für eine IDE** (`CMakeUserPresets.json`, nicht eingecheckt):

```json
{
  "version": 6,
  "configurePresets": [
    { "name": "dev-local", "inherits": "dev",
      "environment": { "VCPKG_ROOT": "/home/me/vcpkg" } }
  ]
}
```

## Verweise

- [vcpkg: CMake integration](https://learn.microsoft.com/vcpkg/users/buildsystems/cmake-integration)
- [vcpkg: manifest mode](https://learn.microsoft.com/vcpkg/concepts/manifest-mode)
- [vcpkg.json reference](https://learn.microsoft.com/vcpkg/reference/vcpkg-json)
- [vcpkg: privacy](https://learn.microsoft.com/vcpkg/about/privacy)
