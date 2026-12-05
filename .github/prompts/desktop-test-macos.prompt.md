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

Der Benutzer sitzt am Mac und macht Klicks, Mausbewegungen und Screenshots; du baust, startest, legst die Screenshots
ab und schreibst den Bericht. Er sieht nur deine Nachrichten, nicht diesen Prompt, und kennt seine Begriffe nicht
unbedingt. In früheren Durchgängen war manchmal unklar, **welches Programm** gemeint war und **in welchem Zustand**
der Screenshot entstehen sollte. Deshalb:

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
  Benutzer den Namen sagen. macOS legt die Datei erst ab, wenn das kleine Vorschaubild unten rechts verschwunden ist
  (einige Sekunden); deshalb fragt jeder Text, ob es weg ist. Fehlt die Datei: einmal nachfragen, sonst „Screenshot
  fehlt“.
- **Unklare Antwort:** Antwortet er knapp („passt“, „ok“) auf eine Frage mit mehreren Teilen, frag genau einmal nach,
  Teil für Teil, mit den Antwortmöglichkeiten aus dem Text. Bleibt es unklar: „nicht prüfbar (Antwort unklar)“.
- **Versteht er etwas nicht**, erkläre es mit dem, was er auf dem Bildschirm sieht (welches Fenster, wo darin, wie es
  aussieht), nicht mit Begriffen aus diesem Prompt.
- **Eigene Fragen** (etwa bei einem Fehler) genauso: welches Programm, wo genau, was tun, worauf achten, und die
  möglichen Antworten.

## Vorbereitung

- **macOS-Version:** `sw_vers -productVersion` muss mit `26.` beginnen; sonst anhalten und melden.
- **Repository:** auf `main`, mit Submodul (`git submodule update --init`), `VCPKG_ROOT` gesetzt (siehe `README.md`).
- **Stand:** `git -C external/NewGUI log --oneline -20` muss den Merge von NewGUI #325 zeigen; sonst anhalten und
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
3. Das native Demo für Teil B: `tools/mac-reference/demo.sh` baut es mit `swiftc` (siehe
   `tools/mac-reference/README.md`). Erst in Teil B starten.

Schlägt ein Build fehl: Fehlermeldung in den Bericht, anhalten und dem Benutzer sagen, was fehlt.

## Ablauf

Erst Teil A, B, C **hell**, dann A, B2, C **dunkel**.

**Erscheinungsbild** vor dem hellen Lauf (vor dem dunklen ebenso mit „Dunkel“):

> Sag: „Bitte öffne die **Systemeinstellungen**, links ‚Erscheinungsbild‘, und wähle rechts ‚Hell‘. Sag ‚erledigt‘,
> wenn es umgestellt ist.“

**NewGUI-Fenster starten**, ohne `NGUI_MATERIAL`; hell:

```sh
NGUI_TRACE_FRAME=1 NGUI_LOOK_PATH=<Verzeichnis des Plugins> NGUI_CONTROL_LOOK=mac \
NGUI_WINDOW_FRAMES=look NGUI_COLOR_SCHEME=light <Pfad>/ngui_example_button 2> /tmp/ngui-hell.txt
```

Dunkel mit `NGUI_COLOR_SCHEME=dark` und `/tmp/ngui-dunkel.txt`, nachdem du das helle beendet hast. Nach dem ersten
Menü (Schritt A2) steht in der Datei eine Zeile „macOS: material …“; sie muss `NSGlassEffectView (glass)` nennen und
gehört in den Bericht.

**Fenster hinschieben** (nach jedem Start):

> Sag: „Es ist das **NewGUI-Fenster** aufgegangen (Titel ‚NewGUI‘, mit dem blauen Button ‚Klick mich‘). Bitte zieh es
> an seiner Titelleiste nach oben links, bis der blaue Button direkt unter dem Wort ‚ngui_example_button‘ oben links in
> der Menüleiste liegt. Das Fenster darf dabei links über den Bildschirmrand hinausragen. Danach das Fenster bitte
> nicht mehr verschieben. Sag ‚erledigt‘, wenn es liegt.“

## A Menüs aus Glas

**A1 Natives Menü:**

