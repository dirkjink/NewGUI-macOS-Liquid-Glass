---
description: Den macOS-Look auf einem echten macOS-26-Desktop prüfen, kurz - Vergrößern an der Ecke und Größen-Cursor, Klick durch den Schatten, Verschieben (nach Look #48 und NewGUI #314)
mode: agent
---

# Den macOS-Look auf dem Desktop prüfen (kurz)

## Ziel

Die Durchgänge bis 2026-12-05 haben den Look geprüft; alles bestand bis auf zwei Dinge (`docs/desktop-test-macos.md`):
Das Fenster ließ sich an der rechten unteren Ecke weiter **innerhalb** der Rundung nicht vergrößern (die Fläche reichte
8 pt hinein, die Rundung hat 18 pt; seit Look #48 die ganze Rundung), und der Mauszeiger wurde über Rändern und Ecken
kein Größen-Cursor (seit NewGUI #314). Geprüft wird nur, was das betrifft: das Vergrößern mit dem Cursor, der Klick
durch den Schatten und das Verschieben.

Das Ergebnis ist ein kurzer Bericht, **keine Änderung am Code**. Findest du einen Fehler, beschreibe ihn genau (was,
wo, wie reproduzierbar); repariere ihn nicht.

## Vorbereitung

- **macOS-Version:** `sw_vers -productVersion` muss mit `26.` beginnen; sonst anhalten und melden.
- **Repository:** auf `main`, mit Submodul (`git submodule update --init`), `VCPKG_ROOT` gesetzt (siehe `README.md`).
- **Stand:** `git log --oneline -20` muss den Merge von Look #48 zeigen und `git -C external/NewGUI log --oneline
  -20` den von NewGUI #314; sonst anhalten und melden.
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

Nur hell; das Verhalten hängt nicht vom Farbschema ab.

```sh
NGUI_LOOK_PATH=<Verzeichnis des Plugins> NGUI_CONTROL_LOOK=mac NGUI_WINDOW_FRAMES=look NGUI_COLOR_SCHEME=light \
NGUI_TRACE_FRAME=1 <Pfad>/ngui_example_button 2> mac-reference/frame-trace.txt
```

`NGUI_TRACE_FRAME=1` schreibt jeden Druck auf den Rahmen nach `frame-trace.txt`: was SDL an der Stelle sieht, was das
Fenster daraus macht, die Größe beim Loslassen und wann macOS dem Fenster die Maus gibt oder nimmt. Dahinter zum
Vergleich ein beliebiges anderes Fenster (etwa der Finder).

## Prüfen

1. **Vergrößern an der Ecke innen:** Der Benutzer zeigt mit der Maus auf die rechte untere Ecke, **irgendwo auf der
   sichtbaren Rundung**, auch dort, wo sie in die Kanten übergeht (bis etwa 18 pt von der Ecke), drückt und zieht nach
   rechts unten. Erwartet: Das Fenster wird breiter und höher. Dasselbe an der linken unteren Ecke (dort wird es nach
   links unten größer).
2. **Vergrößern an der Ecke außen und an einem Rand:** dasselbe knapp außerhalb der Ecke im Schatten, dann an der
   rechten Kante (bis 4 pt außerhalb). Erwartet: vergrößert, wie bisher.
3. **Klick durch den Schatten:** ein Klick etwa 10 pt links neben das Fenster, in den Schatten. Erwartet: Das Fenster
   dahinter wird aktiv, die Ampel des NewGUI-Fensters grau. Gegenprobe: ein Klick 2 pt innerhalb des Rands macht das
   NewGUI-Fenster wieder aktiv.
4. **Verschieben:** das Fenster an der Titelleiste ziehen. Erwartet: Es folgt der Maus, ohne Reste oder Flackern.
5. **Größen-Cursor:** Der Benutzer fährt langsam mit der Maus über die Ränder und Ecken. Erwartet: über der linken und
   rechten Kante ein Cursor ↔, über der oberen und unteren ↕, an den Ecken ein diagonaler; im Fenster und daneben im
   Schatten wieder der Pfeil. Beim Ziehen an einer Ecke bleibt der Größen-Cursor.

Zu jedem Punkt: bestanden oder nicht, und was der Benutzer sieht. Schlägt einer fehl: die Uhrzeit notieren und einen
Screenshot mit der Maus an der Stelle (`mac-reference/screenshots/desktop-kurz-<punkt>.png`).

## Bericht

- In `docs/desktop-test-macos.md` oben ein neuer Abschnitt mit Datum: macOS-Version, Stand (`git rev-parse --short
  HEAD` und der des Submoduls), die fünf Punkte mit „bestanden“ oder „fehlgeschlagen“ und Beobachtung.
- `mac-reference/frame-trace.txt` und die Screenshots mit in den PR.
- Ein PR gegen `main` auf einem eigenen Branch, z. B. `docs/desktop-test-macos-kurz`.

## Regeln

- **Keine Änderungen** an `src/`, `external/NewGUI`, Tests oder Workflows.
- **Staging:** Dateien einzeln stagen, kein `git add -A` oder `git add .`.
- **Sprache:** Bericht, Commit-Message und PR-Text auf Deutsch.
- **Nicht raten:** Was sich nicht beobachten lässt, ist „nicht prüfbar (Grund)“.
