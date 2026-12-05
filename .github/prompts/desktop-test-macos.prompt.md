---
description: Den macOS-Look auf einem echten macOS-26-Desktop prüfen, kurz - Menü ohne dunklen Außenrand (nach NewGUI #326), breiterer Fokusring, Ampel-Symbole zum Ausmessen
mode: agent
---

# Den macOS-Look auf dem Desktop prüfen (kurz)

## Ziel

Der Durchgang vom 2026-12-05 (Kurzdurchgang 6, `docs/desktop-test-macos.md`) ergab:

- **Dunkle Linie um das Menü:** Um das Menü von NewGUI lag eine dunkle, scharfe Linie. Es war Haikus 1-Pixel-Rahmen um
  Popups. NewGUI #326 lässt ihn weg, wo der Look Menüs rundet.
- **Fokusring:** macOS' Fokusring ist 3,5 pt breit, der des Looks war 2 pt. Er ist jetzt wie bei macOS. Buttons und
  Textfelder haben dafür etwas mehr Platz um sich herum.
- **Ampel:** Die Symbole × − + erscheinen in NewGUI. Für das Ausmessen fehlt ein Screenshot der Ampel aus der Nähe.

Dieser Durchgang prüft das. Das Ergebnis ist ein kurzer Bericht, **keine Änderung am Code**. Findest du einen Fehler,
beschreibe ihn genau (was, wo, wie reproduzierbar); repariere ihn nicht.

## Mit dem Benutzer reden

Der Benutzer sitzt am Mac und macht Klicks, Mausbewegungen und Screenshots; du baust, startest, legst die Screenshots
ab und schreibst den Bericht. Er sieht nur deine Nachrichten, nicht diesen Prompt. Deshalb:

- **Die Texte unten wörtlich nehmen.** Zu jedem Schritt steht unter „Sag:“ der Text für den Benutzer. Schick ihn so
  (Platzhalter in `<…>` ersetzen), formuliere ihn nicht um und fasse nicht mehrere Schritte zusammen.
- **Ein Schritt je Nachricht**, dann auf die Antwort warten.
- **Programme und Fenster** immer so nennen, wie der Benutzer sie sieht:

  | Name in den Texten | Was der Benutzer sieht | Was es ist |
  | --- | --- | --- |
  | **NewGUI-Fenster** | Fenster mit dem Titel „NewGUI“, darin „Noch nicht geklickt“ und ein blauer Button „Klick mich“; ist es vorne, steht oben links in der Menüleiste „ngui_example_button“ | `ngui_example_button`, von dir gestartet |
  | **Referenzfenster** | Fenster mit dem Titel „Referenzfenster“ (Buttons „Hell“ und „Dunkel“, „OK“, „Abbrechen“, „Textfeld“); dahinter ein Fenster „Hintergrund“ mit bunten Streifen; Menüleiste „mac-reference-demo“ | natives Demo, `tools/mac-reference/demo.sh` |
  | **Systemeinstellungen** | die App „Systemeinstellungen“ | |

  Läuft ein Programm gerade nicht, das ein Text nennt, starte es vorher. Wo ein Fenster vorne sein muss, beginnt der
  Text mit einem Klick in seine Titelleiste.
- **Screenshots:** Jeder Text mit Screenshot nennt unter „Auf dem Bild“, was zu sehen sein muss und was nicht. Er
  bittet den Benutzer, das vor dem Auslösen zu prüfen. ⇧⌘4 speichert unter einem Namen von macOS; **den Namen vergibst
  du**: Danach die neueste Bilddatei im Ablageort von macOS suchen (`defaults read com.apple.screencapture location`,
  sonst `~/Desktop`; `ls -t <Ort>/*.png | head -1`), nach `mac-reference/screenshots/<Name>` verschieben und dem
  Benutzer den Namen sagen. macOS legt die Datei erst ab, wenn das kleine Vorschaubild unten rechts verschwunden ist;
  deshalb fragt jeder Text, ob es weg ist. Fehlt die Datei: einmal nachfragen, sonst „Screenshot fehlt“.
- **Prüf jeden Screenshot selbst**, bevor du weitergehst: Öffne die Datei und sieh nach, ob darauf ist, was „Auf dem
  Bild“ verlangt (etwa: der richtige Button hat den blauen Rahmen). Wenn nicht: sag dem Benutzer, was fehlt, und
  wiederhole den Schritt einmal.
- **Unklare Antwort:** Antwortet er knapp („passt“, „ok“) auf eine Frage mit mehreren Teilen, frag genau einmal nach,
  Teil für Teil, mit den Antwortmöglichkeiten aus dem Text. Bleibt es unklar: „nicht prüfbar (Antwort unklar)“.
- **Versteht er etwas nicht**, erkläre es mit dem, was er auf dem Bildschirm sieht, nicht mit Begriffen aus diesem
  Prompt.

## Vorbereitung

- **macOS-Version:** `sw_vers -productVersion` muss mit `26.` beginnen; sonst anhalten und melden.
- **Repository:** auf `main`, mit Submodul (`git submodule update --init`), `VCPKG_ROOT` gesetzt (siehe `README.md`).
- **Stand:** `git -C external/NewGUI log --oneline -20` muss den Merge von NewGUI #326 zeigen; sonst anhalten und
  melden.
- **Ohne Freigaben:** „Bildschirmaufnahme“ und „Bedienungshilfen“ lassen sich auf diesem Mac nicht einschalten. Benutze
  weder `screencapture` noch simulierte Klicks und frag nicht danach.
- **Tastaturnavigation** (für Teil B): `defaults read -g AppleKeyboardUIMode` lesen und den Wert merken (fehlt der
  Schlüssel: „nicht gesetzt“). Ist er nicht 2 oder 3:

  > Sag: „Bitte öffne die **Systemeinstellungen**, links ‚Tastatur‘, und schalte rechts oben ‚Tastaturnavigation‘ ein.
  > Damit kann man mit der Tabulatortaste auch Buttons ansteuern; ich brauche das für Screenshots. Am Ende schalten wir
  > es wieder aus. Sag mir ‚erledigt‘, wenn der Schalter an ist.“

  Danach erneut lesen; erst bei 2 oder 3 weiter.

## Bauen

1. Den Look als Plugin: `cmake --preset ci && cmake --build --preset ci --target maclook_plugin`; das Plugin liegt dann
   in `build/ci/src/` (sonst `find build/ci -name 'ngui-look-mac*'`).
2. NewGUIs Beispielprogramm: `cd external/NewGUI && cmake --preset skia && cmake --build --preset skia --target
   ngui_example_button` (Ort mit `find build -name ngui_example_button -type f`).
3. Das native Demo für Teil B: `tools/mac-reference/demo.sh`; erst in Teil B starten.

Schlägt ein Build fehl: Fehlermeldung in den Bericht, anhalten und dem Benutzer sagen, was fehlt.

## Ablauf

Erst Teil A, B, C **hell**, dann A, B, C **dunkel**.

**Erscheinungsbild** vor dem hellen Lauf (vor dem dunklen ebenso mit „Dunkel“):

> Sag: „Bitte öffne die **Systemeinstellungen**, links ‚Erscheinungsbild‘, und wähle rechts ‚Hell‘. Sag ‚erledigt‘,
> wenn es umgestellt ist.“

**NewGUI-Fenster starten**; hell:

```sh
NGUI_LOOK_PATH=<Verzeichnis des Plugins> NGUI_CONTROL_LOOK=mac NGUI_WINDOW_FRAMES=look \
NGUI_COLOR_SCHEME=light <Pfad>/ngui_example_button
```

Dunkel mit `NGUI_COLOR_SCHEME=dark`, nachdem du das helle beendet hast.

**Fenster hinschieben** (nach jedem Start):

> Sag: „Es ist das **NewGUI-Fenster** aufgegangen (Titel ‚NewGUI‘, mit dem blauen Button ‚Klick mich‘). Bitte zieh es
> an seiner Titelleiste nach oben links, bis der blaue Button direkt unter dem Wort ‚ngui_example_button‘ oben links in
> der Menüleiste liegt. Das Fenster darf dabei links über den Bildschirmrand hinausragen. Danach das Fenster bitte
> nicht mehr verschieben. Sag ‚erledigt‘, wenn es liegt.“

## A Menü ohne dunklen Außenrand

**A1 Menü:**

> Sag: „Klick im **NewGUI-Fenster** mit der rechten Maustaste (oder tipp mit zwei Fingern) auf den Text **‚Noch nicht
> geklickt‘**. Es geht ein kleines Menü mit ‚Zurücksetzen‘ und ‚Über‘ auf. Lass es offen.
>
> Auf dem Bild: dieses kleine Menü ganz, mit etwas Platz rundherum, und ein Stück vom blauen Button unter ihm.
>
> Wenn das so aussieht: ⇧⌘4 und einen Rahmen um das Menü ziehen. Lass das Menü danach offen. Sag ‚erledigt‘, wenn das
> Vorschaubild unten rechts weg ist.“

Datei: `desktop-glas4.<hell|dunkel>.png`.

**A2 Rand:**

> Sag: „Hat das kleine Menü außen herum noch eine **dunkle, scharfe Linie** wie ein Bilderrahmen? Zum Vergleich: Klick
> danach oben links in der Menüleiste auf ‚ngui_example_button‘; das Menü dort hat keine. **Ja oder nein**? Danach
> Esc, damit beide Menüs zugehen.“

## B Fokusring

Der Fokusring ist der blaue Rahmen um das Bedienelement, das gerade Tastatureingaben bekommt.

**B1 Button im NewGUI-Fenster:**

> Sag: „Klick in die Titelleiste des **NewGUI-Fensters**, dann einmal auf eine leere Stelle im Fenster. Drück danach
> mehrmals die **Tabulatortaste** (⇥), bis der blaue Button **‚Klick mich‘** einen Rahmen hat (der Rahmen wandert bei
> jedem Druck weiter; mit ⇧⇥ geht es zurück).
>
> Auf dem Bild: nur der Button ‚Klick mich‘ mit etwas Platz rundherum, **mit** dem Rahmen um ihn. Kein anderes Element
> darf den Rahmen haben.
>
> Dann ⇧⌘4 und Rahmen um den Button; sag ‚erledigt‘, wenn das Vorschaubild weg ist. Kommt nach etwa 20-mal Tab kein
> Rahmen an ‚Klick mich‘: Sag mir, welches Element zuletzt einen Rahmen hatte.“

Datei: `desktop-fokus2-button.<hell|dunkel>.png`. Prüf das Bild: Hat „Klick mich“ den Rahmen? Im letzten Durchgang
hatte hell stattdessen „Option 12“ den Rahmen.

**B2 Textfeld im NewGUI-Fenster:**

> Sag: „Jetzt im **NewGUI-Fenster** in das Eingabefeld rechts von **‚Name:‘** klicken (weiter unten im Fenster, unter
> ‚Konto‘).
>
> Auf dem Bild: nur dieses Feld mit etwas Platz rundherum, mit seinem blauen Rahmen.
>
> Dann ⇧⌘4 und Rahmen um das Feld; sag ‚erledigt‘, wenn das Vorschaubild weg ist.“

Datei: `desktop-fokus2-textfeld.<hell|dunkel>.png`.

**B3 Vergleich mit macOS:** `tools/mac-reference/demo.sh` im Hintergrund starten; das NewGUI-Fenster bleibt offen.

> Sag: „Es sind zwei neue Fenster aufgegangen: **‚Hintergrund‘** mit bunten Streifen und davor das
> **‚Referenzfenster‘**. Klick in die Titelleiste des Referenzfensters, dann darin oben links auf ‚<Hell|Dunkel>‘ und
> oben rechts auf **‚Abbrechen‘**. Der Button ‚Abbrechen‘ links in der Mitte bekommt einen blauen Rahmen. Vergleich ihn
> mit dem Rahmen von ‚Klick mich‘ im NewGUI-Fenster von eben: Ist der Rahmen in NewGUI **gleich breit, breiter oder
> schmaler**?“

> Sag: „Klick im **Referenzfenster** oben rechts auf **‚Textfeld‘**. Vergleich den Rahmen um das Feld ‚Textfeld‘ mit dem
> um das Feld ‚Name:‘ im NewGUI-Fenster: **gleich breit, breiter oder schmaler**?“

Nur im dunklen Lauf zusätzlich (dieser Screenshot fehlt noch):

> Sag: „Klick im **Referenzfenster** noch einmal oben rechts auf **‚Abbrechen‘**.
>
> Auf dem Bild: nur der Button ‚Abbrechen‘ mit etwas Platz rundherum, mit dem blauen Rahmen.
>
> Dann ⇧⌘4 und Rahmen um den Button; sag ‚erledigt‘, wenn das Vorschaubild weg ist.“

Datei: `desktop-fokus2-button-nativ.dunkel.png`. Danach das Demo beenden (Prozess beenden).

## C Ampel aus der Nähe

Die Ampel sind die drei runden Knöpfe oben links in einem Fenster (rot, gelb, grün).

**C1 NewGUI-Fenster:**

> Sag: „Bitte kein Menü offen lassen. Halt die Maus über den **roten Knopf** oben links im **NewGUI-Fenster**, bis in
> den drei Knöpfen × − + erscheinen, und lass sie dort.
>
> Auf dem Bild: nur die drei Knöpfe mit etwas Platz rundherum, in ihnen × − +.
>
> Dann, ohne die Maus zu bewegen: ⇧⌘4 und einen Rahmen um die drei Knöpfe ziehen (dabei bewegt sich die Maus; die
> Zeichen bleiben trotzdem meist sichtbar). Sag ‚erledigt‘, wenn das Vorschaubild weg ist.“

Datei: `desktop-ampel3.<hell|dunkel>.png`. Prüf das Bild: Sind × − + zu sehen? Wenn nicht: einmal wiederholen, sonst
„nicht prüfbar (Zeichen verschwinden beim Screenshot)“.

## Zum Schluss

Das NewGUI-Fenster beenden. Hatte `AppleKeyboardUIMode` vor dem Durchgang einen anderen Wert:

> Sag: „Fertig. Bitte schalte in den **Systemeinstellungen** unter ‚Tastatur‘ die ‚Tastaturnavigation‘ wieder aus (so
> war es vorher).“

## Bericht

- In `docs/desktop-test-macos.md` oben ein neuer Abschnitt mit Datum. Darin:
  - macOS-Version;
  - Stand: `git rev-parse --short HEAD` und der des Submoduls;
  - die Schritte je Farbschema mit „bestanden“, „fehlgeschlagen“ oder „nicht prüfbar (Grund)“ und der Antwort des
    Benutzers in seinen Worten;
  - die Namen der Screenshots, und was du beim Prüfen darauf gesehen hast.
- Die Screenshots mit in den PR; alle liegen in `mac-reference/screenshots/`.
- Ein PR gegen `main` auf einem eigenen Branch, z. B. `docs/desktop-test-macos-fokus`.

## Regeln

- **Keine Änderungen** an `src/`, `external/NewGUI`, `tools/`, Tests oder Workflows.
- **Staging:** Dateien einzeln stagen, kein `git add -A` oder `git add .`.
- **Sprache:** Bericht, Commit-Message und PR-Text auf Deutsch.
- **Nicht raten:** Was sich nicht beobachten lässt, ist „nicht prüfbar (Grund)“.
