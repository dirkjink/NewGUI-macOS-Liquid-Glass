---
description: Den macOS-Look mit selbst gezeichneten Rahmen auf einem echten macOS-26-Desktop prüfen (Ecken, Schatten, Klicks durch den Schatten, Menüs, Overlay-Scrollbalken, Listen, Spaltenköpfe)
mode: agent
---

# Den macOS-Look auf dem Desktop prüfen

## Ziel

Die Tests prüfen den Look nur gerendert und auf NewGUIs Headless-Plattform. Was nur ein echtes Fenstersystem zeigt, soll
auf diesem Mac geprüft werden:

- ob die runden Ecken des Fensters (oben und unten) und sein Schatten sichtbar sind;
- ob Klicks auf den Schatten an das Fenster darunter gehen (NewGUI setzt die Eingabeform mit `SDL_SetWindowShape()`);
- ob Menüs runde Ecken und einen sichtbaren Schatten haben und ihre Einträge an der richtigen Stelle auf die Maus
  reagieren;
- ob Overlay-Scrollbalken beim Scrollen erscheinen und ausblenden;
- ob Listen ihre Auswahl mit und ohne Fokus richtig zeichnen und neu zeichnen, und ob die Spaltenköpfe einer Tabelle
  aussehen und reagieren wie bei macOS.

Das Ergebnis ist ein Bericht mit Screenshots, **keine Änderung am Code**. Findest du einen Fehler, beschreibe ihn
genau (was, wo, wie reproduzierbar); repariere ihn nicht.

## Vorbereitung

