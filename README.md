# macOS-Look (Liquid Glass) für NewGUI

[![Build](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/build.yml)
[![Docs](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/docs.yml/badge.svg?branch=main)](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/docs.yml)
[![Fuzz](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/fuzz.yml/badge.svg)](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/fuzz.yml)

Ein Look für [NewGUI](https://github.com/dirkjink/NewGUI), das plattformübergreifende UI-Toolkit
nach dem Vorbild von Haikus Interface Kit: Er zeichnet die Controls wie macOS 26 (Liquid Glass).
Die Maße und Farben, denen er folgt, stehen in [docs/mac-look-masse.md](docs/mac-look-masse.md),
gemessen an nativen AppKit-Controls ([tools/mac-reference](tools/mac-reference/README.md)).

Der Look hat die Id `mac`. In macOS-Gestalt zeichnet er bisher:

- **Push-Button:** Fläche je Zustand, keine Randlinie, Fokusring; der Default-Button in der
  Akzentfarbe mit weißer Beschriftung.
- **Checkbox und Radio-Button:** Kästchen und Kreis ohne Randlinie, an in der Akzentfarbe mit
  weißem Häkchen, Strich oder Punkt.
- **Popup-Button** (`BMenuField`): Fläche wie der Button, mit Doppelpfeil; der Pull-down-Button
  (`BButton` mit Menü) mit einem Winkel nach unten.
- **Slider und Fortschrittsbalken:** Kapseln, gefüllt in der Akzentfarbe, der Slider-Knopf weiß
  mit Schatten, Teilstriche als Punkte.
- **Textfeld** (`BTextControl`): gerundeter Ring um die Dokumentfarbe, Fokusring in der
  Akzentfarbe.
- **Scrollbalken:** über dem Inhalt, nur beim Scrollen sichtbar und ausblendend (macOS'
  Voreinstellung); im Legacy-Stil ohne Pfeile, mit schmalem Schlitz.
- **Switch und Stepper:** der neue `BSwitch` als Kapsel mit weißem Knopf; die Buttons eines Spinners
  als Stepper übereinander.
- **Menüs:** runde Ecken, gewählte Zeile gerundet in der Akzentfarbe.
- **Listen:** gewählte Zeile mit Fokus in der Akzentfarbe, ohne Fokus grau; in Listen eingerückt und
  gerundet, in Gliederungen und Listen mit Spalten über die ganze Zeile; Chevrons statt Dreiecken;
  Zeilen 24 pt hoch; Spaltenköpfe als schlichte Leiste mit kurzen Trennlinien und Chevron zur Sortierung.
- **Gruppenbox und Trennlinie** (`BBox`, `BSeparatorView`): die Box als gefüllte Fläche ohne
  Rand, die Überschrift darüber, die Controls auf der Fläche; die Trennlinie 1 pt in der Randfarbe
  der Controls.
- **Tab-Ansicht** (`BTabView`): die Tabs als Segmented Control, mittig auf der Oberkante der
  Fläche, das gewählte Segment in der Akzentfarbe mit weißer Beschriftung.
- **Maße:** Buttons, Popup-Buttons, Textfelder, Tabs, Checkboxen, Slider-Knopf und Switch so groß
  wie bei macOS (mit der Schrift skaliert).
- **Fensterrahmen**, wenn NewGUI ihn zeichnet (`BWindowFrames::Look`): Titelleiste mit den drei
  Buttons links, die ihre Symbole unter der Maus zeigen, Titel daneben, feine Außenlinie, runde
  Ecken oben und unten, Schatten, durch den Klicks an das Fenster darunter gehen.
- **Systemfarben** (`maclook::MacPalette()`): Ist er der Look der Anwendung, gelten die Farben von
  macOS, hell und dunkel, mit der Akzentfarbe des Systems.

Alles andere zeichnet er noch wie NewGUIs flacher Look (`ngui::CreateFlatLook()`); die Controls
bekommen nacheinander ihre macOS-Gestalt.

| Teil | Inhalt |
|---|---|
| `include/maclook/MacLook.h` | `maclook::CreateMacLook()`, `maclook::RegisterMacLook()` und `maclook::MacPalette()` |
| `src/` | der Look (`MacControlLook`) als statische Bibliothek `maclook::look` und als Look-Plugin `ngui-look-mac` |
| `tests/` | GoogleTest mit NewGUIs Test-Kit, mit Skia gerendert und gegen die Referenzbilder geprüft, die Fuzz-Ziele ([tests/README.md](tests/README.md)) |
| `external/NewGUI` | das Toolkit, als git-Submodule (der Look braucht nur seinen Kern, die Tests dazu Skia) |
| `mac-reference/` | die Referenzbilder und Messwerte der nativen Controls, aus denen die Maßtabelle stammt |
| `tools/mac-reference` | die Programme, die sie unter macOS erzeugen, und ihre Auswertung |
| `tools/hey`, `tools/replay`, `tools/mime` | Kopien von NewGUIs Werkzeugen, nicht Teil des Builds (die Originale liegen in `external/NewGUI/tools`) |

## Benutzen

Als Bibliothek, in einer Anwendung, die NewGUI mit `add_subdirectory()` einbindet:

```cmake
add_subdirectory(external/NewGUI-macOS-Liquid-Glass)
target_link_libraries(app PRIVATE maclook::look)
```

```cpp
#include <maclook/MacLook.h>

maclook::RegisterMacLook(ngui::LookRegistry::Default());
ngui::LookRegistry::Default().SetCurrent(maclook::kMacLookId);
```

Als Plugin: `ngui::LookRegistry::Default().LoadPlugin("ngui-look-mac.so")` (unter Windows
`.dll`). Das Plugin muss mit demselben Compiler und derselben NewGUI-Version gebaut sein wie die
Anwendung, sonst lehnt NewGUI es ab (`ngui::LookPluginBuildKey()`).

## Bauen

CMake 3.27+, Ninja, GCC 13+, Clang 19+ oder MSVC 2022,
[vcpkg](https://github.com/microsoft/vcpkg) mit `VCPKG_ROOT`:

```sh
git submodule update --init
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

`cmake --workflow --preset ci` baut und testet in einem Schritt, mit Warnungen als Fehler. Das
Preset `asan` baut mit AddressSanitizer und UBSan (`cmake --preset asan`,
`cmake --build --preset asan`, `ctest --preset asan`), das Preset `fuzz` die Fuzz-Ziele mit
libFuzzer (Clang, [tests/README.md](tests/README.md)). Das Preset `package` baut den Look, wie
er ausgeliefert wird (Release, ohne Tests); das Plugin liegt dann in
`build/package/src/ngui-look-mac.so`.

**CI:** Der Workflow `Build` baut und testet jede Änderung unter Linux mit GCC 13 und 14 und
Clang 19 und 20, unter Windows mit MSVC 2022 und unter macOS mit Apple Clang (Preset `ci`), dazu
mit den Sanitizern, und prüft, dass zwei Builds an verschiedenen Pfaden byte-gleich sind. Er
erzeugt eine SBOM von allem, was ausgeliefert wird, und prüft sie gegen [OSV](https://osv.dev/)
(Ausnahmen begründet in `osv-scanner.toml`). Der Workflow `Fuzz` fuzzt jede Nacht. Mehr in
[SECURITY.md](SECURITY.md).

**Doku-Site:** Der Workflow `Docs` baut sie mit `cmake --workflow --preset docs` (Coverage,
Testlauf mit JUnit-Ausgabe, Code-Referenz) aus jedem Commit: die Projektdokumente, die
Maßtabelle, den Test-Nachweis (jeder Test mit Ergebnis und Begründung, siehe
[tests/README.md](tests/README.md)), den Coverage-Bericht mit Badge und die Code-Referenz
(Doxygen). Solange das Repository privat ist, liegt sie als Artefakt `github-pages` am Lauf.

## Privates Repository

Das Repository ist privat. Einiges, was ein öffentliches Repository hat, gibt GitHub einem
privaten ohne bezahlten Plan nicht; die Workflows dafür sind angelegt und prüfen, ob das
Repository öffentlich ist (`github.event.repository.private`). Sie laufen ohne Änderung, sobald
es das ist:

| Was | Solange das Repository privat ist |
|---|---|
| Branch-Protection auf `main` (Pflicht-Check `Build`, kein Force-Push, kein Löschen, aufgelöste Review-Konversationen) | nicht einstellbar (GitHub Pro nötig) |
| Auto-Merge (`gh pr merge --auto`) | nicht einstellbar; Branches werden nach dem Merge gelöscht |
| CodeQL (`codeql.yml`) | übersprungen: Code Scanning braucht in privaten Repositories GitHub Advanced Security |
| OpenSSF Scorecard (`scorecard.yml`) | übersprungen: bewertet und veröffentlicht öffentliche Repositories |
| GitHub Pages (`docs.yml`, Job `Deploy`) | übersprungen; die Site liegt als Artefakt am Lauf, das Coverage-Badge darin |
| SLSA-Provenance (`release.yml`, Job `Provenance`) | bricht ab: Der SLSA-Generator schreibt den Namen eines privaten Repositorys nur mit `private-repository: true` in das öffentliche Transparenz-Log (Rekor) |

Wird das Repository öffentlich, sind auch die Referenzbilder in `mac-reference/` öffentlich.

## Release

1. **Versions-Commit** (per PR): die Version in `CMakeLists.txt` (`project(... VERSION x.y.z)`)
   und in `vcpkg.json` (`version-semver`) setzen. Der Release-Workflow bricht ab, wenn beide nicht
   zur Version des Tags passen (ein Pre-Release-Tag `vX.Y.Z-rc.N` gibt `X.Y.Z` frei).
2. **Release** auf GitHub mit dem Tag `vX.Y.Z` auf dem gemergten Commit in `main`
   veröffentlichen. Der Workflow `release.yml` baut aus dem Tag und hängt an das Release:
   - `newgui-macos-liquid-glass-X.Y.Z.tar.gz`: die Quellen mit NewGUI,
   - `newgui-macos-liquid-glass-X.Y.Z-linux-x86_64.tar.gz`: das Plugin `ngui-look-mac.so`
     (Preset `package`, GCC 13) mit den Lizenzen von allem, was darin steckt,
   - `newgui-macos-liquid-glass-X.Y.Z.spdx.json`: die SBOM,
   - `newgui-macos-liquid-glass-X.Y.Z.intoto.jsonl`: die mit Sigstore signierte SLSA-Provenance
     (siehe „Privates Repository“).
3. **Reproduzierbarkeit:** Alle Zeitstempel kommen aus dem getaggten Commit
   (`SOURCE_DATE_EPOCH`), ein von Hand gepflegter Zeitstempel ist nicht nötig. Das Plugin wird
   zweimal an verschiedenen Pfaden gebaut und verglichen, bevor es gepackt wird. Jede Kopie lässt
   sich nachbauen und gegen das Release-Asset prüfen (aus einem Checkout des Tags mit Submodul,
   mit GCC 13):

   ```sh
   .github/scripts/release-assets.sh X.Y.Z /tmp/assets && sha256sum /tmp/assets/*
   gh release download vX.Y.Z --pattern '*.tar.gz' --dir /tmp/release && sha256sum /tmp/release/*
   ```

4. **Herkunft prüfen** mit [slsa-verifier](https://github.com/slsa-framework/slsa-verifier):

   ```sh
   slsa-verifier verify-artifact newgui-macos-liquid-glass-X.Y.Z-linux-x86_64.tar.gz \
   	--provenance-path newgui-macos-liquid-glass-X.Y.Z.intoto.jsonl \
   	--source-uri github.com/dirkjink/NewGUI-macOS-Liquid-Glass --source-tag vX.Y.Z
   ```

## Lizenz

MIT, wie NewGUI ([LICENSE](LICENSE)).