> Sag: „Klick einmal in die Titelleiste des **NewGUI-Fensters**, damit es vorne ist. Dann klick oben links in der
> Menüleiste auf **‚ngui_example_button‘**. Das Menü, das aufklappt, zeichnet macOS selbst; es liegt über dem blauen
> Button. Lass es offen.
>
> Auf dem Bild: das ganze aufgeklappte Menü mit etwas Platz rundherum, darunter ein Stück vom blauen Button. Kein
> anderes Menü offen.
>
> Wenn das so aussieht: ⇧⌘4 drücken und einen Rahmen um das Menü ziehen. Warte, bis das kleine Vorschaubild unten
> rechts verschwunden ist, dann drück Esc (das Menü geht zu) und sag ‚erledigt‘.“

Datei: `desktop-glas3-nativ.<hell|dunkel>.png`.

**A2 NewGUI-Menü:**

> Sag: „Jetzt das Menü, das NewGUI zeichnet: Klick im **NewGUI-Fenster** mit der rechten Maustaste (oder tipp mit zwei
> Fingern) auf den Text **‚Noch nicht geklickt‘**. Es geht ein kleines Menü mit ‚Zurücksetzen‘ und ‚Über‘ auf. Lass es
> offen.
>
> Auf dem Bild: dieses kleine Menü ganz, mit etwas Platz rundherum, und ein Stück vom blauen Button unter ihm. Liegt
> es nicht über dem Button: Esc und etwas weiter links auf den Text klicken.
>
> Wenn das so aussieht: ⇧⌘4 und einen Rahmen um das Menü ziehen. Lass das Menü danach offen. Sag ‚erledigt‘, wenn das
> Vorschaubild unten rechts weg ist.“

Datei: `desktop-glas3.<hell|dunkel>.png`.

**A3 Vergleich**, eine Frage je Nachricht, das NewGUI-Menü noch offen:

> Sag: „Vergleich das kleine Menü im NewGUI-Fenster mit dem Menü ‚ngui_example_button‘ von eben: Ist das kleine Menü
> **heller, dunkler oder gleich hell**?“

> Sag: „Unter beiden Menüs lag der blaue Button. Scheint das Blau durch das kleine Menü **stärker, schwächer oder
> gleich stark** durch?“

> Sag: „Hat das kleine Menü außen herum eine **dunkle, scharfe Linie** wie ein Bilderrahmen? (Das Menü der
> Menüleiste hat keine.) **Ja oder nein**?“

> Sag: „Der Schatten um das kleine Menü: Ist er **weich und blass** wie beim Menü der Menüleiste, oder **dunkler bzw.
> schärfer**?“

> Sag: „Siehst du an den runden Ecken des kleinen Menüs oder in seinem Schatten **eckige Stellen**, oder einen
> **dunklen Streifen innen im Menü** am Rand entlang? **Ja (wo?) oder nein**?“

Nur im dunklen Lauf zusätzlich:

> Sag: „Beim Menü der Menüleiste sieht man innen am Rand eine **feine helle Linie**. Hat das kleine Menü sie auch?
> **Ja, nein oder schwächer**?“

**A4 Bedienen:**

> Sag: „Bitte klick im kleinen Menü auf ‚Zurücksetzen‘. Geht das Menü zu? Dann öffne es noch einmal wie eben
> (Rechtsklick auf den Text) und klick daneben ins NewGUI-Fenster. Geht es wieder zu? Bitte antworte mit ‚ja/ja‘, oder
> was anders war.“

## B Fokusring

Der Fokusring ist der blaue Rahmen um das Bedienelement, das gerade Tastatureingaben bekommt. Es fehlen: nativ hell
(B1), NewGUI hell und dunkel (B2).

**B1 Referenzfenster, nur im hellen Lauf.** `tools/mac-reference/demo.sh` im Hintergrund starten; das NewGUI-Fenster
bleibt offen.

> Sag: „Es sind zwei neue Fenster aufgegangen: **‚Hintergrund‘** mit bunten Streifen und davor das
> **‚Referenzfenster‘**. Klick in die Titelleiste des Referenzfensters, dann darin oben links auf ‚Hell‘. Rechts daneben
> steht ‚Abbrechen | Textfeld‘ und darunter eine kleine Zeile: Steht dort **‚Tastaturnavigation an‘** oder in Rot
> **‚Tastaturnavigation aus‘**?“

Bei „aus“: zurück zur Vorbereitung (Tastaturnavigation), dann das Demo beenden und neu starten.