- **macOS-Version:** `sw_vers -productVersion` muss mit `26.` beginnen; sonst anhalten und melden.
- **Repository:** auf `main`, mit Submodul (`git submodule update --init`), `VCPKG_ROOT` gesetzt (siehe `README.md`).
- **Stand mit den Korrekturen:** Die Punkte 3, 6, 7 und 8 prüfen Korrekturen des Looks (zuletzt der PR mit „Menü:
  Spalte für den Haken“, „Fensterrahmen: an jedem Rand vergrößern“, „Spaltenköpfe: Linie vor jedem Kopf“) und von
  NewGUI (#305 bis #311). Prüf vor dem Bauen, dass `git log --oneline -60` den Commit „Menü: Spalte für den Haken
  und Zeilen wie macOS“ zeigt und `git -C external/NewGUI log --oneline -80` die Merges von #305 bis #311. Fehlt
  einer: anhalten und melden.
- **Ohne Freigaben:** Auf diesem Mac lassen sich „Bildschirmaufnahme“ und „Bedienungshilfen“ nicht einschalten.
  Benutze weder `screencapture` noch simulierte Klicks und frag nicht nach diesen Freigaben. Den Teil am Bildschirm macht
  der Benutzer, du führst ihn:
  - **Klicks und Mausbewegungen:** Sag ihm Schritt für Schritt, was er tun soll und wohin, und frag nach jedem Schritt,
    was er sieht.
  - **Screenshots:** Er macht sie mit ⇧⌘4, dann Leertaste und Klick auf das Fenster (macOS' eigenes Werkzeug, ohne
    Freigabe), und legt sie unter dem Namen ab, den du ihm nennst.
  - **Bauen, Starten, Bericht:** machst du.

## Bauen

1. Den Look als Plugin: `cmake --preset ci && cmake --build --preset ci --target maclook_plugin`. Das Plugin liegt
   danach als `build/ci/src/ngui-look-mac.so`; bei abweichendem Ort mit `find build/ci -name 'ngui-look-mac*'` suchen.
2. NewGUIs Beispielprogramm aus dem Submodul, mit demselben Stand von NewGUI:
   `cd external/NewGUI && cmake --preset skia && cmake --build --preset skia --target ngui_example_button`.
   Den Ort des Programms mit `find build -name ngui_example_button -type f` suchen.

Schlägt ein Build fehl: Fehlermeldung in den Bericht, anhalten und dem Benutzer sagen, was fehlt. Hör nicht ohne
Meldung auf.

## Starten

```sh
NGUI_LOOK_PATH=<Verzeichnis des Plugins> NGUI_CONTROL_LOOK=mac NGUI_WINDOW_FRAMES=look \
NGUI_TRACE_FRAME=1 NGUI_COLOR_SCHEME=light <Pfad>/ngui_example_button 2> mac-reference/frame-trace.light.txt
```

Danach dasselbe mit `NGUI_COLOR_SCHEME=dark` (nach `frame-trace.dark.txt`). `NGUI_TRACE_FRAME=1` schreibt jeden Druck
auf den Fensterrahmen nach stderr: was SDL an der Stelle sieht, was das Fenster daraus macht, die Größe beim Loslassen
und wann macOS dem Fenster die Maus gibt oder nimmt. Schlägt in Punkt 8 ein Vergrößern oder Verschieben fehl, notier
die Uhrzeit und die Stelle; die beiden Dateien kommen mit in den PR des Berichts. Gibt das Programm `ngui: look plugin: …` oder eine Warnung zum Look
aus, steht sie im Bericht; ohne den Look ist die Prüfung wertlos (anhalten).

Als bunter Hintergrund, auf dem man Schatten und Ecken sieht: `tools/mac-reference/demo.sh` starten (ein Fenster mit
farbigen Streifen) und das NewGUI-Fenster davor schieben.

## Prüfen

Jeweils hell und dunkel. Zu jedem Punkt bittest du den Benutzer um einen Screenshot (⇧⌘4, Leertaste, Fenster
anklicken; für Punkt 2 und 3 mit ⇧⌘4 einen Bereich aufziehen, der den Schatten mit erfasst), abgelegt unter
`mac-reference/screenshots/desktop-<punkt>.<hell|dunkel>.png`, bei mehreren zu einem Punkt
`desktop-<punkt>-<zusatz>.<hell|dunkel>.png`. Genau dieses Schema, mit Punkt vor `hell`/`dunkel`; nenn dem Benutzer
jedes Mal den vollen Dateinamen. Prüf selbst, ob die Datei da ist und das Richtige zeigt (Pillow), bevor du
weitermachst.

1. **Fenster:** Sind die Ecken oben und unten rund? Ist rund um das Fenster ein Schatten zu sehen, unten stärker?
   Schneidet etwas den Schatten ab, oder ist dort ein schwarzer oder weißer Rand statt Transparenz?
   Bis Durchgang 2 fehlte der Schatten (SDL maskierte das Fenster mit seiner Eingabeform; NewGUI #304 setzt sie
   unter macOS jetzt nativ). Erwartet: rundum ein weicher Schatten, unten am weitesten, ohne gerade Kanten; die
   Ecken außerhalb der Rundung durchsichtig, kein eckiges Rechteck um das Fenster. Je hell und dunkel zwei
   Screenshots mit dem Streifenfenster dahinter:
   - `desktop-1-start`: gleich nach dem Start, bevor der Benutzer etwas anklickt;
   - `desktop-1-inaktiv`: nachdem er auf das Streifenfenster geklickt hat (NewGUI-Fenster inaktiv).

   Notier zu jedem, auf welchen Seiten ein Schatten zu sehen ist (oben, unten, links, rechts, keiner) und ob er an
   geraden Kanten abbricht.
2. **Klick durch den Schatten:** Der Benutzer klickt etwa 10 pt links neben das Fenster auf halber Höhe, in den
   Schatten. Erwartet:
   Das Fenster dahinter (die Streifen) wird aktiv, das NewGUI-Fenster inaktiv (seine Ampel wird grau). Gegenprobe: ein
   Klick 2 pt innerhalb des Fensterrands macht das NewGUI-Fenster aktiv.
3. **Menü:** Unter macOS legt NewGUI die Menüleiste in macOS' Menüleiste oben am Bildschirm; NewGUIs eigene Menüs
   sind die Popup-Menüs der Seite „Bedienelemente“: „Skalenstriche“ und „Schieber“. Eines davon öffnen (Screenshot
   mit aufgezogenem Bereich, der den Schatten erfasst: `desktop-3.<hell|dunkel>.png`).
   - Sind seine Ecken rund und hat es einen weichen Schatten?
   - Öffnet es sich bei einem Klick irgendwo auf dem Button, auch ganz rechts beim Doppelpfeil (NewGUI #308)?
   - Bleibt die Beschriftung links vom Button („Skalenstriche:“) bei offenem Menü unverändert, ohne blaue Fläche
     (NewGUI #312)?
   - Der Haken des gewählten Eintrags liegt im Menü, etwa 10 bis 20 pt vom linken Rand, der Text etwa 25 pt; die
     Zeilen etwa 24 pt hoch, wie macOS' Menüs. Der Text des gewählten Eintrags steht genau über dem des Buttons.
   - Hebt sich ein Eintrag genau dann hervor, wenn die Maus auf ihm steht? Prüfe die obere und die untere Kante eines
     Eintrags: Eine Verschiebung um den Schatten (einige Punkte) wäre ein Fehler.
   - Löst ein Klick auf einen Eintrag ihn aus?
4. **Overlay-Scrollbalken:** auf einer Seite mit Liste oder Notizen scrollen (Mausrad oder Trackpad).
   - Erscheint der Balken beim Scrollen, schmal, und verschwindet er etwa 1 s danach mit Ausblenden?
   - Wird er breiter mit Spur, wenn die Maus darauf steht?
5. **Listen:** die Seite „Lists“ (deutsch „Listen“) mit einer Liste der Kits links und einer Gliederung der Klassen
   rechts.
   - Der Benutzer klickt in der linken Liste auf „Interface Kit“. Erwartet: Die Zeile ist blau hinterlegt, links und
     rechts eingerückt und mit runden Ecken, etwa 24 pt hoch (keine flache Kapsel um den Text), der Text weiß und
     innerhalb der blauen Fläche.
   - Er klickt in die rechte Gliederung auf eine Klasse. Erwartet: Dort ist die Zeile blau über die ganze Breite,
     eckig; die Auswahl links wird grau, ihr Text wieder dunkel (hell im Dunkelmodus).
   - Er klickt auf das Fenster mit den Streifen (NewGUI-Fenster inaktiv). Erwartet: Beide Auswahlen sind grau. Ein
     Klick zurück ins NewGUI-Fenster macht die Auswahl der Liste mit Fokus wieder blau.
   - Die Winkel der Gliederung: graue Chevrons (nach rechts zu, nach unten auf), keine Dreiecke; ein Klick darauf
     klappt auf und zu.
   - Screenshot je hell und dunkel nach dem zweiten Schritt (`desktop-5.<hell|dunkel>.png`).
6. **Spaltenköpfe:** die Seite „Files“ (deutsch „Dateien“), eine Tabelle mit „Name“, „Size“, „Modified“.
   - Erwartet: Die Köpfe sind eine schlichte Leiste (etwa 28 pt) ohne Knöpfe, mit kurzen grauen Linien vor jeder
     Spalte (auch vor der ersten, keine nach der letzten) und einer Linie darunter; „Name“ steht fett, rechts in
     seinem Kopf ein kleiner Winkel nach oben; die Zeilen sind etwa 24 pt hoch, ohne Linien zwischen ihnen.
   - Der Benutzer klickt auf den Kopf „Name“. Erwartet: Der Winkel zeigt nach unten, die Reihenfolge kehrt sich um.
     Dann auf „Size“: Der Winkel steht jetzt dort, „Size“ wird fett, „Name“ normal.
   - Er hält die Maustaste auf einem Kopf gedrückt: Wird der Kopf etwas dunkler (heller im Dunkelmodus)? Das ist
     ungemessen; beschreib, was zu sehen ist.
   - Er zieht die Linie zwischen zwei Köpfen nach rechts: Wird die Spalte breiter, und folgen Linie und Winkel?
   - Er wählt eine Zeile. Erwartet: blau über die ganze Breite, eckig, Text weiß.
   - Screenshot je hell und dunkel vor dem ersten Klick (`desktop-6.<hell|dunkel>.png`).
7. **Behobene Fehler aus Durchgang 1** (in Durchgang 2 bestätigt; nur kurz nachsehen): Ist jeder noch behoben? Je hell und dunkel ein Screenshot
   (`desktop-7-<zusatz>.<hell|dunkel>.png`).
   - `textfeld`: Im Feld „Name“ sind die Unterlängen ganz zu sehen; der Benutzer tippt „gjpqy“ dazu.
   - `auswahl`: Der Benutzer markiert im Feld „Name“ ein Wort (Doppelklick). Erwartet: hellblau hinterlegt, der Text
     bleibt dunkel (dunkel: gedämpftes Blau, Text hell); nicht schwarz oder grau invertiert (NewGUI #312).
   - `teiler`: Der Teiler zwischen den Spalten der Seiten „Bedienelemente“ und „Listen“ ist eine dünne graue Linie,
     dunkel kein weißer Balken.
   - `fortschritt`: Hinter dem Fortschrittsbalken liegt keine weiße Fläche, hell wie dunkel.
   - `notizen`: Auf der Seite „Notizen“ erscheinen die arabischen, chinesischen, japanischen, koreanischen, thailändischen,
     griechischen und hebräischen Zeichen als Schrift, keine Kästchen und keine Lücken (die Han-Zeichen 日本語 kommen
     seit NewGUI #306 aus Arial Unicode, da macOS 26' PingFang nicht zeichenbar ist).
   - `dateien`: Auf der Seite „Dateien“ reichen die Zeilen bis an den rechten Rand der Tabelle, ohne grauen Streifen
     dort; „Geändert“ ist ganz zu lesen, wenn das Fenster breit genug ist.
8. **Verschieben und Vergrößern:** Der Benutzer zieht das Fenster an der Titelleiste über den Bildschirm und
   vergrößert es an der rechten unteren Ecke. Folgen Rahmen, Ecken und Schatten ohne Reste, Flackern oder schwarze
   Flächen? Screenshot nach dem Vergrößern (`desktop-8.<hell|dunkel>.png`).
   - Die Ecke zum Vergrößern reicht 8 pt ins Fenster und 5 pt hinaus in den Schatten. Lässt sich das Fenster dort
     fassen, und wird es breiter und höher (die Breite ist seit NewGUI #305 nicht mehr begrenzt)? Prüf beides:
     einmal knapp innerhalb der Rundung, einmal knapp außerhalb.
   - An allen übrigen Rändern und Ecken: Ein Ziehen knapp an oder vor der Außenlinie (bis 4 pt hinaus) vergrößert
     das Fenster an diesem Rand; links und oben bewegt sich dabei die Kante, die gegenüberliegende bleibt stehen.
     Weiter innen auf der Titelleiste verschiebt es wie bisher.
   - Bekannt: Der Mauszeiger ändert sich über den Rändern nicht, und das Fenster lässt sich nicht ganz bis an
     macOS' Menüleiste schieben. Nur melden, wenn es anders ist.
9. **Sonst Auffälliges:** Flackern, falsche Farben, Rahmen, die falsch gezeichnet werden.

## Bericht

- In `docs/desktop-test-macos.md` ein neuer Abschnitt für diesen Durchgang, oben, mit Datum als Überschrift; die
  früheren Durchgänge bleiben. Darin: macOS-Version, Mac-Modell (Apple Silicon oder Intel), der geprüfte Stand
  (`git rev-parse --short HEAD` und der des Submoduls), für jeden Punkt hell und dunkel „bestanden“,
  „fehlgeschlagen“ oder „nicht prüfbar“, mit Beobachtung und Screenshot-Datei.
- **Farben nicht aus Screenshots messen:** ⇧⌘4 speichert im Farbprofil des Displays (z. B. #2A62D9 statt macOS'
  #0064E1). Für Farben nur „passt“ oder „weicht sichtbar ab“ notieren; Maße in Punkten (Pixel des Screenshots / 2)
  sind dagegen brauchbar.
- Ein PR gegen `main` auf einem eigenen Branch, z. B. `docs/desktop-test-macos`.

## Regeln

- **Keine Änderungen** an `src/`, `external/NewGUI`, Tests oder Workflows.
- **Staging:** Dateien einzeln stagen, kein `git add -A` oder `git add .`.
- **Sprache:** Bericht, Commit-Message und PR-Text auf Deutsch.
- **Nicht raten:** Was sich nicht beobachten lässt, ist „nicht prüfbar (Grund)“.
