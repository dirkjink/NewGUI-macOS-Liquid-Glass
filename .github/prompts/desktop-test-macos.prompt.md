---
description: Den macOS-Look auf einem echten macOS-26-Desktop prüfen, kurz - Menüs aus macOS' Glasmaterial (nach NewGUI #323), Fokusring und Ampel unter der Maus messen
mode: agent
---

# Den macOS-Look auf dem Desktop prüfen (kurz)

## Ziel

Geöffnete Menüs des Looks sind jetzt aus macOS' eigenem Material (NewGUI #323, `NSVisualEffectView` mit dem
Menü-Material hinter dem Popup): Was hinter dem Menü liegt, scheint verwischt durch, und den Schatten wirft macOS
statt des Looks. Bisher war das Menü deckend in der gemessenen Farbe. Der Look legt noch keine Tönung über das
Material; ob das Menü so wie ein natives aussieht, soll dieser Durchgang zeigen (Teil A).

Dazu zwei Messungen an nativen Fenstern, die das Referenzwerkzeug nicht rendern kann (`docs/mac-look-masse.md`,
„Weiter offen“): die Breite des Fokusrings (Teil B) und die Symbole der Ampel unter der Maus (Teil C). Beides nur
Screenshots, ausgemessen wird später.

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

Daneben das native Demo-Fenster des Referenzwerkzeugs: `tools/mac-reference/demo.sh` (baut mit `swiftc`, siehe
`tools/mac-reference/README.md`). Es zeigt ein Fenster „Hintergrund“ mit bunten Streifen und weißen Balken und darüber
das „Referenzfenster“ mit nativen Controls; dort oben „Hell“ oder „Dunkel“ passend zum Lauf wählen. Ein Rechtsklick auf
die Streifen öffnet ein natives Menü über ihnen.

## Prüfen

### A Menüs aus Glas (hell und dunkel)

1. **Durchscheinend:** Das NewGUI-Fenster so verkleinern und über das Fenster „Hintergrund“ legen, dass sich das Menü
   eines Popup-Buttons auf der Seite „Bedienelemente“ (etwa „Skalenstriche:“) zum großen Teil über die Streifen öffnet,
   und es öffnen. Erwartet: Die Streifen scheinen verwischt durch das Menü; die Einträge sind gut lesbar. Screenshot
   des Menüs mit den Streifen um es herum (⇧⌘4 und einen Rahmen ziehen):
   `mac-reference/screenshots/desktop-glas.<hell|dunkel>.png`.
2. **Form:** Das Material hat dieselben runden Ecken wie das Menü (kein eckiger Rest an den Ecken), der feine Rand
   liegt darauf, die gewählte Zeile ist ein blaues, gerundetes Feld wie bisher.
3. **Schatten:** Um das Menü liegt ein weicher Schatten (jetzt der von macOS). Kein dunkler Streifen im Menü selbst.
4. **Vergleich:** Rechtsklick auf die Streifen öffnet das native Menü (Erster, Zweiter, Dritter) über denselben
   Streifen. Screenshot ebenso: `desktop-glas-nativ.<hell|dunkel>.png`. Beschreibe: Ist das native Menü heller,
   dunkler oder gleich? Mehr oder weniger durchscheinend? Gleich stark verwischt? Rand und Schatten gleich?
5. **Bedienen:** Ein Eintrag lässt sich wählen, das Menü schließt, die Auswahl des Popup-Buttons ändert sich; Klick
   daneben schließt es. Wie bisher.

### B Fokusring (hell und dunkel)

Tastaturnavigation einschalten (Systemeinstellungen → Tastatur → Tastaturnavigation) und danach wieder in den alten
Zustand.

6. **Nativ:** Im Referenzfenster mit Tab auf „Abbrechen“; Screenshot nur des Buttons mit etwas Rand (⇧⌘4, Rahmen):
   `desktop-fokus-button-nativ.<hell|dunkel>.png`. Dann mit Tab ins Textfeld:
   `desktop-fokus-textfeld-nativ.<hell|dunkel>.png`.
7. **NewGUI:** Im NewGUI-Fenster mit Tab auf einen Button der Seite „Bedienelemente“ und ins Textfeld für den Namen,
   ebenso: `desktop-fokus-button.<hell|dunkel>.png`, `desktop-fokus-textfeld.<hell|dunkel>.png`.

### C Ampel unter der Maus (hell und dunkel)

8. **Nativ:** Die Maus über den roten Knopf des Referenzfensters halten (× − + erscheinen), ohne sie zu bewegen ⇧⌘4,
   Leertaste, und mit dem Zeiger noch über dem Knopf aufs Fenster klicken: `desktop-ampel-nativ.<hell|dunkel>.png`.
   Zeigen die Knöpfe im Bild die Symbole? Wenn nicht: „nicht prüfbar“.
9. **NewGUI:** Dasselbe am NewGUI-Fenster: `desktop-ampel.<hell|dunkel>.png`.

Zu jedem Punkt: bestanden oder nicht (bei 6 bis 9: Screenshot vorhanden), und was der Benutzer sieht. Bei einem Fehler
zusätzlich `desktop-glas-<punkt>.<hell|dunkel>.png`.

## Bericht

- In `docs/desktop-test-macos.md` oben ein neuer Abschnitt mit Datum: macOS-Version, Stand (`git rev-parse --short
  HEAD` und der des Submoduls), die Punkte je Farbschema mit „bestanden“ oder „fehlgeschlagen“ und Beobachtung, bei 4
  der Vergleich mit dem nativen Menü; bei 6 bis 9 die Namen der Screenshots.
- Die Screenshots mit in den PR.
- Ein PR gegen `main` auf einem eigenen Branch, z. B. `docs/desktop-test-macos-glas`. Alle Screenshots liegen in
  `mac-reference/screenshots/`.

## Regeln

- **Keine Änderungen** an `src/`, `external/NewGUI`, `tools/`, Tests oder Workflows.
- **Staging:** Dateien einzeln stagen, kein `git add -A` oder `git add .`.
- **Sprache:** Bericht, Commit-Message und PR-Text auf Deutsch.
- **Nicht raten:** Was sich nicht beobachten lässt, ist „nicht prüfbar (Grund)“.
