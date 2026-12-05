---
description: Den macOS-Look auf einem echten macOS-26-Desktop prüfen, kurz - Fenster bis an die Menüleiste, Spur beim Vergrößern, Referenzbilder ungemessener Zustände (nach NewGUI #320 und #321)
mode: agent
---

# Den macOS-Look auf dem Desktop prüfen (kurz)

## Ziel

Der Durchgang vom 2026-12-05 (Enter im Picker, Spur der Maus, Menüleiste; `docs/desktop-test-macos.md`) zeigte:

- **Menüleiste:** Das Fenster ließ sich nur bis 24 pt unter die Menüleiste ziehen, weil macOS den Rahmen mit dem
  Schatten über der Titelleiste unter ihr hält. NewGUI #321 hebt diese Grenze um die Höhe des Schattens an (über
  `constrainFrameRect:toScreen:`). Ob macOS' Ziehen diese Methode fragt, ist offen; das klärt dieser Durchgang.
- **Spur:** Beim Vergrößern standen noch Folgen von „takes the mouse“; NewGUI #320 behebt das.
- **Enter im Picker:** Dunkel sowie Rot und Blau wurden nicht ausdrücklich bestätigt.
- **Referenzbilder:** Einige Zustände zeichnet der Look nach Schätzung (`docs/mac-look-masse.md`): das Farbfeld
  deaktiviert, offen und mit Fokus, den gedrückten Default-Button und die Breite des Fokusrings. Das Werkzeug
  `tools/mac-reference/` rendert sie jetzt mit; es braucht keine Freigaben.

Das Ergebnis ist ein kurzer Bericht, **keine Änderung am Code**. Findest du einen Fehler, beschreibe ihn genau (was,
wo, wie reproduzierbar); repariere ihn nicht.

## Vorbereitung

- **macOS-Version:** `sw_vers -productVersion` muss mit `26.` beginnen; sonst anhalten und melden.
- **Repository:** auf `main`, mit Submodul (`git submodule update --init`), `VCPKG_ROOT` gesetzt (siehe `README.md`).
- **Stand:** `git -C external/NewGUI log --oneline -20` muss die Merges von NewGUI #320 und #321 zeigen; sonst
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

Für C die Seite „Farben“ (englisch „Colors“) öffnen: oben Haikus Farbwähler (`BColorControl`), rechts unten die drei
Farbfelder.

## Prüfen

### A Menüleiste (hell, mit Spur)

1. **Nach oben ziehen:** Der Benutzer zieht das NewGUI-Fenster an der Titelleiste so weit nach oben, wie es geht, und
   lässt los. Erwartet: Die Oberkante der Titelleiste liegt direkt unter der Menüleiste wie bei einem Terminal-Fenster;
   der Schatten über ihr verschwindet unter der Menüleiste. Screenshot des oberen Bildschirmrands
   (`mac-reference/screenshots/desktop-menueleiste.hell.png`). Miss den Abstand zwischen Menüleiste und Oberkante der
   Titelleiste in pt (Pixel im Screenshot durch 2).
2. **Spur dazu:** In `frame-trace.txt` stehen Zeilen „macOS: frame top … limited to …, allowed …“? Wie viele, und die
   letzte wörtlich. Keine solche Zeile heißt: macOS' Ziehen fragt die Methode nicht (dann ist Punkt 1 fehlgeschlagen,
   und das ist das wichtigste Ergebnis).
3. **Weiter oben loslassen:** Den Zeiger beim Ziehen bis in die Menüleiste führen. Erwartet: Das Fenster bleibt mit der
   Titelleiste unter der Menüleiste, verschwindet nicht darunter.
4. **Zurück:** Das Fenster wieder nach unten ziehen; es folgt der Maus ohne Sprung.

### B Spur beim Vergrößern (hell, mit Spur)

5. **Vergrößern:** An der rechten unteren Ecke das Fenster ein paar Mal größer und kleiner ziehen, dann die Maus
   hinaus- und wieder hineinbewegen. Erwartet: in `frame-trace.txt` keine Folge von „takes the mouse“ beim Ziehen, je
   Übertritt über den Rand eine Zeile. Zähle (`grep -c "ignores the mouse"`, `grep -c "takes the mouse"`, `wc -l`).

### C Enter im Picker (dunkel)

6. **Grün, Rot, Blau:** Seite „Farben“, Klick auf das obere Farbfeld, im Picker nacheinander in die Felder für Grün,
   Rot und Blau je eine neue Zahl tippen und Enter. Erwartet: Die Farbe ändert sich jedes Mal sofort, der Picker bleibt
   offen, die Beschriftung zeigt nicht „… geklickt“.

### D Referenzbilder (ohne Klicks)

7. **Tastaturnavigation:** Buttons nehmen den Fokus unter macOS nur mit „Tastaturnavigation“ (Systemeinstellungen →
   Tastatur). Der Benutzer schaltet sie für diesen Punkt ein und danach wieder in den alten Zustand.
8. **Rendern:** `tools/mac-reference/run.sh` (siehe `tools/mac-reference/README.md`). Während des Laufs erscheinen kurz
   Fenster und das Farbpanel; nicht bedienen. Baut das Werkzeug nicht: Fehlermeldung in den Bericht, Teil D
   überspringen, nichts am Werkzeug ändern.
9. **Übernehmen:** Aus `build/mac-reference` nach `mac-reference/` kopieren, je `light`/`dark` und `1x`/`2x`:
   `colorwell-<default|minimal|expanded>-disabled`, `colorwell-<default|minimal|expanded>-active`,
   `colorwell-default-focused`, `button-default-pressed`, `button-focused`, `textfield-focused`. Andere Bilder dort
   nicht ersetzen. Aus `metrics.txt` die Zeilen mit `focused=` wörtlich in den Bericht.

Zu jedem Punkt: bestanden oder nicht, und was der Benutzer sieht. Bei einem Fehler zusätzlich
`desktop-kurz-<punkt>.<hell|dunkel>.png`.

## Bericht

- In `docs/desktop-test-macos.md` oben ein neuer Abschnitt mit Datum: macOS-Version, Stand (`git rev-parse --short
  HEAD` und der des Submoduls), die Punkte mit „bestanden“ oder „fehlgeschlagen“ und Beobachtung, bei 1 der Abstand,
  bei 2 und 5 die Zählung.
- `mac-reference/frame-trace.txt`, die Screenshots und die neuen Referenzbilder aus D mit in den PR.
- Ein PR gegen `main` auf einem eigenen Branch, z. B. `docs/desktop-test-macos-kurz-5`.

## Regeln

- **Keine Änderungen** an `src/`, `external/NewGUI`, `tools/`, Tests oder Workflows.
- **Staging:** Dateien einzeln stagen, kein `git add -A` oder `git add .`.
- **Sprache:** Bericht, Commit-Message und PR-Text auf Deutsch.
- **Nicht raten:** Was sich nicht beobachten lässt, ist „nicht prüfbar (Grund)“.
