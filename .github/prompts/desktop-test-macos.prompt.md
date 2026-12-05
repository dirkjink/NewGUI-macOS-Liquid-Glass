---
description: Den macOS-Look auf einem echten macOS-26-Desktop prüfen, kurz - die Source List und die Zeilen einer Gliederung (nach NewGUI #316)
mode: agent
---

# Den macOS-Look auf dem Desktop prüfen (kurz)

## Ziel

Die Durchgänge bis 2026-12-05 haben den Look geprüft; zuletzt bestand alles (`docs/desktop-test-macos.md`). Neu ist die
**Source List**: Eine Liste, die die Anwendung als Seitenleiste markiert (`BListView::SetSidebar()`, NewGUI #315), zeichnet
der Look wie macOS' Seitenleiste (`docs/mac-look-masse.md`, Abschnitt 5 „Source List“). Im Beispielprogramm ist die
Gliederung der Klassen auf der Seite „Lists“ so markiert. Außerdem legt der Look seit NewGUI #316 die Zeilen einer
Gliederung wie macOS an (Chevron etwa 18,5 pt vom linken Rand, Text der obersten Ebene ab 28 pt, je Ebene 12 pt weiter
in der Source List). Geprüft wird nur diese Liste.

Das Ergebnis ist ein kurzer Bericht, **keine Änderung am Code**. Findest du einen Fehler, beschreibe ihn genau (was,
wo, wie reproduzierbar); repariere ihn nicht.

## Vorbereitung

- **macOS-Version:** `sw_vers -productVersion` muss mit `26.` beginnen; sonst anhalten und melden.
- **Repository:** auf `main`, mit Submodul (`git submodule update --init`), `VCPKG_ROOT` gesetzt (siehe `README.md`).
- **Stand:** `git -C external/NewGUI log --oneline -20` muss die Merges von NewGUI #315 und #316 zeigen,
  `git log --oneline -20` die der Look-PRs „Source List“ und „Gliederung: Chevron und Ebenen“; sonst anhalten und
  melden.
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

Dann die Seite „Lists“ öffnen. Links steht eine einfache Liste (keine Seitenleiste), rechts die Gliederung der Klassen
(„Interface Kit“, „Controls“ …), die Seitenleiste.

## Prüfen

Je Farbschema:

1. **Hintergrund:** Die rechte Liste hat über ihre ganze Fläche einen hellgrauen (dunkel: dunkelgrauen) Hintergrund,
   heller bzw. dunkler als das Fenster, auch unter der letzten Zeile. Die linke Liste hat keinen.
2. **Auswahl mit Fokus:** Ein Klick auf „Controls“ rechts. Erwartet: Die Zeile ist blau hinterlegt, links und rechts
   etwa 10 pt eingerückt und gerundet, der Text weiß.
3. **Auswahl ohne Fokus:** danach ein Klick auf einen Eintrag der linken Liste. Erwartet: Die Auswahl rechts wird grau,
   ihr Text blau.
4. **Winkel:** Die Winkel vor „Interface Kit“, „Controls“ usw. zeigen nach unten (offen) oder rechts (zu) und sind
   etwas dunkler (dunkel: heller) als ein gewöhnlicher Winkel. Ein Klick auf einen Winkel klappt auf und zu.
5. **Zeilen:** Der Chevron steht etwa 18 pt vom linken Rand der Liste, nicht direkt am Rand; der Text der obersten Ebene
   („Interface Kit“) beginnt rechts davon, etwa 28 pt vom Rand; jede Ebene („Controls“, dann „BButton“) rückt etwa
   12 pt weiter ein. Ein Klick genau auf einen Chevron klappt auf oder zu, ein Klick auf den Text wählt die Zeile.
6. **Vergleich:** Wenn möglich, daneben der Finder mit seiner Seitenleiste. Was weicht sichtbar ab (Farbe, Einzug,
   Rundung, Zeilenhöhe, Lage der Chevrons)? Bekannt und kein Fehler: das Material ist deckend statt durchscheinend,
   der Rahmen um die Liste bleibt.

Zu jedem Punkt: bestanden oder nicht, und was der Benutzer sieht. Je Farbschema ein Screenshot der Seite „Lists“ mit
Auswahl und Fokus rechts (`mac-reference/screenshots/desktop-sourcelist.<hell|dunkel>.png`), bei einem Fehler
zusätzlich einer davon (`desktop-sourcelist-<punkt>.png`).

## Bericht

- In `docs/desktop-test-macos.md` oben ein neuer Abschnitt mit Datum: macOS-Version, Stand (`git rev-parse --short
  HEAD` und der des Submoduls), die sechs Punkte je Farbschema mit „bestanden“ oder „fehlgeschlagen“ und Beobachtung.
- Die Screenshots mit in den PR.
- Ein PR gegen `main` auf einem eigenen Branch, z. B. `docs/desktop-test-macos-sourcelist`.

## Regeln

- **Keine Änderungen** an `src/`, `external/NewGUI`, Tests oder Workflows.
- **Staging:** Dateien einzeln stagen, kein `git add -A` oder `git add .`.
- **Sprache:** Bericht, Commit-Message und PR-Text auf Deutsch.
- **Nicht raten:** Was sich nicht beobachten lässt, ist „nicht prüfbar (Grund)“.
