---
description: Den macOS-Look auf einem echten macOS-26-Desktop prüfen, kurz - Menüs aus macOS' Glasmaterial (nach NewGUI #323)
mode: agent
---

# Den macOS-Look auf dem Desktop prüfen (kurz)

## Ziel

Geöffnete Menüs des Looks sind jetzt aus macOS' eigenem Material (NewGUI #323, `NSVisualEffectView` mit dem
Menü-Material hinter dem Popup): Was hinter dem Menü liegt, scheint verwischt durch, und den Schatten wirft macOS
statt des Looks. Bisher war das Menü deckend in der gemessenen Farbe. Der Look legt noch keine Tönung über das
Material; ob das Menü so wie ein natives aussieht, soll dieser Durchgang zeigen. Geprüft werden nur die Menüs.

Das Ergebnis ist ein kurzer Bericht, **keine Änderung am Code**. Findest du einen Fehler, beschreibe ihn genau (was,
wo, wie reproduzierbar); repariere ihn nicht.

## Vorbereitung

- **macOS-Version:** `sw_vers -productVersion` muss mit `26.` beginnen; sonst anhalten und melden.
- **Repository:** auf `main`, mit Submodul (`git submodule update --init`), `VCPKG_ROOT` gesetzt (siehe `README.md`).
- **Stand:** `git -C external/NewGUI log --oneline -20` muss den Merge von NewGUI #323 zeigen, `git log --oneline -20`
  den des Look-PRs „Menüs aus macOS' Glasmaterial“; sonst anhalten und melden.
- **Ohne Freigaben:** „Bildschirmaufnahme“ und „Bedienungshilfen“ lassen sich auf diesem Mac nicht einschalten. Benutze
  weder `screencapture` noch simulierte Klicks und frag nicht danach. Klicks und Mausbewegungen macht der Benutzer: Sag
  ihm Schritt für Schritt, was er tun soll und wohin, und frag nach jedem Schritt, was er sieht. Screenshots macht er
  mit ⇧⌘4 unter dem Namen, den du ihm nennst. Bauen, Starten und Bericht machst du.

## Bauen

1. Den Look als Plugin: `cmake --preset ci && cmake --build --preset ci --target maclook_plugin`; das Plugin liegt dann
   in `build/ci/src/` (sonst `find build/ci -name 'ngui-look-mac*'`).
2. NewGUIs Beispielprogramm: `cd external/NewGUI && cmake --preset skia && cmake --build --preset skia --target
   ngui_example_button` (Ort mit `find build -name ngui_example_button -type f`).

Schlägt ein Build fehl: Fehlermeldung in den Bericht, anhalten und dem Benutzer sagen, was fehlt.

## Starten

Einmal hell, einmal dunkel (`NGUI_COLOR_SCHEME=light` bzw. `dark`; das Erscheinungsbild des Systems in den
Systemeinstellungen jeweils gleich einstellen, damit das native Menü zum Vergleich passt):

```sh
NGUI_LOOK_PATH=<Verzeichnis des Plugins> NGUI_CONTROL_LOOK=mac NGUI_WINDOW_FRAMES=look NGUI_COLOR_SCHEME=light \
<Pfad>/ngui_example_button
```

Das Fenster so legen, dass ein buntes Schreibtischbild oder ein buntes Fenster (etwa ein Foto in Vorschau) unter dem
Bereich liegt, in dem sich das Menü öffnet.

## Prüfen

Je Farbschema:

1. **Durchscheinend:** Auf der Seite „Bedienelemente“ das Menü eines Popup-Buttons öffnen (etwa „Skalenstriche:“),
   so dass es über den bunten Hintergrund reicht. Erwartet: Das Bunte scheint verwischt durch das Menü; die Einträge
   sind gut lesbar. Screenshot (`mac-reference/screenshots/desktop-glas.<hell|dunkel>.png`).
2. **Form:** Das Material hat dieselben runden Ecken wie das Menü (kein eckiger Rest an den Ecken), der feine Rand
   liegt darauf, die gewählte Zeile ist ein blaues, gerundetes Feld wie bisher.
3. **Schatten:** Um das Menü liegt ein weicher Schatten (jetzt der von macOS), auch über dem NewGUI-Fenster. Kein
   dunkler Streifen im Menü selbst.
4. **Vergleich:** Ein natives Menü über demselben Hintergrund öffnen, etwa das Menü „Text“ (oder ein anderes) in der
   Menüleiste oben, oder ein Kontextmenü im Finder, so dass es über demselben bunten Bereich liegt. Screenshot
   (`desktop-glas-nativ.<hell|dunkel>.png`). Beschreibe: Ist das native Menü heller, dunkler oder gleich? Mehr oder
   weniger durchscheinend? Gleich stark verwischt? Rand und Schatten gleich?
5. **Bedienen:** Ein Eintrag lässt sich wählen, das Menü schließt, die Auswahl des Popup-Buttons ändert sich; Klick
   daneben schließt es. Wie bisher.

Zu jedem Punkt: bestanden oder nicht, und was der Benutzer sieht. Bei einem Fehler zusätzlich
`desktop-glas-<punkt>.<hell|dunkel>.png`.

## Bericht

- In `docs/desktop-test-macos.md` oben ein neuer Abschnitt mit Datum: macOS-Version, Stand (`git rev-parse --short
  HEAD` und der des Submoduls), die Punkte je Farbschema mit „bestanden“ oder „fehlgeschlagen“ und Beobachtung, bei 4
  der Vergleich mit dem nativen Menü.
- Die Screenshots mit in den PR.
- Ein PR gegen `main` auf einem eigenen Branch, z. B. `docs/desktop-test-macos-glas`.

## Regeln

- **Keine Änderungen** an `src/`, `external/NewGUI`, `tools/`, Tests oder Workflows.
- **Staging:** Dateien einzeln stagen, kein `git add -A` oder `git add .`.
- **Sprache:** Bericht, Commit-Message und PR-Text auf Deutsch.
- **Nicht raten:** Was sich nicht beobachten lässt, ist „nicht prüfbar (Grund)“.
