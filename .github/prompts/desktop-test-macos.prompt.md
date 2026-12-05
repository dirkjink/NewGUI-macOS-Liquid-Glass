---
description: Den macOS-Look auf einem echten macOS-26-Desktop prüfen, kurz - Enter im Picker, Spur der Maus, Abstand zur Menüleiste (nach NewGUI #318 und #319)
mode: agent
---

# Den macOS-Look auf dem Desktop prüfen (kurz)

## Ziel

Drei Themen in einem Durchgang:

- **Enter im Picker:** Der Durchgang vom 2026-12-05 zu den Farbfeldern (`docs/desktop-test-macos.md`) bestand bis auf
  Punkt 4: Im Zahlenfeld des Pickers übernahm Enter den getippten Wert nicht. Das Fenster gab Enter seinem
  Default-Button („Klick mich“), auch wenn der Fokus im Picker lag; NewGUI #318 gibt Enter dort dem Feld.
- **Spur der Maus:** In `mac-reference/frame-trace.txt` waren 814 von 939 Zeilen „macOS: ignores the mouse“, bei jeder
  Mausbewegung, weil SDL das Flag immer wieder zurücksetzt. NewGUI #319 schreibt die Zeile nur noch, wenn sich die
  Entscheidung ändert.
- **Abstand zur Menüleiste:** Das Fenster ließ sich nicht bis an die Menüleiste schieben (Durchgang 4). Vermutung: macOS
  hält den Rahmen des Fensters unter der Menüleiste, und der Rahmen reicht mit dem Schatten 22 pt über die sichtbare
  Titelleiste hinaus. Hier wird nur gemessen, nicht repariert.

Das Ergebnis ist ein kurzer Bericht, **keine Änderung am Code**. Findest du einen Fehler, beschreibe ihn genau (was,
wo, wie reproduzierbar); repariere ihn nicht.

## Vorbereitung

- **macOS-Version:** `sw_vers -productVersion` muss mit `26.` beginnen; sonst anhalten und melden.
- **Repository:** auf `main`, mit Submodul (`git submodule update --init`), `VCPKG_ROOT` gesetzt (siehe `README.md`).
- **Stand:** `git -C external/NewGUI log --oneline -20` muss die Merges von NewGUI #318 und #319 zeigen; sonst
  anhalten und melden.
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

Einmal hell, einmal dunkel (`NGUI_COLOR_SCHEME=light` bzw. `dark`). Den hellen Lauf mit Spur:

```sh
NGUI_LOOK_PATH=<Verzeichnis des Plugins> NGUI_CONTROL_LOOK=mac NGUI_WINDOW_FRAMES=look NGUI_COLOR_SCHEME=light \
NGUI_TRACE_FRAME=1 <Pfad>/ngui_example_button 2> mac-reference/frame-trace.txt
```

Den dunklen ohne `NGUI_TRACE_FRAME` und ohne Umleitung.

Dann die Seite „Colors“ öffnen: oben Haikus Farbwähler (`BColorControl`), rechts unten die drei Farbfelder in Blau
(#336698).

## Prüfen

### A Enter im Picker (hell und dunkel)

1. **Enter im Picker:** Ein Klick auf das obere Farbfeld öffnet den Picker. In sein Feld für Grün klicken, die Zahl
   ersetzen (etwa 200) und Enter. Erwartet: Farbfeld, Farbwähler oben auf der Seite und Beschriftung („Farbe: #…“)
   ändern sich sofort; der Picker bleibt offen; die Beschriftung zeigt nicht „… geklickt“.
2. **Rot und Blau:** dasselbe im Feld für Rot und im Feld für Blau.
3. **Default-Button:** Den Picker mit Escape schließen, ins Feld „Grün“ des Farbwählers oben auf der Seite klicken
   (nicht im Picker) und Enter. Erwartet wie in Haiku: „Klick mich“ wird ausgelöst, die Beschriftung zeigt
   „1-mal geklickt“ (oder ähnlich).

Je Farbschema ein Screenshot nach Punkt 1 mit offenem Picker
(`mac-reference/screenshots/desktop-farbfeld-enter.<hell|dunkel>.png`).

### B Spur der Maus (nur hell, mit Spur)

4. **Bewegen:** Der Benutzer bewegt die Maus einige Sekunden kreuz und quer außerhalb des Fensters, dann hinein, wieder
   hinaus und noch zweimal hinein und hinaus. Erwartet: in `frame-trace.txt` je Übertritt eine Zeile „macOS: takes the
   mouse“ bzw. „ignores the mouse“, keine Folge von „ignores“-Zeilen während der Bewegung draußen. Zähle die Zeilen
   (`grep -c "ignores the mouse"`, `grep -c "takes the mouse"`, `wc -l`).
5. **Klick durch den Schatten:** Ein anderes Fenster (etwa das Terminal) liegt zum Teil unter dem Schatten des
   NewGUI-Fensters. Der Benutzer klickt 10 pt neben den sichtbaren Rand des NewGUI-Fensters auf das andere Fenster.
   Erwartet: das andere Fenster wird aktiv (Ampel des NewGUI-Fensters grau). Dann ein Klick 2 pt innerhalb des Rands:
   NewGUI wird wieder aktiv. Das ist das alte Verhalten und soll so bleiben.

### C Abstand zur Menüleiste (nur hell, mit Spur)

6. **Nach oben schieben:** Der Benutzer zieht das NewGUI-Fenster an der Titelleiste so weit nach oben, wie es geht, und
   lässt los. Screenshot des oberen Bildschirmrands mit Menüleiste und Titelleiste
   (`mac-reference/screenshots/desktop-menueleiste.hell.png`). Dasselbe zum Vergleich mit einem Fenster des Terminals
   (`desktop-menueleiste-terminal.hell.png`).
7. **Messen:** Die Maße des Bildschirms, ohne Freigaben, mit

   ```sh
   osascript -l JavaScript -e 'ObjC.import("AppKit"); const s = $.NSScreen.mainScreen;
   const f = s.frame, v = s.visibleFrame;
   JSON.stringify({frame: [f.origin.x, f.origin.y, f.size.width, f.size.height],
     visible: [v.origin.x, v.origin.y, v.size.width, v.size.height], scale: s.backingScaleFactor})'
   ```

   Dazu aus `frame-trace.txt` die letzten Zeilen nach dem Loslassen (etwa „release: content … at (x, y)“ und „window
   system at …“). Im Bericht: Höhe der Menüleiste (Bildschirmhöhe minus oberes Ende von `visible`), der Abstand zwischen
   Menüleiste und Oberkante der sichtbaren Titelleiste in pt (aus dem Screenshot, durch `scale` geteilt) und beim
   Terminal-Fenster.

Zu jedem Punkt: bestanden oder nicht (bei 6 und 7: die Messwerte), und was der Benutzer sieht. Bei einem Fehler
zusätzlich `desktop-kurz-<punkt>.<hell|dunkel>.png`.

## Bericht

- In `docs/desktop-test-macos.md` oben ein neuer Abschnitt mit Datum: macOS-Version, Stand (`git rev-parse --short
  HEAD` und der des Submoduls), die Punkte mit „bestanden“ oder „fehlgeschlagen“ und Beobachtung, bei 4 die Zählung,
  bei 6 und 7 die Messwerte.
- `mac-reference/frame-trace.txt` und die Screenshots mit in den PR.
- Ein PR gegen `main` auf einem eigenen Branch, z. B. `docs/desktop-test-macos-kurz-4`.

## Regeln

- **Keine Änderungen** an `src/`, `external/NewGUI`, Tests oder Workflows.
- **Staging:** Dateien einzeln stagen, kein `git add -A` oder `git add .`.
- **Sprache:** Bericht, Commit-Message und PR-Text auf Deutsch.
- **Nicht raten:** Was sich nicht beobachten lässt, ist „nicht prüfbar (Grund)“.
