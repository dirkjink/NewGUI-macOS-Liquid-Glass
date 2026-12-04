# Desktop-Test des macOS-Looks

Prüfung des Looks mit selbst gezeichneten Rahmen auf einem echten macOS-Desktop (Anleitung:
`.github/prompts/desktop-test-macos.prompt.md`). Bildschirmaktionen und Screenshots machte der Benutzer, Bauen, Starten
und Bericht der Agent. Am Code wurde nichts geändert.

| | |
| --- | --- |
| Datum | 2026-12-04 |
| macOS | 26.7.3 |
| Mac | MacBookPro18,3, Apple M1 Pro (Apple Silicon, arm64) |
| Stand | `580dabd` (Repository), `5cfcc7a` (Submodul `external/NewGUI`) |
| Programm | `ngui_example_button` (Skia-Preset) mit `ngui-look-mac.so`, `NGUI_CONTROL_LOOK=mac NGUI_WINDOW_FRAMES=look` |

Das Programm gab weder hell noch dunkel eine Meldung zum Look-Plugin aus. Die Screenshots liegen in
`mac-reference/screenshots/`. Farben wurden nicht aus den Screenshots gemessen.

## Ergebnis

| Punkt | Hell | Dunkel |
| --- | --- | --- |
| 1 Fenster (Ecken, Schatten) | fehlgeschlagen | fehlgeschlagen |
| 2 Klick durch den Schatten | bestanden | bestanden |
| 3 Menü | bestanden (nur macOS-Menüleiste) | bestanden (nur macOS-Menüleiste) |
| 4 Overlay-Scrollbalken | bestanden | bestanden (Verhalten nicht bestätigt) |
| 5 Listen | bestanden | bestanden |
| 6 Spaltenköpfe | bestanden | bestanden |
| 7 Sonst Auffälliges | siehe unten | siehe unten |

## 1 Fenster

**Hell: fehlgeschlagen.**
`desktop-1-hell.png`, `desktop-1b.hell.png`, `desktop-1c.hell.png`, `desktop-1d.hell.png`.

- Die Fensterfläche hat runde Ecken, um das Fenster liegt aber eine dünne graue Linie mit eckigen Ecken (auch unten).
- Der Schatten fehlt nach dem Start. Er erscheint erst, wenn man den Look umschaltet und zurückschaltet, und dann nicht
  immer.
- Er verschwindet, sobald das Fenster inaktiv ist.
- Wenn er erscheint, liegt er manchmal nur rechts (`desktop-1b.hell.png`), manchmal rundum, aber oben mit einer
  rechteckigen Unterbrechung (`desktop-1c.hell.png`, `desktop-1d.hell.png`: senkrechte Kante am oberen Rand).

**Dunkel: fehlgeschlagen.** `desktop-1.dunkel.png`, `desktop-2.dunkel.png`.

- Runde Ecken und dieselbe graue eckige Linie um das Fenster. Ohne Streifenfenster dahinter und ohne Schatten (erster
  Screenshot).
- Auf `desktop-2.dunkel.png` liegt der Schatten nur rechts und unten, oben und links fehlt er. Dort lag Text der Konsole
  hinter dem Fenster, nicht das Streifenfenster.

## 2 Klick durch den Schatten

**Hell und dunkel: bestanden.** Ein Klick in den Schatten aktiviert das Fenster dahinter. Die Gegenprobe (2 pt innerhalb
des Rands) aktiviert das NewGUI-Fenster. Im Hellen greift die Gegenprobe schon auf der grauen Randlinie, also etwas
außerhalb der Fensterfläche. Screenshots: `desktop-2.dunkel.png`; für hell gibt es keinen eigenen Screenshot
(`desktop-1c.hell.png` zeigt den Schatten).

## 3 Menü

**Hell und dunkel: bestanden, eingeschränkt.** `desktop-1d.hell.png`, `desktop-3.dunkel.png`.

- Das Fenster hat kein eigenes Menü. Das Menü kommt aus macOS' Menüleiste oben am Bildschirm („Text“: Normal, Fett,
  Groß, Rot).
