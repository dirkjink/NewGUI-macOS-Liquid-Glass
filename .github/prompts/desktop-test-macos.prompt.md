---
description: Den macOS-Look auf einem echten macOS-26-Desktop prüfen, kurz - Glas der Menüs: Ansichten vergleichen (nach NewGUI #324), Fokusring und Ampel messen
mode: agent
---

# Den macOS-Look auf dem Desktop prüfen (kurz)

## Ziel

Der Durchgang vom 2026-12-05 (Kurzdurchgang 4, `docs/desktop-test-macos.md`) zeigte: Das Material hinter den Menüs
ist da, aber dunkel war es hell (es folgte dem System statt der Palette des Fensters; NewGUI #324 behebt das), und
hell war es viel dichter als macOS' Menüs aus Glas. Welche Ansicht von macOS dem nativen Menü am nächsten kommt, wählt
jetzt die Umgebungsvariable `NGUI_MATERIAL`: `menu` (Voreinstellung), `popover`, `hud`, `glass`, `glass-clear`.
Dieser Durchgang vergleicht sie mit einem nativen Menü über **derselben Stelle** (Teil A).

Dazu zwei Messungen an nativen Fenstern, die das Referenzwerkzeug nicht rendern kann (`docs/mac-look-masse.md`,
„Weiter offen“): die Breite des Fokusrings (Teil B) und die Symbole der Ampel unter der Maus (Teil C), je nativ und in
NewGUI. Beides nur Screenshots, ausgemessen wird später.

Das Ergebnis ist ein kurzer Bericht, **keine Änderung am Code**. Findest du einen Fehler, beschreibe ihn genau (was,
wo, wie reproduzierbar); repariere ihn nicht.

## Vorbereitung

- **macOS-Version:** `sw_vers -productVersion` muss mit `26.` beginnen; sonst anhalten und melden.
- **Repository:** auf `main`, mit Submodul (`git submodule update --init`), `VCPKG_ROOT` gesetzt (siehe `README.md`).
- **Stand:** `git -C external/NewGUI log --oneline -20` muss den Merge von NewGUI #324 zeigen; sonst anhalten und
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
3. Das native Demo-Fenster für Teil B und C: `tools/mac-reference/demo.sh` (baut mit `swiftc`, siehe
   `tools/mac-reference/README.md`).

Schlägt ein Build fehl: Fehlermeldung in den Bericht, anhalten und dem Benutzer sagen, was fehlt.

## Starten

Das Erscheinungsbild des Systems (Systemeinstellungen → Erscheinungsbild) für den hellen Lauf auf „Hell“, für den
dunklen auf „Dunkel“ stellen, damit das native Menü passt. NewGUI wird je Ansicht neu gestartet, `<ansicht>` aus
`menu`, `popover`, `hud`, `glass`, `glass-clear`:

```sh
NGUI_MATERIAL=<ansicht> NGUI_TRACE_FRAME=1 NGUI_LOOK_PATH=<Verzeichnis des Plugins> NGUI_CONTROL_LOOK=mac \
NGUI_WINDOW_FRAMES=look NGUI_COLOR_SCHEME=light <Pfad>/ngui_example_button 2> /tmp/ngui-<ansicht>.txt
```

Dunkel mit `NGUI_COLOR_SCHEME=dark`. Nach dem ersten Öffnen eines Menüs steht in der Datei eine Zeile
„macOS: material …“ mit der Klasse der View; sie gehört in den Bericht (bei `glass` und `glass-clear`
`NSGlassEffectView` oder, falls macOS sie nicht hat, `NSVisualEffectView`).

**Die Stelle:** Das NewGUI-Fenster so weit nach oben links schieben (notfalls teils über den linken Bildschirmrand),
dass der blaue Button „Klick mich“ unter dem Menü **„Text“** der Menüleiste liegt: Klappt man „Text“ auf, liegt das
native Menü über der Beschriftung „Noch nicht geklickt“ und dem blauen Button. Das NewGUI-Menü ist das Kontextmenü
dieser Beschriftung (Rechtsklick auf „Noch nicht geklickt“): Es öffnet sich unter dem Zeiger und liegt dann ebenfalls
über dem blauen Button. Das Fenster zwischen den Läufen nicht mehr verschieben.

## Prüfen

### A Glas der Menüs

1. **Nativ:** „Text“ in der Menüleiste aufklappen; Screenshot des Menüs mit etwas Rand (⇧⌘4, Rahmen ziehen):
   `mac-reference/screenshots/desktop-glas2-nativ.<hell|dunkel>.png`.
2. **Je Ansicht** (hell alle fünf, dunkel `menu` und `glass`): NewGUI mit der Ansicht starten, Rechtsklick auf „Noch
   nicht geklickt“, so dass das Menü über dem blauen Button liegt; Screenshot ebenso:
   `desktop-glas2-<ansicht>.<hell|dunkel>.png`. Dazu je eine Zeile: Scheint das Blau des Buttons durch? Verwischt?
   Heller, dunkler oder gleich wie das native Menü? Ecken rund, ohne eckigen Rest? Text gut lesbar? Schatten?
3. **Am nächsten:** Welche Ansicht kommt dem nativen Menü hell und dunkel am nächsten, und was weicht noch ab?
4. **Bedienen** (mit der besten Ansicht): Ein Eintrag lässt sich wählen („Reset“), das Menü schließt; Klick daneben
   schließt es.

### B Fokusring (hell und dunkel)

Tastaturnavigation einschalten (Systemeinstellungen → Tastatur → Tastaturnavigation) und danach wieder in den alten
Zustand. Im Demo-Fenster oben „Hell“ oder „Dunkel“ passend wählen.

5. **Nativ:** Im „Referenzfenster“ mit Tab auf „Abbrechen“; Screenshot nur des Buttons mit etwas Rand (⇧⌘4, Rahmen):
   `desktop-fokus-button-nativ.<hell|dunkel>.png`. Dann mit Tab ins Textfeld:
   `desktop-fokus-textfeld-nativ.<hell|dunkel>.png`.
6. **NewGUI:** Im NewGUI-Fenster mit Tab auf einen Button der Seite „Bedienelemente“ und ins Textfeld „Name:“, ebenso:
   `desktop-fokus-button.<hell|dunkel>.png`, `desktop-fokus-textfeld.<hell|dunkel>.png`.

### C Ampel unter der Maus (hell und dunkel)

7. **Nativ:** Die Maus über den roten Knopf des „Referenzfensters“ halten (× − + erscheinen), ohne sie zu bewegen ⇧⌘4,
   Leertaste, und mit dem Zeiger noch über dem Knopf aufs Fenster klicken: `desktop-ampel-nativ.<hell|dunkel>.png`.
   Zeigen die Knöpfe im Bild die Symbole? Wenn nicht: „nicht prüfbar“.
8. **NewGUI:** Dasselbe am NewGUI-Fenster: `desktop-ampel.<hell|dunkel>.png`.

Zu jedem Punkt: bestanden oder nicht (bei 1, 2 und 5 bis 8: Screenshot vorhanden), und was der Benutzer sieht. Bei
einem Fehler zusätzlich `desktop-glas2-<punkt>.<hell|dunkel>.png`. Teil B und C nicht auslassen: Sie brauchen nur
Screenshots.

## Bericht

- In `docs/desktop-test-macos.md` oben ein neuer Abschnitt mit Datum: macOS-Version, Stand (`git rev-parse --short
  HEAD` und der des Submoduls), die Punkte je Farbschema mit „bestanden“ oder „fehlgeschlagen“ und Beobachtung, die
  Zeilen „macOS: material …“ je Ansicht, bei 2 und 3 der Vergleich mit dem nativen Menü; bei 5 bis 8 die Namen der
  Screenshots.
- Die Screenshots mit in den PR; alle liegen in `mac-reference/screenshots/`.
- Ein PR gegen `main` auf einem eigenen Branch, z. B. `docs/desktop-test-macos-glas-2`.

## Regeln

- **Keine Änderungen** an `src/`, `external/NewGUI`, `tools/`, Tests oder Workflows.
- **Staging:** Dateien einzeln stagen, kein `git add -A` oder `git add .`.
- **Sprache:** Bericht, Commit-Message und PR-Text auf Deutsch.
- **Nicht raten:** Was sich nicht beobachten lässt, ist „nicht prüfbar (Grund)“.