> Sag: „Klick im **Referenzfenster** oben rechts auf **‚Abbrechen‘**. Daraufhin bekommt der Button ‚Abbrechen‘ links in
> der Mitte (neben ‚OK‘) einen **blauen Rahmen**.
>
> Auf dem Bild: nur der Button ‚Abbrechen‘ mit etwas Platz rundherum, mit dem blauen Rahmen. Der Titel des
> Referenzfensters ist dabei nicht grau (das Fenster ist vorne). Kein Menü offen.
>
> Hat der Button keinen blauen Rahmen: sag es mir, kein Screenshot. Sonst ⇧⌘4 und einen Rahmen um den Button ziehen;
> sag ‚erledigt‘, wenn das Vorschaubild weg ist.“

Datei: `desktop-fokus-button-nativ.hell.png`.

> Sag: „Jetzt im **Referenzfenster** oben rechts auf **‚Textfeld‘**. Das Feld ‚Textfeld‘ unten links bekommt einen
> blauen Rahmen.
>
> Auf dem Bild: nur dieses Feld mit etwas Platz rundherum, mit dem blauen Rahmen.
>
> Dann ⇧⌘4 und Rahmen um das Feld; sag ‚erledigt‘, wenn das Vorschaubild weg ist.“

Datei: `desktop-fokus-textfeld-nativ.hell.png`. Danach das Demo beenden (Prozess beenden).

**B2 NewGUI-Fenster, hell und dunkel:**

> Sag: „Klick in die Titelleiste des **NewGUI-Fensters**, dann einmal auf eine leere Stelle im Fenster. Drück
> danach mehrmals die **Tabulatortaste** (⇥), bis der blaue Button **‚Klick mich‘** einen Rahmen hat (er wandert bei
> jedem Druck weiter).
>
> Auf dem Bild: nur der Button ‚Klick mich‘ mit etwas Platz rundherum, mit seinem Rahmen. Kein Menü offen.
>
> Dann ⇧⌘4 und Rahmen um den Button; sag ‚erledigt‘, wenn das Vorschaubild weg ist. Kommt nach etwa 15-mal Tab kein
> Rahmen an ‚Klick mich‘: Sag mir, welches Element zuletzt einen Rahmen hatte.“

Datei: `desktop-fokus-button.<hell|dunkel>.png`.

> Sag: „Jetzt im **NewGUI-Fenster** in das Eingabefeld rechts von **‚Name:‘** klicken (weiter unten im Fenster, unter
> ‚Konto‘). Hat es einen blauen Rahmen? **Ja oder nein**?
>
> Auf dem Bild: nur dieses Feld mit etwas Platz rundherum.
>
> Dann ⇧⌘4 und Rahmen um das Feld; sag ‚erledigt‘, wenn das Vorschaubild weg ist.“

Datei: `desktop-fokus-textfeld.<hell|dunkel>.png`.

## C Ampel unter der Maus

Die Ampel sind die drei runden Knöpfe oben links in einem Fenster (rot, gelb, grün). Bei macOS erscheinen darin
× − +, sobald die Maus darüber ist.

**C1 Live, NewGUI-Fenster:**

> Sag: „Bitte kein Menü offen lassen. Fahr im **NewGUI-Fenster** mit der Maus von unten in den **roten Knopf** oben
> links, beweg sie dort ein ganz kleines bisschen und lass sie dann still liegen. Erscheint im roten Knopf ein **×**
> (und im gelben ein −, im grünen ein +)? **Ja, nein, oder nur kurz**?“

> Sag: „Und wenn du die Maus wieder aus den Knöpfen herausbewegst: Verschwinden die Zeichen? **Ja oder nein**?“

**C2 Spur:** `grep -E 'hover|window system' /tmp/ngui-<hell|dunkel>.txt | tail -30` in den Bericht. Fehlt jede Zeile
„hover“, das ausdrücklich vermerken. (Nichts den Benutzer fragen.)

**C3 Screenshot**, nur wenn die Zeichen in C1 erschienen:

> Sag: „Bitte halt die Maus wieder über den roten Knopf des **NewGUI-Fensters**, bis × − + zu sehen sind.
>
> Auf dem Bild: das ganze NewGUI-Fenster, in den drei Knöpfen × − +.
>
> Dann, ohne die Maus zu bewegen: ⇧⌘4, danach die **Leertaste** (der Zeiger wird zur Kamera), dann klicken; der
> Zeiger ist dabei noch über dem roten Knopf, das nimmt das NewGUI-Fenster auf. Wenn das Vorschaubild weg ist: Sind
> darauf × − + zu sehen? Du kannst es dir mit einem Doppelklick auf das Vorschaubild ansehen, bevor es verschwindet.
> **Ja oder nein**?“

Datei: `desktop-ampel2.<hell|dunkel>.png`.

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
