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

## Mit dem Benutzer reden

Der Benutzer sitzt am Mac und macht Klicks, Mausbewegungen und Screenshots; du baust, startest und schreibst den
Bericht. Er kennt die Fachbegriffe dieses Prompts nicht unbedingt (Material, Hover, Trace, Lichtkante, Fokusring), und
er sieht nur deine Nachrichten, nicht diesen Prompt. Im letzten Durchgang waren manche Fragen nicht zu verstehen.
Deshalb:

- **Die Texte unten wörtlich nehmen.** Zu jedem Schritt steht unter „Sag:“ der Text für den Benutzer. Schick ihn so
  (Platzhalter in `<…>` ersetzen), formuliere ihn nicht um und fasse nicht mehrere Schritte zusammen.
- **Ein Schritt je Nachricht**, dann auf die Antwort warten.
- **Unklare Antwort:** Antwortet er knapp („passt“, „ok“) auf eine Frage mit mehreren Teilen, frag genau einmal nach,
  Teil für Teil, mit den Antwortmöglichkeiten aus dem Text. Bleibt es unklar: „nicht prüfbar (Antwort unklar)“.
- **Versteht er etwas nicht**, erkläre es mit dem, was er auf dem Bildschirm sieht (welches Fenster, wo darin, wie es
  aussieht), nicht mit Begriffen aus diesem Prompt.
- **Eigene Fragen** (etwa bei einem Fehler) genauso: wo genau, was tun, worauf achten, und die möglichen Antworten.

## Vorbereitung

- **macOS-Version:** `sw_vers -productVersion` muss mit `26.` beginnen; sonst anhalten und melden.
- **Repository:** auf `main`, mit Submodul (`git submodule update --init`), `VCPKG_ROOT` gesetzt (siehe `README.md`).
- **Stand:** `git -C external/NewGUI log --oneline -20` muss den Merge von NewGUI #325 zeigen; sonst anhalten und
  melden.
- **Ohne Freigaben:** „Bildschirmaufnahme“ und „Bedienungshilfen“ lassen sich auf diesem Mac nicht einschalten. Benutze
  weder `screencapture` noch simulierte Klicks und frag nicht danach.
- **Tastaturnavigation** (für Teil B): `defaults read -g AppleKeyboardUIMode` lesen und den Wert merken (fehlt der
  Schlüssel: „nicht gesetzt“). Ist er nicht 2 oder 3:

  > Sag: „Bitte öffne Systemeinstellungen → Tastatur und schalte oben ‚Tastaturnavigation‘ ein. Damit kann man mit
  > der Tabulatortaste auch Buttons ansteuern; ich brauche das für Screenshots. Am Ende schalten wir es wieder aus.
  > Sag mir ‚erledigt‘, wenn der Schalter an ist.“

  Danach erneut lesen; erst bei 2 oder 3 weiter.

## Bauen

1. Den Look als Plugin: `cmake --preset ci && cmake --build --preset ci --target maclook_plugin`; das Plugin liegt dann
   in `build/ci/src/` (sonst `find build/ci -name 'ngui-look-mac*'`).
2. NewGUIs Beispielprogramm: `cd external/NewGUI && cmake --preset skia && cmake --build --preset skia --target
   ngui_example_button` (Ort mit `find build -name ngui_example_button -type f`).
3. Das native Demo-Fenster für Teil B: `tools/mac-reference/demo.sh` (baut mit `swiftc`, siehe
   `tools/mac-reference/README.md`); erst starten, wenn die Tastaturnavigation an ist.

Schlägt ein Build fehl: Fehlermeldung in den Bericht, anhalten und dem Benutzer sagen, was fehlt.

## Starten

**Ohne** `NGUI_MATERIAL`; hell:

```sh
NGUI_TRACE_FRAME=1 NGUI_LOOK_PATH=<Verzeichnis des Plugins> NGUI_CONTROL_LOOK=mac \
NGUI_WINDOW_FRAMES=look NGUI_COLOR_SCHEME=light <Pfad>/ngui_example_button 2> /tmp/ngui-hell.txt
```

Dunkel mit `NGUI_COLOR_SCHEME=dark` und `/tmp/ngui-dunkel.txt`. Erst alle Teile hell, dann alle dunkel. Vor dem
hellen Lauf:

> Sag: „Bitte stell in Systemeinstellungen → Erscheinungsbild auf ‚Hell‘. Sag ‚erledigt‘, wenn es umgestellt ist.“

Vor dem dunklen ebenso mit „Dunkel“. Nach dem ersten Menü (Schritt A2) steht in der Datei eine Zeile „macOS: material
…“; sie muss `NSGlassEffectView (glass)` nennen und gehört in den Bericht.

