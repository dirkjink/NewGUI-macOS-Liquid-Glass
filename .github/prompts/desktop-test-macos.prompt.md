---
description: Den macOS-Look auf einem echten macOS-26-Desktop prüfen, kurz - die Farbfelder (nach NewGUI #317)
mode: agent
---

# Den macOS-Look auf dem Desktop prüfen (kurz)

## Ziel

Die Durchgänge bis 2026-12-05 haben den Look geprüft; zuletzt bestanden Source List und Zeilen der Gliederung
(`docs/desktop-test-macos.md`). Neu ist das **Farbfeld** (`BColorWell`, NewGUI #317, `docs/mac-look-masse.md` Abschnitt 5
„Farbfeld“): im Beispielprogramm auf der Seite „Colors“ (deutsch womöglich „Farben“) rechts drei Farbfelder untereinander,
mit Rahmen (Default), nur die Farbe (Minimal) und mit Knopf und Farbkreis (Expanded). Geprüft werden nur sie.

Das Ergebnis ist ein kurzer Bericht, **keine Änderung am Code**. Findest du einen Fehler, beschreibe ihn genau (was,
wo, wie reproduzierbar); repariere ihn nicht.

## Vorbereitung

- **macOS-Version:** `sw_vers -productVersion` muss mit `26.` beginnen; sonst anhalten und melden.
- **Repository:** auf `main`, mit Submodul (`git submodule update --init`), `VCPKG_ROOT` gesetzt (siehe `README.md`).
- **Stand:** `git -C external/NewGUI log --oneline -20` muss den Merge von NewGUI #317 zeigen, `git log --oneline -20`
  den des Look-PRs „Farbfeld“; sonst anhalten und melden.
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

Einmal hell, einmal dunkel (`NGUI_COLOR_SCHEME=light` bzw. `dark`):

```sh
NGUI_LOOK_PATH=<Verzeichnis des Plugins> NGUI_CONTROL_LOOK=mac NGUI_WINDOW_FRAMES=look NGUI_COLOR_SCHEME=light \
<Pfad>/ngui_example_button
```

Dann die Seite „Colors“ öffnen: oben Haikus Farbwähler (`BColorControl`), rechts unten die drei Farbfelder in Blau
(#336698).

## Prüfen

Je Farbschema:

1. **Aussehen:** Das obere Feld ist eine Kapsel mit grauem Ring und der Farbe darin, das mittlere nur eine Kapsel in der
   Farbe, das untere ein abgerundetes Farbfeld mit einem quadratischen Knopf rechts daneben, darin ein bunter Farbkreis
   (Rot rechts, weiß in der Mitte). Alle Farbflächen haben einen schmalen, etwas dunkleren Rand.
2. **Öffnen:** Ein Klick auf das obere Feld. Erwartet: Direkt darunter öffnet sich ein Picker mit Haikus Farbwähler
   (Rampen für Grau, Rot, Grün, Blau und Felder für die Zahlen); der Ring des Felds wird blau.
3. **Wählen:** Im Picker auf die rote Rampe klicken und ziehen. Erwartet: Das Feld nimmt die Farbe sofort an, der
   Farbwähler oben auf der Seite und die Beschriftung („Color: #…“) ebenso.
4. **Tippen:** In das Feld für Grün im Picker klicken, die Zahl ersetzen (etwa 200) und Enter. Erwartet: Die Farbe
   ändert sich entsprechend.
5. **Schließen:** Der Picker schließt bei einem Klick daneben ins Fenster, bei einem Klick auf das Feld selbst (und
   öffnet dabei nicht wieder), mit Escape und wenn ein anderes Programm aktiv wird. Jeden Weg einmal.
6. **Die anderen Stile:** dasselbe Öffnen und Wählen am mittleren und am unteren Feld (beim unteren auch ein Klick auf
   den Knopf mit dem Farbkreis).
7. **Tastatur:** Mit Tab auf ein Feld; es zeigt den Fokus. Leertaste öffnet, Escape schließt.

Zu jedem Punkt: bestanden oder nicht, und was der Benutzer sieht. Je Farbschema ein Screenshot der Farbfelder
(`mac-reference/screenshots/desktop-farbfeld.<hell|dunkel>.png`) und einer mit offenem Picker
(`desktop-farbfeld-picker.<hell|dunkel>.png`), bei einem Fehler zusätzlich `desktop-farbfeld-<punkt>.png`. Wenn ein
echtes macOS-Farbfeld zur Hand ist (etwa in Pages oder Keynote), einen Vergleich: was weicht sichtbar ab? Bekannt und
kein Fehler: der Picker ist Haikus Farbwähler, nicht macOS' Farbpalette.

## Bericht

- In `docs/desktop-test-macos.md` oben ein neuer Abschnitt mit Datum: macOS-Version, Stand (`git rev-parse --short
  HEAD` und der des Submoduls), die sieben Punkte je Farbschema mit „bestanden“ oder „fehlgeschlagen“ und Beobachtung.
- Die Screenshots mit in den PR.
- Ein PR gegen `main` auf einem eigenen Branch, z. B. `docs/desktop-test-macos-farbfeld`.

## Regeln

- **Keine Änderungen** an `src/`, `external/NewGUI`, Tests oder Workflows.
- **Staging:** Dateien einzeln stagen, kein `git add -A` oder `git add .`.
- **Sprache:** Bericht, Commit-Message und PR-Text auf Deutsch.
- **Nicht raten:** Was sich nicht beobachten lässt, ist „nicht prüfbar (Grund)“.
