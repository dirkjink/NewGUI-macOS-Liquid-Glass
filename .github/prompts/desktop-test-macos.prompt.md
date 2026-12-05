---
description: macOS 26 ausmessen, was noch fehlt - Referenzbilder (gedrückte Checkbox und Radio-Button, deaktivierter Popup-Button, zwei gewählte Zeilen) und Screenshots (Fokusring an Checkbox, Radio, Slider, Farbfeld; Ampel − + und gedrückt; Toolbar unter der Maus)
mode: agent
---

# macOS 26 ausmessen, was noch fehlt

## Ziel

In `docs/mac-look-masse.md` („Weiter offen“) sind noch einige Zustände nicht gemessen. Dieser Durchgang liefert die
Bilder dafür, nur native von macOS. Ausgemessen und in den Look übernommen wird später.

- **Teil R, Referenzbilder** (ohne Klicks, `tools/mac-reference/run.sh`):
  - gedrückte Checkbox an und aus;
  - gedrückter Radio-Button;
  - deaktivierter Popup-Button;
  - Tabelle mit zwei gewählten Zeilen.
- **Teil A, Fokusring** an Checkbox, Radio-Button, Slider und Farbfeld, hell und dunkel.
- **Teil B, Ampel:** die Zeichen − und + (bisher von einem Menü verdeckt) und ein gedrückter Knopf.
- **Teil C, Werkzeugleiste:** ein Eintrag unter der Maus und gedrückt.

Das Ergebnis ist ein kurzer Bericht mit den Bildern, **keine Änderung am Code**.

## Mit dem Benutzer reden

Der Benutzer sitzt am Mac und macht Klicks, Mausbewegungen und Screenshots; du baust, startest, legst die Screenshots
ab und schreibst den Bericht. Er sieht nur deine Nachrichten, nicht diesen Prompt. Deshalb:

- **Die Texte unten wörtlich nehmen.** Zu jedem Schritt steht unter „Sag:“ der Text für den Benutzer. Schick ihn so
  (Platzhalter in `<…>` ersetzen), formuliere ihn nicht um und fasse nicht mehrere Schritte zusammen.
- **Ein Schritt je Nachricht**, dann auf die Antwort warten.
- **Programme und Fenster** immer so nennen, wie der Benutzer sie sieht:

  | Name in den Texten | Was der Benutzer sieht | Was es ist |
  | --- | --- | --- |
  | **Referenzfenster** | Fenster mit dem Titel „Referenzfenster“: oben links „Hell“ und „Dunkel“, oben rechts ein Aufklappmenü „Fokus: …“, darunter „OK“, „Abbrechen“, eine Checkbox „Option“, ein Slider, ein Radio-Button „Radio“, ein rotes Farbfeld; dahinter ein Fenster „Hintergrund“ mit bunten Streifen | natives Demo, `tools/mac-reference/demo.sh` |
  | **Werkzeugleiste** | Fenster mit dem Titel „Werkzeugleiste“, oben drei Symbole (Teilen, Papierkorb, Zahnrad), unten „Hell“ und „Dunkel“ | natives Demo, `tools/mac-reference/demo.sh toolbar` |
  | **Systemeinstellungen** | die App „Systemeinstellungen“ | |

  Läuft ein Programm gerade nicht, das ein Text nennt, starte es vorher (im Hintergrund) und beende das andere Demo.
  Wo ein Fenster vorne sein muss, beginnt der Text mit einem Klick in seine Titelleiste.
- **Screenshots:** Jeder Text mit Screenshot nennt unter „Auf dem Bild“, was zu sehen sein muss und was nicht. Er
  bittet den Benutzer, das vor dem Auslösen zu prüfen. Screenshots speichert macOS unter einem eigenen Namen; **den
  Namen vergibst du**: Danach die neueste Bilddatei im Ablageort von macOS suchen (`defaults read
  com.apple.screencapture location`, sonst `~/Desktop`; `ls -t <Ort>/*.png | head -1`), nach
  `mac-reference/screenshots/<Name>` verschieben und dem Benutzer den Namen sagen. macOS legt die Datei erst ab, wenn
  das kleine Vorschaubild unten rechts verschwunden ist; deshalb fragt jeder Text, ob es weg ist. Fehlt die Datei:
  einmal nachfragen, sonst „Screenshot fehlt“.
- **Prüf jeden Screenshot selbst**, bevor du weitergehst: Öffne die Datei und sieh nach, ob darauf ist, was „Auf dem
  Bild“ verlangt. Wenn nicht: sag dem Benutzer, was fehlt, und wiederhole den Schritt einmal.
- **Unklare Antwort:** Antwortet er knapp („passt“, „ok“) auf eine Frage mit mehreren Teilen, frag genau einmal nach,
  Teil für Teil, mit den Antwortmöglichkeiten aus dem Text. Bleibt es unklar: „nicht prüfbar (Antwort unklar)“.