**Fenster hinschieben** (nach dem Start, je Farbschema einmal):

> Sag: „Es ist ein Fenster ‚NewGUI‘ aufgegangen. Bitte zieh es an seiner Titelleiste nach oben links, bis der blaue
> Button ‚Klick mich‘ direkt unter dem Wort ‚ngui_example_button‘ oben in der Menüleiste liegt (links neben ‚Datei‘).
> Das Fenster darf dabei links über den Bildschirmrand hinausragen. Danach das Fenster nicht mehr verschieben. Sag
> ‚erledigt‘, wenn es liegt.“

## A Menüs aus Glas (hell, dann dunkel)

**A1 Natives Menü:**

> Sag: „Bitte klick oben in der Menüleiste auf ‚ngui_example_button‘. Es klappt ein Menü auf, das über dem blauen
> Button liegt. Mach davon einen Screenshot: ⇧⌘4 drücken, dann einen Rahmen um das ganze Menü ziehen, mit etwas Platz
> rundherum. Speichere ihn als ‚desktop-glas3-nativ.<hell|dunkel>.png‘. Dann Esc drücken, damit das Menü zugeht. Sag
> ‚erledigt‘.“

**A2 NewGUI-Menü:**

> Sag: „Jetzt das Menü von NewGUI: Bitte klick mit der rechten Maustaste (oder tipp mit zwei Fingern) auf den Text
> ‚Noch nicht geklickt‘ im NewGUI-Fenster. Es geht ein kleines Menü mit ‚Zurücksetzen‘ und ‚Über‘ auf. Es soll
> teilweise über dem blauen Button liegen; wenn nicht, Esc und etwas weiter links auf den Text klicken. Mach davon
> genauso einen Screenshot: ‚desktop-glas3.<hell|dunkel>.png‘. Lass das Menü danach offen und sag ‚erledigt‘.“

**A3 Vergleich**, eine Frage je Nachricht, das NewGUI-Menü noch offen:

> Sag: „Vergleich mit dem Menü von eben (das von ‚ngui_example_button‘): Ist das NewGUI-Menü **heller, dunkler oder
> gleich hell**?“

> Sag: „Unter beiden Menüs liegt der blaue Button. Scheint das Blau beim NewGUI-Menü **stärker, schwächer oder gleich
> stark** durch?“

> Sag: „Hat das NewGUI-Menü außen herum eine **dunkle, scharfe Linie** wie ein Bilderrahmen? (Das native Menü hat
> keine.) **Ja oder nein**?“

> Sag: „Der Schatten um das Menü: Ist er **weich und blass** wie beim nativen Menü, oder **dunkler bzw. schärfer**?“

> Sag: „Siehst du an den runden Ecken des NewGUI-Menüs oder in seinem Schatten **eckige Stellen**, oder einen
> **dunklen Streifen innen im Menü** am Rand entlang? **Ja (wo?) oder nein**?“

Nur im dunklen Lauf zusätzlich:

> Sag: „Beim nativen Menü sieht man innen am Rand eine **feine helle Linie**. Hat das NewGUI-Menü sie auch? **Ja,
> nein oder schwächer**?“

**A4 Bedienen:**

> Sag: „Bitte klick im NewGUI-Menü auf ‚Zurücksetzen‘. Geht das Menü zu? Dann öffne es noch einmal wie eben und klick
> daneben ins Fenster. Geht es wieder zu? Bitte antworte mit ‚ja/ja‘, oder was anders war.“

## B Fokusring (es fehlen: nativ hell, NewGUI hell und dunkel)

Der Fokusring ist der blaue Rahmen um das Bedienelement, das gerade Tastatureingaben bekommt.

**B1 Nativ, nur im hellen Lauf:** `tools/mac-reference/demo.sh` starten.

> Sag: „Es sind zwei Fenster aufgegangen: ‚Hintergrund‘ mit bunten Streifen und davor ‚Referenzfenster‘. Klick im
> Referenzfenster oben links auf ‚Hell‘. Rechts daneben steht ‚Abbrechen | Textfeld‘ und darunter eine kleine Zeile:
> Steht dort **‚Tastaturnavigation an‘** oder in Rot **‚aus‘**?“

Bei „aus“ zurück zur Vorbereitung (Tastaturnavigation), dann das Demo-Fenster neu starten.