- Es hat runde Ecken und einen Schatten, ist durchscheinend, und die Einträge reagieren auf die Maus und lassen sich
  auslösen.
- Im Dunkelmodus bleibt das Menü hell, weil macOS' Menüleiste dem Systemdesign folgt und nicht `NGUI_COLOR_SCHEME`.
- Die Prüfung der Hover-Kanten gegen eine Schattenverschiebung bei NewGUIs eigenem Menü ist **nicht prüfbar** (kein Menü
  im Fenster).

## 4 Overlay-Scrollbalken

- **Hell: bestanden.** `desktop-4.hell.png` (Maus über dem Balken). Der Balken erscheint beim Scrollen, blendet nach etwa
  1 s aus und wird breiter, wenn die Maus darauf steht. Die Spur ist kaum zu sehen, weil der Listenhintergrund ebenfalls
  grau ist. `mouse-over-scrollbar-track.png` zeigt einen Ausschnitt mit breitem Balken und heller Spur bei
  Mausberührung (vom Benutzer ergänzt).
- **Dunkel: bestanden.** `desktop-4.dunkel.png`. Balken und Spur sind sichtbar.

## 5 Listen

**Hell und dunkel: bestanden.** `desktop-5.hell.png`, `desktop-5.dunkel.png`.

- Links ist „Interface Kit“ eingerückt, rund und grau, rechts ist die Zeile über die ganze Breite blau und eckig.
- Der Chevron zeigt nach rechts (zu) beziehungsweise nach unten (auf) und klappt auf und zu.
- Bei inaktivem Fenster sind beide Auswahlen grau (`desktop-5.dunkel.png` zeigt diesen Zustand). Beim Zurückklicken
  wird die Auswahl der Liste mit Fokus wieder blau (Beobachtung des Benutzers, nicht als Screenshot belegt).

## 6 Spaltenköpfe

**Hell und dunkel: bestanden.** `desktop-6.hell.png`, `desktop-6.dunkel.png`.

- Die Kopfleiste ist schlicht, mit kurzen Trennlinien und einer Linie darunter. „Name“ ist fett, rechts steht ein
  Winkel nach oben.
- Klick auf „Name“ und „Size“ wechselt Winkel, Fettschrift und Reihenfolge wie erwartet. Gedrückt gehaltener Kopf und
  Spaltenziehen verhalten sich wie erwartet (die Abdunklung ist ungemessen).
- Die ausgewählte Zeile ist über die ganze Breite blau, eckig, mit weißem Text.

## 7 Sonst Auffälliges

- **Dunkel, Zeichenfehler:** Der senkrechte Trenner zwischen den Spalten der Seite „Bedienelemente“ ist weiß
  (`desktop-1.dunkel.png`, `desktop-4.dunkel.png`), ebenso in „Listen“ (`desktop-5.dunkel.png`). Hinter dem
  Fortschrittsbalken liegt eine weiße Fläche.
- **Schrift:** Auf der Seite „Notizen“ zeigt der Text Kästchen statt der arabischen und asiatischen Zeichen
  (`desktop-2-hell-notizen.png`): Systemfonts greifen nicht.
- **Textfeld, Unterlängen** (vom Benutzer nachgetragen): Im Feld „Name“ ist die Unterlänge des „g“ von „Otto Gugenheim“
  abgeschnitten (`desktop-1b.hell.png`). Die Text-View war für die Zeile von Noto Sans zu niedrig; behoben, siehe
  `mac-look-masse.md` (Textfeld).
- **Tabelle „Dateien“:** Die Spalte „Geändert“ ist rechts abgeschnitten („Mo. 24 Nov. 202“, siehe
  `desktop-6.hell.png`).
- **Abweichende Dateinamen:** `desktop-1-hell.png` und `desktop-2-hell-notizen.png` folgen nicht dem Schema
  `desktop-<punkt>.<hell|dunkel>.png`.
- Nicht getestet: Verschieben und Vergrößern des Fensters.