- **Versteht er etwas nicht**, erkläre es mit dem, was er auf dem Bildschirm sieht, nicht mit Begriffen aus diesem
  Prompt.

## Vorbereitung

- **macOS-Version:** `sw_vers -productVersion` muss mit `26.` beginnen; sonst anhalten und melden.
- **Repository:** auf `main` (`git pull`).
- **Ohne Freigaben:** „Bildschirmaufnahme“ und „Bedienungshilfen“ lassen sich auf diesem Mac nicht einschalten. Benutze
  weder `screencapture` noch simulierte Klicks und frag nicht danach.
- **Tastaturnavigation** (für Teil A): `defaults read -g AppleKeyboardUIMode` lesen und den Wert merken (fehlt der
  Schlüssel: „nicht gesetzt“). Ist er nicht 2 oder 3:

  > Sag: „Bitte öffne die **Systemeinstellungen**, links ‚Tastatur‘, und schalte rechts oben ‚Tastaturnavigation‘ ein.
  > Damit können auch Checkboxen, Slider und Farbfelder den Tastaturfokus bekommen; ich brauche das für Screenshots.
  > Am Ende schalten wir es wieder aus. Sag mir ‚erledigt‘, wenn der Schalter an ist.“

  Danach erneut lesen; erst bei 2 oder 3 weiter.

## R Referenzbilder (ohne Klicks)

1. `tools/mac-reference/run.sh` ausführen (baut mit `swiftc`; während des Laufs erscheinen kurz Fenster, der Benutzer
   soll sie nicht bedienen; sag ihm das vorher in einem Satz). Schlägt der Build fehl: Fehlermeldung in den Bericht,
   anhalten.
2. Aus `build/mac-reference/` diese Dateien nach `mac-reference/` kopieren, je `.light` und `.dark`, `1x` und `2x`:
   `checkbox-on-pressed`, `checkbox-off-pressed`, `radio-on-pressed`, `popup-disabled`, `table-inset-multi`.
   Nur diese; die übrigen Bilder dort nicht anfassen.
3. **Prüfen:** Unterscheiden sich die gedrückten von den ungedrückten? `cmp` gegen `checkbox-on.light.2x.png`,
   `checkbox-off.light.2x.png`, `radio-on.light.2x.png` in `mac-reference/`. Sind sie gleich, ist der Druck nicht
   angekommen: so in den Bericht. Öffne `table-inset-multi.light.2x.png`: Sind zwei Zeilen blau hinterlegt?

## A Fokusring (hell, dann dunkel)

Der Fokusring ist der blaue Rahmen um das Bedienelement, das gerade Tastatureingaben bekommt.
`tools/mac-reference/demo.sh` im Hintergrund starten.

> Sag: „Es sind zwei Fenster aufgegangen: **‚Hintergrund‘** mit bunten Streifen und davor das **‚Referenzfenster‘**.
> Klick in die Titelleiste des Referenzfensters, dann darin oben links auf **‚<Hell|Dunkel>‘**. Rechts oben steht ein
> Aufklappmenü ‚Fokus: …‘ und darunter eine kleine Zeile: Steht dort **‚Tastaturnavigation an‘** oder in Rot
> **‚Tastaturnavigation aus‘**?“

Bei „aus“: zurück zur Vorbereitung (Tastaturnavigation), dann das Demo beenden und neu starten.

Dann je Control eine Nachricht, `<Eintrag>` / `<Control>` / `<Name>` aus der Tabelle:

| Eintrag | Control (wo im Referenzfenster) | Name |
| --- | --- | --- |
| Fokus: Option | die Checkbox „Option“ links unten | `desktop-fokus3-checkbox` |
| Fokus: Radio | der Radio-Button „Radio“ unten in der Mitte | `desktop-fokus3-radio` |
| Fokus: Slider | der Slider rechts neben „Option“ | `desktop-fokus3-slider` |
| Fokus: Farbe | das rote Farbfeld rechts neben „Abbrechen“ | `desktop-fokus3-farbfeld` |

> Sag: „Wähl im **Referenzfenster** oben rechts im Aufklappmenü **‚<Eintrag>‘**. Dann bekommt **<Control>** einen blauen
> Rahmen.
>
> Auf dem Bild: nur <Control> mit etwas Platz rundherum, mit dem blauen Rahmen. Kein Menü offen.
>
> Hat es keinen blauen Rahmen: sag es mir, kein Screenshot. Sonst ⇧⌘4 und einen Rahmen darum ziehen; sag ‚erledigt‘,
> wenn das Vorschaubild unten rechts weg ist.“

Datei: `<Name>.<hell|dunkel>.png`.

## B Ampel (hell, dann dunkel)

Die Ampel sind die drei runden Knöpfe oben links in einem Fenster (rot, gelb, grün).

