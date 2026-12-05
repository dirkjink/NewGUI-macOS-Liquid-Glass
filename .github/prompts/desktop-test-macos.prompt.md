---
description: Den macOS-Look auf einem echten macOS-26-Desktop prüfen, kurz - Menüs aus Glas mit Tönung, Rand und Schatten des Looks (nach NewGUI #325), Fokusring, Ampel unter der Maus
mode: agent
---

# Den macOS-Look auf dem Desktop prüfen (kurz)

## Ziel

Der Durchgang vom 2026-12-05 (Kurzdurchgang 5, `docs/desktop-test-macos.md`) verglich die Ansichten des Materials
hinter Menüs mit macOS' nativem Menü. Daraus folgte:

- `NSGlassEffectView` („glass“) ist jetzt die Voreinstellung (NewGUI #325), ohne `NGUI_MATERIAL`.
- Der Look legt eine Tönung darüber: hell etwas dunkler, dunkel etwas heller.
- Den Schatten zeichnet wieder der Look, nur neben dem Menü. Der Schatten des Fenstersystems hatte einen dunklen Rand,
  den macOS' Menüs nicht haben.
- Der Rand des Menüs hat dunkel jetzt eine helle Lichtkante wie macOS.

Teil A prüft das gegen ein natives Menü über derselben Stelle.

Aus dem letzten Durchgang fehlen noch:

- **Teil B:** Screenshots des Fokusrings: nativ hell, NewGUI hell und dunkel.
- **Teil C:** Bei der Ampel blieb offen, ob die Symbole × − + in NewGUIs Fenster live fehlen oder nur beim Screenshot.
  Dazu protokolliert NewGUI jetzt den Teil des Rahmens unter der Maus (Zeilen „hover …“).

Das Ergebnis ist ein kurzer Bericht, **keine Änderung am Code**. Findest du einen Fehler, beschreibe ihn genau (was,
wo, wie reproduzierbar); repariere ihn nicht.

## Vorbereitung

- **macOS-Version:** `sw_vers -productVersion` muss mit `26.` beginnen; sonst anhalten und melden.
- **Repository:** auf `main`, mit Submodul (`git submodule update --init`), `VCPKG_ROOT` gesetzt (siehe `README.md`).
- **Stand:** `git -C external/NewGUI log --oneline -20` muss den Merge von NewGUI #325 zeigen; sonst anhalten und
  melden.
- **Ohne Freigaben:** „Bildschirmaufnahme“ und „Bedienungshilfen“ lassen sich auf diesem Mac nicht einschalten. Benutze
  weder `screencapture` noch simulierte Klicks und frag nicht danach. Klicks und Mausbewegungen macht der Benutzer: Sag
  ihm Schritt für Schritt, was er tun soll und wohin, und frag nach jedem Schritt, was er sieht. Screenshots macht er
  mit ⇧⌘4 unter dem Namen, den du ihm nennst. Bauen, Starten und Bericht machst du.
- **Zwischen den Schritten:** Kein Menü offen lassen. Ein offenes Menü der Menüleiste hält die Maus fest; Hover und
  Screenshots stimmen dann nicht.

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
dunklen auf „Dunkel“ stellen, damit das native Menü passt. **Ohne** `NGUI_MATERIAL`:

```sh
NGUI_TRACE_FRAME=1 NGUI_LOOK_PATH=<Verzeichnis des Plugins> NGUI_CONTROL_LOOK=mac \
NGUI_WINDOW_FRAMES=look NGUI_COLOR_SCHEME=light <Pfad>/ngui_example_button 2> /tmp/ngui-hell.txt
```

Dunkel mit `NGUI_COLOR_SCHEME=dark` und `/tmp/ngui-dunkel.txt`. Nach dem ersten Öffnen eines Menüs steht in der Datei
eine Zeile „macOS: material …“; sie muss `NSGlassEffectView (glass)` nennen und gehört in den Bericht.

**Die Stelle:** wie im letzten Durchgang. Das NewGUI-Fenster so weit nach oben links schieben (notfalls teils über den
linken Bildschirmrand), dass der blaue Button „Klick mich“ unter dem Menü des Programmnamens in der Menüleiste
(„ngui_example_button“) liegt. Klappt man dieses Menü auf, liegt es über der Beschriftung „Noch nicht geklickt“ und
dem blauen Button. Das NewGUI-Menü ist das Kontextmenü dieser Beschriftung: Zwei-Finger-Tipp bzw. Rechtsklick auf
„Noch nicht geklickt“. Es öffnet sich unter dem Zeiger und liegt dann ebenfalls über dem blauen Button. Das Fenster
zwischen hell und dunkel nicht verschieben.

## Prüfen

### A Menüs aus Glas (hell und dunkel)

1. **Nativ:** Das Menü des Programmnamens aufklappen; Screenshot des Menüs mit etwas Rand (⇧⌘4, Rahmen ziehen):
   `mac-reference/screenshots/desktop-glas3-nativ.<hell|dunkel>.png`. Danach mit Esc schließen.
2. **NewGUI:** Kontextmenü von „Noch nicht geklickt“ öffnen, so dass es über dem blauen Button liegt; Screenshot
   ebenso: `desktop-glas3.<hell|dunkel>.png`. Danach Esc.
3. **Vergleich:** Frag den Benutzer, je eine Zeile:
   - **Helligkeit:** Ist das NewGUI-Menü heller, dunkler oder gleich wie das native?
   - **Durchschein:** Scheint das Blau des Buttons ähnlich stark durch?
   - **Rand:** Hat das NewGUI-Menü noch einen dunklen, harten Rand außen herum? Das native hat keinen.
   - **Schatten:** Ist der Schatten weich wie beim nativen?
   - **Ecken:** Gibt es am Schatten oder an den Ecken eckige Reste oder einen Streifen auf dem Glas?
   - **Lichtkante (dunkel):** Zeigt das Menü innen am Rand eine helle Lichtkante wie das native?
4. **Bedienen:** Einen Eintrag wählen („Zurücksetzen“), das Menü schließt; Klick daneben schließt es.

### B Fokusring (es fehlen: nativ hell, NewGUI hell und dunkel)

Tastaturnavigation einschalten (Systemeinstellungen → Tastatur → Tastaturnavigation) und danach wieder in den alten
Zustand. Ohne sie nimmt ein Button unter macOS keinen Fokus; im letzten Durchgang bekam „Abbrechen“ deshalb keinen.
Prüfen mit `defaults read -g AppleKeyboardUIMode` (2 oder 3: an). Das Demo-Fenster **danach** starten (oder neu
starten). Im „Referenzfenster“ oben „Hell“ wählen; darunter rechts steht „Tastaturnavigation an“, sonst in Rot „aus“.

5. **Nativ hell:** Im „Referenzfenster“ oben rechts „Abbrechen“ klicken (das setzt den Fokus auf den Button, ohne
   Tab); Screenshot nur des Buttons mit etwas Rand (⇧⌘4, Rahmen): `desktop-fokus-button-nativ.hell.png`. Dann oben
   rechts „Textfeld“: `desktop-fokus-textfeld-nativ.hell.png`. Hat der Button trotz „Tastaturnavigation an“ keinen
   Ring: so vermerken.
6. **NewGUI hell und dunkel:** Im NewGUI-Fenster mit Tab auf einen Button der Seite „Bedienelemente“ und ins
   Textfeld „Name:“, ebenso: `desktop-fokus-button.<hell|dunkel>.png`, `desktop-fokus-textfeld.<hell|dunkel>.png`.
   Ist kein Fokusring zu sehen: „kein Ring“ in den Bericht.

### C Ampel unter der Maus (hell und dunkel)

7. **Live, ohne Screenshot:** Der Benutzer fährt mit der Maus von unten in den roten Knopf des NewGUI-Fensters,
   bewegt sie dort ein wenig und lässt sie still. Frag ihn: Erscheinen × − + in den drei Knöpfen? Bleiben sie, solange
   die Maus dort ist? Dasselbe mit dem gelben und dem grünen Knopf.
8. **Trace:** Danach in `/tmp/ngui-<hell|dunkel>.txt` die Zeilen „hover …“ und „window system at …“ dieser
   Bewegung in den Bericht (`grep -E 'hover|window system' /tmp/ngui-hell.txt | tail -30`). Fehlt jede Zeile
   „hover“, das ausdrücklich vermerken.
9. **Screenshot**, nur wenn die Symbole live erscheinen: Maus über dem roten Knopf halten, ⇧⌘4, Leertaste, mit dem
   Zeiger noch über dem Knopf aufs Fenster klicken: `desktop-ampel2.<hell|dunkel>.png`. Fehlen die Symbole im Bild,
   obwohl sie live da waren: so vermerken.

Zu jedem Punkt: bestanden oder nicht (bei 1, 2, 5, 6 und 9: Screenshot vorhanden), und was der Benutzer sieht. Bei
einem Fehler zusätzlich `desktop-glas3-<punkt>.<hell|dunkel>.png`. Teil B und C nicht auslassen.

## Bericht

- In `docs/desktop-test-macos.md` oben ein neuer Abschnitt mit Datum: macOS-Version, Stand (`git rev-parse --short
  HEAD` und der des Submoduls), die Punkte je Farbschema mit „bestanden“ oder „fehlgeschlagen“ und Beobachtung, die
  Zeile „macOS: material …“, bei 3 die Antworten des Benutzers, bei 8 die Trace-Zeilen, die Namen der Screenshots.
- Die Screenshots mit in den PR; alle liegen in `mac-reference/screenshots/`.
- Ein PR gegen `main` auf einem eigenen Branch, z. B. `docs/desktop-test-macos-glas-3`.

## Regeln

- **Keine Änderungen** an `src/`, `external/NewGUI`, `tools/`, Tests oder Workflows.
- **Staging:** Dateien einzeln stagen, kein `git add -A` oder `git add .`.
- **Sprache:** Bericht, Commit-Message und PR-Text auf Deutsch.
- **Nicht raten:** Was sich nicht beobachten lässt, ist „nicht prüfbar (Grund)“.