> Sag: „Klick oben rechts im Referenzfenster auf **‚Abbrechen‘**. Dann sollte der Button ‚Abbrechen‘ (links in der Mitte,
> neben ‚OK‘) einen **blauen Rahmen** bekommen. Ist er da? Wenn ja: Screenshot nur dieses Buttons mit etwas Platz
> rundherum (⇧⌘4, Rahmen ziehen) als ‚desktop-fokus-button-nativ.hell.png‘.“

> Sag: „Jetzt oben rechts auf **‚Textfeld‘**. Das Feld ‚Textfeld‘ unten links bekommt einen blauen Rahmen. Screenshot
> davon genauso als ‚desktop-fokus-textfeld-nativ.hell.png‘.“

Danach das Demo-Fenster beenden (⌘Q im Demo-Fenster oder den Prozess beenden).

**B2 NewGUI, hell und dunkel:**

> Sag: „Bitte klick ins NewGUI-Fenster auf eine leere Stelle, dann drück mehrmals die **Tabulatortaste** (⇥), bis der
> Button **‚Klick mich‘** einen blauen Rahmen hat. Screenshot nur dieses Buttons mit etwas Platz als
> ‚desktop-fokus-button.<hell|dunkel>.png‘. Kommt nach etwa 15-mal Tab kein Rahmen an ‚Klick mich‘: Sag mir, welches
> Element zuletzt einen Rahmen hatte.“

> Sag: „Jetzt bitte in das Eingabefeld rechts von **‚Name:‘** klicken. Hat es einen blauen Rahmen? Screenshot davon als
> ‚desktop-fokus-textfeld.<hell|dunkel>.png‘.“

## C Ampel unter der Maus (hell und dunkel)

Die Ampel sind die drei runden Knöpfe oben links im Fenster (rot, gelb, grün). Bei macOS erscheinen darin × − +,
sobald die Maus darüber ist.

**C1 Live:**

> Sag: „Bitte keine Menüs offen lassen. Fahr mit der Maus von unten in den **roten Knopf** oben links im
> NewGUI-Fenster, beweg sie dort ein ganz kleines bisschen und lass sie dann still liegen. Erscheint im roten Knopf
> ein **×** (und im gelben ein −, im grünen ein +)? **Ja, nein, oder nur kurz**?“

> Sag: „Und wenn du die Maus wieder aus den Knöpfen herausbewegst: Verschwinden die Zeichen? **Ja oder nein**?“

**C2 Spur:** `grep -E 'hover|window system' /tmp/ngui-<hell|dunkel>.txt | tail -30` in den Bericht. Fehlt jede Zeile
„hover“, das ausdrücklich vermerken. (Nichts den Benutzer fragen.)

**C3 Screenshot**, nur wenn die Zeichen in C1 erschienen:

> Sag: „Bitte halt die Maus wieder über dem roten Knopf, bis × − + zu sehen sind. Dann, ohne die Maus zu bewegen:
> ⇧⌘4, dann die **Leertaste** (der Zeiger wird zur Kamera), dann klicken (der Zeiger ist dabei noch über dem roten
> Knopf, das nimmt das NewGUI-Fenster auf). Speichern als ‚desktop-ampel2.<hell|dunkel>.png‘. Sind auf dem Bild × − +
> zu sehen? **Ja oder nein**?“

## Zum Schluss

Hatte `AppleKeyboardUIMode` vor dem Durchgang einen anderen Wert:

> Sag: „Fertig. Bitte schalte in Systemeinstellungen → Tastatur die ‚Tastaturnavigation‘ wieder aus (so war es
> vorher).“

## Bericht

- In `docs/desktop-test-macos.md` oben ein neuer Abschnitt mit Datum. Darin:
  - macOS-Version;
  - Stand: `git rev-parse --short HEAD` und der des Submoduls;
  - die Schritte je Farbschema mit „bestanden“, „fehlgeschlagen“ oder „nicht prüfbar (Grund)“ und der Antwort des
    Benutzers in seinen Worten;
  - die Zeile „macOS: material …“;
  - bei C2 die Trace-Zeilen;
  - die Namen der Screenshots.
- Die Screenshots mit in den PR; alle liegen in `mac-reference/screenshots/`.
- Ein PR gegen `main` auf einem eigenen Branch, z. B. `docs/desktop-test-macos-glas-3`.

## Regeln

- **Keine Änderungen** an `src/`, `external/NewGUI`, `tools/`, Tests oder Workflows.
- **Staging:** Dateien einzeln stagen, kein `git add -A` oder `git add .`.
- **Sprache:** Bericht, Commit-Message und PR-Text auf Deutsch.
- **Nicht raten:** Was sich nicht beobachten lässt, ist „nicht prüfbar (Grund)“.