**B1 Zeichen unter der Maus:**

> Sag: „Bitte kein Menü offen lassen. Halt die Maus über den **gelben Knopf** oben links im **Referenzfenster**, bis in
> den drei Knöpfen × − + erscheinen, und lass sie dort.
>
> Auf dem Bild: das ganze Referenzfenster, in den drei Knöpfen × − +, nichts davor.
>
> Dann, ohne die Maus zu bewegen: ⇧⌘4, danach die **Leertaste** (der Zeiger wird zur Kamera), dann klicken. Sag
> ‚erledigt‘, wenn das Vorschaubild weg ist.“

Datei: `desktop-ampel4.<hell|dunkel>.png`. Prüf das Bild: Sind − und + ganz zu sehen?

**B2 Gedrückt** (der ganze Bildschirm, weil die Maus dabei gedrückt bleibt):

> Sag: „Jetzt mit gedrückter Maustaste, ohne dass sich das Fenster schließt: Drück die Maustaste auf dem **roten
> Knopf** des **Referenzfensters** und **halt sie gedrückt**. Drück dann mit der anderen Hand **⇧⌘3** (das nimmt den
> ganzen Bildschirm auf). Danach, die Taste immer noch gedrückt, zieh die Maus weit weg vom Knopf, mitten ins
> Fenster, und lass erst dort los. So schließt sich das Fenster nicht.
>
> Ist es doch zugegangen: sag es mir, ich starte es neu. Sonst sag ‚erledigt‘, wenn das Vorschaubild weg ist.“

Datei: `desktop-ampel4-gedrueckt.<hell|dunkel>.png`. Prüf das Bild: Ist der rote Knopf dunkler als im Bild aus B1?
Danach das Demo beenden.

## C Werkzeugleiste (hell, dann dunkel)

`tools/mac-reference/demo.sh toolbar` im Hintergrund starten.

> Sag: „Es ist das Fenster **‚Werkzeugleiste‘** aufgegangen, oben mit drei Symbolen (Teilen, Papierkorb, Zahnrad).
> Klick unten im Fenster auf **‚<Hell|Dunkel>‘**.
>
> Halt dann die Maus über den **Papierkorb** oben, bis er hinterlegt erscheint, und lass sie dort.
>
> Auf dem Bild: das ganze Fenster ‚Werkzeugleiste‘, der Papierkorb hinterlegt.
>
> Dann, ohne die Maus zu bewegen: ⇧⌘4, **Leertaste**, klicken. Sag mir: Ist der Papierkorb unter der Maus
> **hinterlegt, ja oder nein**? Und sag ‚erledigt‘, wenn das Vorschaubild weg ist.“

Datei: `desktop-toolbar.<hell|dunkel>.png`.

> Sag: „Jetzt gedrückt: Drück die Maustaste auf dem **Papierkorb** und **halt sie gedrückt**, dann **⇧⌘3**. Danach,
> die Taste noch gedrückt, zieh die Maus weg vom Papierkorb, mitten ins Fenster, und lass dort los. Sag ‚erledigt‘,
> wenn das Vorschaubild weg ist.“

Datei: `desktop-toolbar-gedrueckt.<hell|dunkel>.png`. Danach das Demo beenden.

## Zum Schluss

Hatte `AppleKeyboardUIMode` vor dem Durchgang einen anderen Wert:

> Sag: „Fertig. Bitte schalte in den **Systemeinstellungen** unter ‚Tastatur‘ die ‚Tastaturnavigation‘ wieder aus (so
> war es vorher).“

## Bericht

- In `docs/desktop-test-macos.md` oben ein neuer Abschnitt mit Datum. Darin:
  - macOS-Version;
  - Stand: `git rev-parse --short HEAD`;
  - Teil R: welche Dateien kopiert wurden, das Ergebnis von `cmp` (gedrückt gleich oder verschieden), ob zwei Zeilen
    gewählt sind;
  - je Schritt in A bis C „gemacht“, „fehlgeschlagen“ oder „nicht prüfbar (Grund)“, die Antworten des Benutzers in
    seinen Worten, die Namen der Screenshots und was du beim Prüfen darauf gesehen hast.
- Die Bilder mit in den PR: die Referenzbilder in `mac-reference/`, die Screenshots in `mac-reference/screenshots/`.
- Ein PR gegen `main` auf einem eigenen Branch, z. B. `docs/mac-messungen-offen`.

## Regeln

- **Keine Änderungen** an `src/`, `external/NewGUI`, `tools/`, Tests oder Workflows.
- **Staging:** Dateien einzeln stagen, kein `git add -A` oder `git add .`.
- **Sprache:** Bericht, Commit-Message und PR-Text auf Deutsch.
- **Nicht raten:** Was sich nicht beobachten lässt, ist „nicht prüfbar (Grund)“.
