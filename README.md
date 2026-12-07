# macOS-Look (Liquid Glass) für NewGUI

[![Build](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/build.yml)
[![Docs](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/docs.yml/badge.svg?branch=main)](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/docs.yml)
[![Fuzz](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/fuzz.yml/badge.svg)](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/fuzz.yml)
[![CodeQL](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/actions/workflows/codeql.yml)
[![Coverage](https://dirkjink.github.io/NewGUI-macOS-Liquid-Glass/coverage/badge.svg)](https://dirkjink.github.io/NewGUI-macOS-Liquid-Glass/coverage/)
[![OpenSSF Scorecard](https://api.scorecard.dev/projects/github.com/dirkjink/NewGUI-macOS-Liquid-Glass/badge)](https://scorecard.dev/viewer/?uri=github.com/dirkjink/NewGUI-macOS-Liquid-Glass)

Ein Look für [NewGUI](https://github.com/dirkjink/NewGUI), das plattformübergreifende UI-Toolkit
nach dem Vorbild von Haikus Interface Kit: Er zeichnet die Controls wie macOS 26 (Liquid Glass).
Die Maße und Farben, denen er folgt, stehen in [docs/mac-look-masse.md](docs/mac-look-masse.md),
gemessen an nativen AppKit-Controls ([tools/mac-reference](tools/mac-reference/README.md)).

Der Look hat die Id `mac-liquid-glass`. Sie nennt Apples Designgeneration, nicht eine macOS-Version: Kleine
Änderungen späterer macOS-Versionen werden in diesem Look nachgemessen (`LookInfo::version` steigt). Ein neues
Design von Apple wird ein eigener Look in einem eigenen Repository; dann wird auch geprüft, was alter und neuer Look
teilen können. In macOS-Gestalt zeichnet er bisher:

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
  Ecken oben und unten, Schatten, durch den Klicks an das Fenster darunter gehen. Auch um die
  Controls eines anderen Looks: `BApplication::SetWindowFrames(BWindowFrames::Look,
  "mac-liquid-glass")` oder `NGUI_WINDOW_FRAMES=look:mac-liquid-glass`.
- **Systemfarben** (`maclook::MacPalette()`): Ist er der Look der Anwendung, gelten die Farben von
  macOS, hell und dunkel, mit der Akzentfarbe des Systems: bei macOS' Blau die gemessenen Farben,
  bei den übrigen Akzentfarben von macOS die Töne, die macOS daraus für Auswahl, Fokusring und
  Textauswahl ableitet (gemessen an macOS 26.7.3). Soll er unter Linux und Windows macOS' Blau
  behalten statt der Farbe des Desktops: `BApplication::SetAccentColor(BAccentColor::Look)` oder
  `NGUI_ACCENT_COLOR=look`. Eine eigene Akzentfarbe der Anwendung, auch zur Laufzeit:
  `BApplication::SetAccentColor(farbe)` oder `NGUI_ACCENT_COLOR=#rrggbb`; ist es eine von macOS
  (etwa `#62BA46`), gelten auch deren Töne für Auswahl, Fokusring und Textauswahl.

Alles andere zeichnet er noch wie NewGUIs flacher Look (`ngui::CreateFlatLook()`); die Controls
bekommen nacheinander ihre macOS-Gestalt.

Das Repository ist ein Workspace nach dem kanonischen Projektlayout
[P1204R0](https://wg21.link/P1204R0), aufgesetzt nach der Vorlage
[cmake-canonical](https://github.com/dirkjink/cmake-canonical) wie NewGUI: Das oberste
`CMakeLists.txt` setzt das Paket `libmaclook` mit NewGUI zusammen; das Paket baut auch für sich,
gegen ein installiertes NewGUI.

| Teil | Inhalt |
|---|---|
| `libmaclook/` | das Bibliothekspaket: der Look als Bibliothek `maclook::maclook` und als Look-Plugin `ngui-look-mac-liquid-glass` (`maclook::plugin`) |
| `libmaclook/libmaclook/MacLook.hpp` | die öffentliche Schnittstelle: `maclook::CreateMacLook()`, `maclook::RegisterMacLook()` und `maclook::MacPalette()` |
| `libmaclook/libmaclook/` | die Quellen des Looks (`MacControlLook`, `MacWindowDecorator`, `MacPalette`), die internen Header in `private/` und die Fuzz-Ziele `*.fuzz.cpp` neben dem Code |
| `libmaclook/tests/` | die Funktionstests: GoogleTest mit NewGUIs Test-Kit, mit Skia gerendert und gegen die Referenzbilder geprüft ([libmaclook/tests/README.md](libmaclook/tests/README.md)) |
| `libmaclook/fuzz/` | das Gerüst der Fuzz-Ziele und ihre Korpora |
| `external/NewGUI` | das Toolkit, als git-Submodule (der Look braucht nur seinen Kern, die Tests dazu Skia) |
| `mac-reference/` | die Referenzbilder und Messwerte der nativen Controls, aus denen die Maßtabelle stammt |
| `tools/mac-reference` | die Programme, die sie unter macOS erzeugen, und ihre Auswertung |
| `tools/hey`, `tools/replay`, `tools/mime` | Kopien von NewGUIs Werkzeugen, nicht Teil des Builds (die Originale liegen in `external/NewGUI/ngui_hey`, `external/NewGUI/ngui_replay` und `external/NewGUI/libngui/tools/mime`) |

## Neu gegenüber Haiku

Für diesen Look sind in NewGUI zwei Controls hinzugekommen, die Haiku nicht hat. Sie gehören zu NewGUI, nicht zum
Look; Haikus Looks zeichnen sie ebenfalls.

| Control | Was es ist | NewGUI-Spezifikation |
|---|---|---|
| `BSwitch` | Schalter für an/aus mit Beschriftung daneben, wie macOS' `NSSwitch`; schaltet wie eine Checkbox per Klick, Enter oder Leertaste. Haikus Looks zeichnen ihn als Slider-Balken mit Knopf am Ende. | 18.14 |
| `BColorWell` | Farbfeld wie macOS' `NSColorWell`, in den Stilen Standard, minimal und erweitert; ein Klick öffnet darunter einen Picker mit Haikus `BColorControl`. | 18.19 |

Dazu kamen neue Darstellungen und Fähigkeiten bestehender Controls. Ein Look kann sie nutzen; die Voreinstellung
bleibt wie bei Haiku:

- **Stepper:** die beiden Buttons eines Spinners übereinander als macOS-Stepper (18.14).
- **Scrollbalken über dem Inhalt:** nur beim Scrollen sichtbar, danach ausblendend (18.15).
- **Seitenleiste:** `BListView::SetSidebar()` markiert eine Liste als Source List, mit eigenem Hintergrund, eigener
  Auswahl und eigenen Winkeln (18.17).
- **Listen:** Der Look zeichnet die Zeilen selbst, je nach Art der Liste und mit verbundener Auswahl, dazu
  Zeilenhöhe, Spaltenköpfe als schlichte Leiste und die Lage der Winkel in Gliederungen (18.17).
- **Menüs:** runde Ecken, Schatten, Ränder und Haken der Einträge (18.16), macOS' Glas dahinter (18.20).
- **Fensterrahmen vom Look:** Ampel, runde Ecken, Schatten, durch den Klicks an das Fenster darunter gehen (18.9,
  18.16).
- **Textauswahl in Farbe** statt invertiert; die Beschriftung eines Menüfelds bleibt bei offenem Menü unverändert
  (18.18).
- **Maße:** Controls in macOS' Höhen, Platz für den Fokusring um Buttons, Textfelder und das Kästchen von Checkbox und
  Radio-Button (18.13, 18.14).

Die Nummern verweisen auf NewGUIs Spezifikation (`external/NewGUI/docs/canvas-core-profil-spezifikation.md`).

## Übereinstimmung mit macOS

Die Tests rendern jedes Teil mit Skia in doppelter Auflösung an die Stelle, an der es im Referenzbild von macOS 26 liegt,
und vergleichen Pixel für Pixel: Ein Pixel stimmt, wenn jede Farbkomponente höchstens 6 von 255 abweicht (bei den
Listen 2). Verglichen wird das Teil mit etwas Rand, ohne Beschriftungen (die zeichnet NewGUI, nicht der Look). Die
Referenzbilder rendert das Werkzeug `tools/mac-reference` aus echten AppKit-Controls; wo es das nicht kann (Schatten,
Glas, Fokusring, Ampel), dienen Screenshots vom Desktop. Jeder Test verlangt eine Untergrenze unter dem gemessenen Wert
und schlägt fehl, wenn der Look sie unterschreitet.

### Durchschnitt

Über alle 135 Messungen der Tabelle (68 hell, 67 dunkel) gleicht der Look macOS im Mittel zu **97,40 %** (hell
97,31 %, dunkel 97,50 %). Nach der Zahl der verglichenen Pixel gewichtet sind es 98,77 %, denn große Flächen stimmen
besser als kleine Zeichen. Der Median liegt bei 98,71 %; 57 Messungen erreichen mindestens 99 %, 110 mindestens 95 %.
Am niedrigsten ist der Rand des Menüs über macOS' Glas (78,10 % dunkel).

### Warum nicht 100 %

- **Kantenglättung:** Skia und macOS' Core Graphics verteilen die Deckung an schrägen und runden Kanten verschieden.
  An jeder Kante weichen deshalb ein paar Pixel ab, auch wenn Form und Farbe stimmen.
- **Ecken:** macOS rundet seine Controls mit stetigen Kurven („continuous corners“), NewGUIs Canvas mit Kreisbögen.
  Bei gleichem Radius weichen die Ecken um Bruchteile eines Punktes ab.
- **Glyphen und Bilder:** Häkchen, Pfeile, Winkel und Chevrons sind bei macOS Zeichen der Systemschrift oder Bilder, im
  Look Linienzüge. Ihre Kanten stimmen nie ganz überein, auch wenn Lage, Größe und Stärke stimmen.
- **Unschärfe:** macOS verwischt Schatten weich (gaußsche Unschärfe). Das Core-Profil des Canvas hat keinen
  Unschärfefilter, also setzt der Look Schatten aus abgestuften Ringen zusammen; der Auslauf weicht ab.
- **Glas:** macOS' Material bricht und tönt, was hinter dem Fenster liegt. Das hängt vom Hintergrund ab und lässt sich
  nicht nachzeichnen; der Look legt nur macOS' eigenes Material darunter und tönt es.
- **Farbräume und Messung:** Screenshots vom Desktop tragen die Farben im Profil des Bildschirms (Display P3), die
  Referenzbilder sRGB; die Toleranz von 6 fängt das meiste ab, aber nicht alles.
- **Bewusste Vereinfachungen:** Einzelne Feinheiten zeichnet der Look nicht nach, etwa den dunklen Rand um den Knopf
  des Legacy-Scrollbalkens.

Die Zahlen sagen also, wie viele Pixel praktisch gleich sind, nicht, ob ein Teil „richtig“ aussieht: Ein Häkchen mit
93,56 % ist für das Auge dasselbe wie macOS'.

### Je Teil

| Teil | Zustand | hell | dunkel | Was abweicht |
|---|---|---:|---:|---|
| Push-Button | normal | 100,00 % | 100,00 % |  |
|  | Default-Button | 99,20 % | 99,31 % | Ecken: macOS rundet stetig, der Look mit Kreisbögen |
|  | gedrückt | 99,93 % | 99,98 % |  |
|  | deaktiviert | 100,00 % | 100,00 % |  |
|  | Default-Button gedrückt | 99,27 % | 99,28 % | Ecken |
| Checkbox | aus | 100,00 % | 100,00 % |  |
|  | an | 93,56 % | 93,56 % | Kanten des Häkchens (bei macOS eine Glyphe) |
|  | gemischt | 96,00 % | 96,00 % | Kanten des Strichs |
|  | deaktiviert | 97,31 % | 96,81 % | Kanten |
|  | aus gedrückt | 99,44 % | 100,00 % |  |
|  | an gedrückt | 93,56 % | 93,88 % | Kanten des Häkchens |
| Radio-Button | aus | 100,00 % | 100,00 % |  |
|  | an | 92,94 % | 93,06 % | Kanten des Kreises vor dem Blau |
|  | an gedrückt | 92,38 % | 92,56 % | ebenso |
| Popup-Button | normal | 98,40 % | 98,43 % | Kanten des Doppelpfeils (Glyphe) und der Ecken |
|  | deaktiviert | 98,70 % | 98,75 % | ebenso |
| Textfeld | normal | 99,46 % | 99,20 % | Ecken |
| Slider | Spur und Knopf | 98,68 % | 98,39 % | Ecken und Schatten des Knopfs |
|  | Teilstriche | 98,12 % | 98,12 % | Ecken der Punkte |
| Fortschrittsbalken |  | 99,31 % | 99,35 % | Enden der Kapsel |
| Switch | an | 94,72 % | 93,60 % | weicher Schatten des Knopfs (macOS verwischt, der Look zeichnet zwei Ringe) |
|  | aus | 98,45 % | 98,55 % |  |
|  | deaktiviert an | 95,81 % | 96,86 % | Schatten des Knopfs |
|  | deaktiviert aus | 98,40 % | 98,52 % |  |
|  | gedrückt an (Spur) | 100,00 % | 100,00 % |  |
|  | gedrückt aus (Spur) | 100,00 % | 100,00 % |  |
| Stepper | normal | 91,46 % | 91,67 % | Winkel (bei macOS Glyphen) |
|  | oben gedrückt | 91,28 % | 91,53 % | ebenso |
|  | unten gedrückt | 92,85 % | 93,06 % | ebenso |
|  | deaktiviert | 92,92 % | 93,09 % | ebenso |
| Scrollbalken | Legacy waagrecht | 99,04 % | 98,65 % | Enden des Knopfs; dunkel sein Rand |
|  | Legacy senkrecht | 99,18 % | 99,18 % | ebenso |
|  | über dem Inhalt (Screenshot) | 98,77 % | 98,81 % | rundes Ende des Knopfs |
|  | über dem Inhalt, unter der Maus (Screenshot) | 98,53 % | 98,58 % | ebenso |
| Gruppenbox |  | 99,99 % | 99,98 % | 6 bzw. 8 Pixel an den Ecken |
| Trennlinie |  | 100,00 % | 100,00 % |  |
| Tab-Ansicht | Leiste | 98,85 % | 98,17 % | Enden der Leiste und des gewählten Segments |
|  | Seiten | 100,00 % | 99,98 % | wenige Pixel an den Ecken |
| Farbfeld | Standard | 98,96 % | 99,10 % | Rand der Kapsel |
|  | minimal | 97,57 % | 97,68 % | Rand der Kapsel |
|  | erweitert | 98,94 % | 98,97 % |  |
|  | Farbkreis | 93,26 % | 90,82 % | Verlauf der Farbtöne |
|  | deaktiviert: Standard | 99,42 % | 99,57 % |  |
|  | deaktiviert: minimal | 98,09 % | 99,19 % |  |
|  | deaktiviert: erweitert | 99,35 % | 99,44 % |  |
|  | deaktiviert: Farbkreis | 96,39 % | 98,44 % | Verlauf der Farbtöne |
|  | offen: Standard | 97,91 % | 97,92 % |  |
|  | offen: minimal | 97,57 % | 97,68 % | Rand der Kapsel |
|  | offen: erweitert | 98,71 % | 98,81 % |  |
|  | offen: Farbkreis | 93,16 % | 91,02 % | Verlauf der Farbtöne |
| Listen | Auswahl Gliederung | 100,00 % | 100,00 % |  |
|  | Auswahl Tabelle ohne Fokus | 99,25 % | 99,23 % | Ecken |
|  | Auswahl Tabelle, Form (Screenshot) | 99,86 % | 99,82 % | Ecken |
|  | zwei gewählte Zeilen hintereinander | 98,78 % | 98,81 % | Ecken |
|  | Fuge zwischen ihnen | 99,70 % | 100,00 % | 1 Pixel |
|  | Winkel der Gliederung | 96,72 % | 96,64 % | Kanten (bei macOS ein Bild) |
|  | Source List: Hintergrund | 100,00 % | 100,00 % |  |
|  | Source List: Winkel | 96,72 % | 96,53 % | Kanten |
|  | Source List: Auswahl (Screenshot) | 99,78 % | 99,76 % | Ecken |
|  | Spaltenköpfe | 99,59 % | 99,59 % | Kanten des Chevrons |
|  | Chevron der Spaltenköpfe | 96,47 % | 96,47 % | Kanten (bei macOS ein Bild) |
| Menü | gewählte Zeile | 98,60 % | 98,60 % | runde Enden der Zeile |
|  | Haken (nur hell gemessen) | 80,34 % | – | Kante der Glyphe von macOS; verglichen, wo eines der Bilder Tinte hat |
|  | Schatten (Screenshot) | 96,14 % | 96,58 % | Auslauf (macOS verwischt, der Look zeichnet 16 Ringe) |
|  | Rand über dem Glas (Screenshot) | 82,35 % | 78,10 % | macOS' Glas bricht am Rand, was dahinter liegt |
| Fensterrahmen | Titelleiste aktiv | 98,38 % | 98,35 % | Ränder der Ampel-Knöpfe; ohne den Titel |
|  | Titelleiste inaktiv | 99,16 % | 99,07 % | ebenso |
|  | Ampel-Zeichen × (Screenshot) | 99,11 % | 99,11 % |  |

Die Lage des Winkels in Gliederungszeilen ist nicht als Anteil gleicher Pixel gemessen, sondern als Deckung der Tinte
(rund 60 %, an Haikus Stelle 0 %) und fehlt deshalb in der Tabelle. Herkunft und Einzelheiten der Werte stehen in
[docs/mac-look-masse.md](docs/mac-look-masse.md) und in den Tests ([libmaclook/tests/README.md](libmaclook/tests/README.md)).

## Benutzen

Als Bibliothek, in einer Anwendung, die NewGUI mit `add_subdirectory()` einbindet:

```cmake
add_subdirectory(external/NewGUI/libngui)
add_subdirectory(external/NewGUI-macOS-Liquid-Glass/libmaclook)
target_link_libraries(app PRIVATE maclook::maclook)
```

Gegen ein installiertes NewGUI und einen installierten Look genügt `find_package(libmaclook)`. Eine
Anwendung ohne eigenes NewGUI bindet das Wurzelverzeichnis ein (`add_subdirectory(external/NewGUI-macOS-Liquid-Glass)`), das NewGUI mitbringt.

```cpp
#include <libmaclook/MacLook.hpp>

maclook::RegisterMacLook(ngui::LookRegistry::Default());
ngui::LookRegistry::Default().SetCurrent(maclook::kMacLookId);
```

Als Plugin: `ngui::LookRegistry::Default().LoadPlugin("ngui-look-mac-liquid-glass.so")` (unter Windows
`.dll`). Das Plugin muss mit demselben Compiler und demselben NewGUI-Stand (Commit) gebaut sein wie
die Anwendung. NewGUI lehnt es ab, wenn Compiler oder NewGUI-Version (major.minor) nicht passen
(`ngui::LookPluginBuildKey()`); den Commit prüft es nicht. Das Plugin führt aber seine eigene Kopie
von NewGUIs Code auf den Objekten der Anwendung aus (Canvas, Palette, DrawContext), deren Aufbau sich
vor NewGUI 1.0 auch innerhalb einer Version ändern kann.

Der Look braucht nur NewGUIs Core-Profil (Konformitätsstufe C2) und läuft damit auf jedem Backend
von NewGUI: auf Skia, dem Standard, gegen das er gemessen ist, und auf Blend2D
(`NGUI_BACKEND=blend2d`). Ein Test vergleicht jede Zeichenmethode und den Fensterrahmen auf beiden
(`libmaclook/tests/blend2d/CrossBackendTest.cpp`); sie unterscheiden sich nur in der Kantenglättung.

## Bauen

Für den Code gelten NewGUIs Konventionen ([CONVENTIONS.md](external/NewGUI/CONVENTIONS.md)):
US-Englisch in Namen und Kommentaren, Haikus Layout, ausgeschriebene Namen, die Datei-Köpfe.

CMake 3.28+, Ninja, GCC 13+, Clang 19+ oder MSVC 2022,
[vcpkg](https://github.com/microsoft/vcpkg) mit `VCPKG_ROOT`; die Versionen im Einzelnen in
[docs/TOOLSET.md](docs/TOOLSET.md), vcpkg in [docs/VCPKG.md](docs/VCPKG.md):

```sh
git submodule update --init
cmake --preset dev
cmake --build --preset dev
ctest --preset dev
```

| Preset | Wofür |
|---|---|
| `dev` | Entwicklung (Debug, statisch) |
| `ci`, `ci-msvc` | `cmake --workflow --preset ci` baut und testet in einem Schritt, mit Warnungen als Fehler (Release); `ci-msvc` dasselbe mit MSVC |
| `shared` | mit gemeinsamen Bibliotheken |
| `multi` | Multi-Config, Debug und Release (`cmake --workflow --preset multi`) |
| `asan` | mit AddressSanitizer und UBSan |
| `tidy` | mit clang-tidy (`cmake --preset tidy && cmake --build --preset tidy`; CMake 3.30+) |
| `docs` | Coverage, Testlauf mit JUnit-Ausgabe, Code-Referenz (`cmake --workflow --preset docs`) |
| `fuzz` | die Fuzz-Ziele mit libFuzzer (Clang, [libmaclook/tests/README.md](libmaclook/tests/README.md)) |
| `package` | der Look, wie er ausgeliefert wird (Release, ohne Tests); das Plugin liegt dann in `build/package/libmaclook/ngui-look-mac-liquid-glass.so` |

**CI:** Der Workflow `Build` baut und testet jede Änderung unter Linux mit GCC 13 und 14 und
Clang 19 und 20, unter Windows mit MSVC 2022 und unter macOS mit Apple Clang (Presets `ci` und
`ci-msvc`), dazu mit den Presets `multi`, `shared`, `asan` und `tidy`, baut das Paket für sich
gegen ein installiertes NewGUI und seine Tests gegen die Installation (Job „Standalone“), prüft
die Rechtschreibung (codespell) und die Submodule und prüft, dass zwei Builds an verschiedenen
Pfaden byte-gleich sind und
der C++-Code die Regeln aus `.editorconfig` einhält (höchstens 100 Zeichen je Zeile;
`python3 .github/scripts/check-editorconfig.py` prüft das lokal) und die Referenzbilder,
Dokumente und Spezifikationsabschnitte, die Kommentare nennen, existieren
(`check-comment-references.py`). Der Job „Embedding“ bindet das
Paket wie eine Anwendung neben ihr eigenes NewGUI ein (`libmaclook/tests/embedding`) und prüft,
dass er dessen Einstellungen unverändert lässt, und den Workspace ohne eigenes NewGUI
(`libmaclook/tests/embedding/look-only`), wo er NewGUI mitbringt und die Anwendung dessen
Optionen wählt, etwa `-DLIBNGUI_WITH_SKIA=ON`. Der Build erzeugt eine SBOM von allem, was ausgeliefert wird, und prüft sie gegen [OSV](https://osv.dev/)
(Ausnahmen begründet in `osv-scanner.toml`). Der Workflow `Fuzz` fuzzt jede Nacht. Mehr in
[SECURITY.md](SECURITY.md). Ändert ein Pull Request nur Dokumentation (Markdown-Dateien,
`mkdocs.yml`, Issue-Formulare), überspringt `Build` die Jobs, die Code bauen, testen oder prüfen,
und zählt sie als bestanden; Rechtschreibung, EditorConfig und die Doku-Site laufen weiter.

**Doku-Site:** Der Workflow `Docs` baut sie mit `cmake --workflow --preset docs` (Coverage,
Testlauf mit JUnit-Ausgabe, Code-Referenz) aus jedem Commit: die Projektdokumente, die
Maßtabelle, den Test-Nachweis (jeder Test mit Ergebnis und Begründung, siehe
[libmaclook/tests/README.md](libmaclook/tests/README.md)), den Coverage-Bericht mit Badge und die Code-Referenz
(Doxygen). Von `main` wird sie nach GitHub Pages veröffentlicht
(<https://dirkjink.github.io/NewGUI-macOS-Liquid-Glass/>); jeder Lauf hängt sie außerdem als
Artefakt `github-pages` an.

## Sichtbarkeit und Einstellungen des Repositorys

Das Repository ist öffentlich, mit ihm die Referenzbilder in `mac-reference/`, die Screenshots
und die ganze Git-Historie. Eingestellt ist es wie NewGUI und Beezer, mit `.github/scripts/configure-repository.sh`:

| Was | Stand |
|---|---|
| Branch-Protection auf `main` | Pflicht-Check `Build` (von GitHub Actions), kein Force-Push, kein Löschen, aufgelöste Review-Konversationen |
| Auto-Merge (`gh pr merge --auto`) | erlaubt; Branches werden nach dem Merge gelöscht |
| Ruleset `protect-main` | dasselbe für `main` als Ruleset, dazu Änderungen nur per PR (Admins ausgenommen); Scorecard liest es |
| Meldung von Schwachstellen | vertraulich über GitHub Security Advisories eingeschaltet ([SECURITY.md](SECURITY.md)) |
| CodeQL (`codeql.yml`) | läuft |
| OpenSSF Scorecard (`scorecard.yml`) | läuft |
| GitHub Pages (`docs.yml`, Job `Deploy`) | veröffentlicht die Doku-Site von `main` nach <https://dirkjink.github.io/NewGUI-macOS-Liquid-Glass/> (Quelle: GitHub Actions) |
| SLSA-Provenance (`release.yml`, Job `Provenance`) | schreibt die Provenance mit dem Namen des Repositorys in das öffentliche Transparenz-Log (Rekor) |

Die Workflows prüfen weiter, ob das Repository privat ist (`github.event.repository.private`).
Würde es wieder privat, übersprängen sie CodeQL, Scorecard und das Deployment nach Pages; die
gibt GitHub einem privaten Repository ohne bezahlten Plan nicht. Die Provenance bräche dann ab,
solange `private-repository` nicht gesetzt ist. Branch-Protection und Auto-Merge verlangen
privat GitHub Pro.

## Release

1. **Versions-Commit** (per PR): die Version in `CMakeLists.txt` (`project(... VERSION x.y.z)`)
   und in `vcpkg.json` (`version-semver`) setzen. Der Release-Workflow bricht ab, wenn beide nicht
   zur Version des Tags passen (ein Pre-Release-Tag `vX.Y.Z-rc.N` gibt `X.Y.Z` frei).
2. **Release** auf GitHub mit dem Tag `vX.Y.Z` auf dem gemergten Commit in `main`
   veröffentlichen. Der Workflow `release.yml` baut aus dem Tag und hängt an das Release:
   - `newgui-macos-liquid-glass-X.Y.Z.tar.gz`: die Quellen mit NewGUI,
   - `newgui-macos-liquid-glass-X.Y.Z-linux-x86_64.tar.gz`: das Plugin `ngui-look-mac-liquid-glass.so`
     (Preset `package`, GCC 13) mit den Lizenzen von allem, was darin steckt, und einer `README.txt`.
     Sie nennt den NewGUI-Commit, zu dem es passt: Anwendungen, die mit GCC 13 und libstdc++ aus
     demselben NewGUI-Stand gebaut sind; sonst baut man das Plugin aus den Quellen,
   - `newgui-macos-liquid-glass-X.Y.Z.spdx.json`: die SBOM,
   - `newgui-macos-liquid-glass-X.Y.Z.intoto.jsonl`: die mit Sigstore signierte SLSA-Provenance
     (siehe „Sichtbarkeit und Einstellungen des Repositorys“).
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
