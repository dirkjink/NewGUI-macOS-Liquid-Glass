# Maßtabelle für den macOS-Look

Messwerte der nativen AppKit-Controls von **macOS 26.7 (Liquid Glass)**, Referenz für einen eigenen Look `mac`. Die Werte sind interne Vergleichsgrößen, der Look wird eigenständig gezeichnet. Die Referenzbilder, aus denen sie stammen, liegen in `mac-reference/` (nur zum Vergleich, keine Assets des Looks).

**Quelle und Wiederholung:** `tools/mac-reference/run.sh` rendert die Controls (Hell/Dunkel, 1x/2x, Fenster aktiv) nach `build/mac-reference/`; der eingecheckte Stand liegt in `mac-reference/`. `analyze.py` misst die PNGs aus (Pillow und numpy nötig). Längen in Punkten (pt), Farben sRGB.

**Genauigkeit:** Radien sind per Kreis-Fit an die 2x-Bilder geschätzt (±0,5 pt). Die sichtbaren Grenzen enthalten bei Textfeldern die 1-pt-Randlinie und bei Slidern den Schatten.

## 1. Abmessungen und Radien

| Control | Rahmengröße (pt) | Sichtbar (pt) | Radius (pt) | Form |
|---|---|---|---|---|
| Push-Button | Höhe 24, Breite = Text + 24 | 65 × 24 | 6 | Rechteck mit Rundung |
| Popup-Button | 94 × 24 | 94 × 24 | 6 | wie Button (#EBEBEB / #303030); Doppelpfeil rechts, Mitte 13,75 pt vom rechten Rand: zwei Winkel je 6 × 3 pt, 3,2 pt auseinander, 1,4 pt stark, in der Farbe des Control-Texts (#242424 / #DFDFDF) |
| Segmented Control | Höhe 24 | 148 × 24 (3 Segmente) | 6 | Spur #EBEBEB / #303030 (über der Tab-Ansicht: Schwarz bzw. Weiß 8 % über dem Untergrund); gewähltes Segment volle Höhe in der Akzentfarbe (#0077F9 / #067DFF), Radius 6, Beschriftung weiß |
| Stepper | 20 × 26 | 20 × 26 | 6 | zwei Hälften in der Farbe des Buttons, dazwischen eine Linie von 0,5 pt (#D4D4D4 / #444444); Winkel je ≈ 10 × 4 pt in der Farbe des Control-Texts |
| Checkbox | Kästchen 16 × 16 | 16 × 16 | 4,5–5 | Häkchen weiß auf Akzentfarbe |
| Radio-Button | Kreis 16 × 16 | 16 × 16 | 8 | Punkt weiß auf Akzentfarbe |
| Switch | 54 × 24 | 54 × 24 | 12 | Kapsel in der Akzentfarbe (an); Knopf 32 × 20, 2 pt eingerückt, weiß (dunkel: Weiß 85 % über der Spur, #DAECFF), mit weichem Schatten darunter |
| Slider (horizontal) | Höhe 24 | Spur 6 pt dick, Knopf 20 × 16 | Spur 3, Knopf 8 | Kapsel-Spur, links Akzent (#0077F9 / #067DFF), rechts #E6E6E6 / #343434; Knopf weiß mit weichem Schatten, dunkel #DDDDDD mit dunkler Kante unten |
| Fortschrittsbalken | Höhe 12 | Balken 8 pt hoch | 4 | Kapsel; Spur #F0F0F0 / #303030 mit 0,5-pt-Rand #DFDFDF / #383838, Füllung #007AFF ohne Rand |
| Textfeld | 140 × 22 | 142 × 24 | 6 (außen) | Ring 1 pt außerhalb des Rahmens, innen Dokumentfarbe; die Auswahl des Texts beginnt 6 pt rechts und 3 pt unter dem Rahmen |
| Suchfeld | 160 × 22 | 162 × 26 | 13 | Kapsel |
| Combo-Box | 140 × 24 | 142 × 26 | 6–7 | wie Textfeld |
| Gruppenbox | beliebig | – | 11,5 | Füllung #F7F7F7 / #252525, kein Rand, Titel darüber (Box 160 × 80: Titel 12 pt, Fläche 160 × 68) |
| Tab-Ansicht (Fläche) | beliebig | – | 5 | Füllung #F7F7F7 / #252525 mit weichem Rand (1 pt: außen #ECECEC / #404040, innen #F4F4F4 / #313131); die Tabs als Segmented Control mittig auf der Oberkante, die Fläche beginnt in ihrer Mitte |
| Trennlinie | 1 pt | 1 pt | 0 | `separator`-Farbe |
| Scrollbalken | Breite 17 (Standard) | Schlitz 11 pt, Knopf 8 pt dick | Knopf Kapsel | siehe 4 |
| Slider-Teilstriche | – | 2 × 2 pt | ≈ 0,5 | Quadrate #BDBDBD / #565656 mit hellerem Rand, 4 pt unter der Spur, 14 pt auseinander über den Weg des Knopfs |
| Systemschrift | SF, 13 pt (klein 11, Beschriftung 10) | | | |

## 2. Linien

| Element | Stärke | Farbe hell / dunkel |
|---|---|---|
| Textfeld-Rand | 1 pt | #E8E8E8 / #272727 (danach Füllung) |
| Suchfeld-Rand | 1 pt | #E8E8E8 / #313131 |
| Scrollview-Rand | 1 pt | #E5E5E5 / #353535 |
| Trennlinie | 1 pt | #E6E6E6 / #343434 |
| Buttons, Checkbox, Radio, Segmented | **keine** Randlinie, nur Fläche | – |
| Tab-Fläche | 0–1 pt, weicher Verlauf zum Rand | #ECECEC → #F7F7F7 / #404040 → #252525 |
| Gruppenbox | keine (Fläche bis an den Rand, `box.*.2x.png`) | – |

## 3. Farben

| Rolle | Hell | Dunkel |
|---|---|---|
| Fensterhintergrund | #FFFFFF | #1E1E1E |
| Dokument-/Textfeldhintergrund | #FFFFFF | #1E1E1E |
| Button (normal) | #EBEBEB | #303030 |
| Button (gedrückt) | #D4D4D4 | #444444 |
| Button (deaktiviert) | #F5F5F5 | #262626 |
| Default-Button | #007AFF | #007AFF |
| Checkbox/Radio aus | #E6E6E6 | #343434 |
| Checkbox/Radio an | #0077F9 | #067DFF |
| Checkbox deaktiviert (an) | #8FC2FB | #154981 |
| Switch an | #0077F9 | #067DFF |
| Fortschritt | #007AFF | #007AFF |
| Gruppenbox / Tab-Fläche | #F7F7F7 | #252525 |
| Akzent (System) | #007AFF | #007AFF |
| Auswahl (Inhalt) | #0064E1 | #0059D1 |
| Auswahl (inaktiv) | #DCDCDC | #464646 |
| Textfeld-Textauswahl | #B3D7FF | #3F638B |
| Text | #000000 | #FFFFFF |
| Text (Control) | #000000 85 % | #FFFFFF 85 % |
| Text (deaktiviert) | #000000 25 % | #FFFFFF 25 % |
| Platzhalter, sekundär | #000000 50 % | #FFFFFF 55 % |
| Trennlinie | #000000 10 % | #FFFFFF 10 % |
| Link | #0068DA | #419CFF |
| Tastaturfokus (Ring) | #0067F4 50 % | #1AA9FF 50 % |

Alle Flächen sind **einfarbig** (kein vertikaler Verlauf). Der macOS-26-Look kommt ohne Bevel aus: Tiefe entsteht nur durch Flächenfarbe und Schatten von Slider-Knopf und Switch.

### Akzentfarbe des Systems (`controlAccentColor`)

#### Mehrfarbig

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: nicht gesetzt

| Farbe | Hell | Dunkel |
|---|---|---|
| controlAccentColor (was NewGUI liest) | #007AFF | #007AFF |
| selectedContentBackgroundColor (Listenauswahl) | #0064E1 | #0059D1 |
| unemphasizedSelectedContentBackgroundColor (Auswahl ohne Fokus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (Fokusring) | #0067F4 50 % | #1AA9FF 50 % |
| selectedTextBackgroundColor (Textauswahl) | #B3D7FF | #3F638B |
| linkColor (Link) | #0068DA | #419CFF |

#### Blau

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: 4

| Farbe | Hell | Dunkel |
|---|---|---|
| controlAccentColor (was NewGUI liest) | #007AFF | #007AFF |
| selectedContentBackgroundColor (Listenauswahl) | #0064E1 | #0059D1 |
| unemphasizedSelectedContentBackgroundColor (Auswahl ohne Fokus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (Fokusring) | #0067F4 50 % | #1AA9FF 50 % |
| selectedTextBackgroundColor (Textauswahl) | #B3D7FF | #3F638B |
| linkColor (Link) | #0068DA | #419CFF |

#### Grün

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: 3

| Farbe | Hell | Dunkel |
|---|---|---|
| controlAccentColor (was NewGUI liest) | #62BA46 | #62BA46 |
| selectedContentBackgroundColor (Listenauswahl) | #4DA033 | #43932A |
| unemphasizedSelectedContentBackgroundColor (Auswahl ohne Fokus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (Fokusring) | #4EAB30 50 % | #8DF56C 50 % |
| selectedTextBackgroundColor (Textauswahl) | #D0EAC8 | #5C7654 |
| linkColor (Link) | #0068DA | #419CFF |

Bei Mehrfarbig und bei Blau liefert `controlAccentColor` denselben Wert (#007AFF, hell wie dunkel); auch alle übrigen Zeilen sind identisch. Bei Blau stimmen `selectedContentBackgroundColor` (#0064E1 / #0059D1) und `keyboardFocusIndicatorColor` (#0067F4 / #1AA9FF, je 50 %) mit den gemessenen Werten der Farbtabelle oben überein, es gibt keine Abweichung.

Bei Grün leitet macOS die Töne aus der Akzentfarbe ab: Auswahl #4DA033 / #43932A und Fokusring #4EAB30 / #8DF56C (je 50 %) bei `controlAccentColor` #62BA46; die Auswahl ist also dunkler als der Akzent, der Fokusring hell/dunkel verschieden. `unemphasizedSelectedContentBackgroundColor` und `linkColor` bleiben unverändert.

#### Violett

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: 5

| Farbe | Hell | Dunkel |
|---|---|---|
| controlAccentColor (was NewGUI liest) | #953D96 | #A550A7 |
| selectedContentBackgroundColor (Listenauswahl) | #7D2A7E | #803482 |
| unemphasizedSelectedContentBackgroundColor (Auswahl ohne Fokus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (Fokusring) | #842685 50 % | #DC78DE 50 % |
| selectedTextBackgroundColor (Textauswahl) | #DFC5E0 | #705771 |
| linkColor (Link) | #0068DA | #419CFF |

#### Rosa

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: 6

| Farbe | Hell | Dunkel |
|---|---|---|
| controlAccentColor (was NewGUI liest) | #F74F9E | #F74F9E |
| selectedContentBackgroundColor (Listenauswahl) | #D93B86 | #C93379 |
| unemphasizedSelectedContentBackgroundColor (Auswahl ohne Fokus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (Fokusring) | #EC398D 50 % | #FF77D4 50 % |
| selectedTextBackgroundColor (Textauswahl) | #FDCBE2 | #89576E |
| linkColor (Link) | #0068DA | #419CFF |

#### Rot

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: 0

| Farbe | Hell | Dunkel |
|---|---|---|
| controlAccentColor (was NewGUI liest) | #E0383E | #FF5257 |
| selectedContentBackgroundColor (Listenauswahl) | #C4262B | #D13539 |
| unemphasizedSelectedContentBackgroundColor (Auswahl ohne Fokus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (Fokusring) | #D32127 50 % | #FF7A80 50 % |
| selectedTextBackgroundColor (Textauswahl) | #F6C4C5 | #8B5759 |
| linkColor (Link) | #0068DA | #419CFF |

#### Orange

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: 1

| Farbe | Hell | Dunkel |
|---|---|---|
| controlAccentColor (was NewGUI liest) | #F7821B | #F7821B |
| selectedContentBackgroundColor (Listenauswahl) | #D96B0A | #C96003 |
| unemphasizedSelectedContentBackgroundColor (Auswahl ohne Fokus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (Fokusring) | #EC7002 50 % | #FFB33A 50 % |
| selectedTextBackgroundColor (Textauswahl) | #FDDABB | #896647 |
| linkColor (Link) | #0068DA | #419CFF |

#### Gelb

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: 2

| Farbe | Hell | Dunkel |
|---|---|---|
| controlAccentColor (was NewGUI liest) | #FFC726 | #FFC600 |
| selectedContentBackgroundColor (Listenauswahl) | #E1AC15 | #D19E00 |
| unemphasizedSelectedContentBackgroundColor (Auswahl ohne Fokus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (Fokusring) | #F4B90E 50 % | #FFFF1A 50 % |
| selectedTextBackgroundColor (Textauswahl) | #FFEEBE | #8B7A3F |
| linkColor (Link) | #0068DA | #419CFF |

#### Graphit

macOS 26.7.3 (Build 25G342), `AppleAccentColor`: -1

| Farbe | Hell | Dunkel |
|---|---|---|
| controlAccentColor (was NewGUI liest) | #989898 | #8C8C8C |
| selectedContentBackgroundColor (Listenauswahl) | #808080 | #696969 |
| unemphasizedSelectedContentBackgroundColor (Auswahl ohne Fokus) | #DCDCDC | #464646 |
| keyboardFocusIndicatorColor (Fokusring) | #99999E | #C3C3C3 50 % |
| selectedTextBackgroundColor (Textauswahl) | #E0E0E0 | #696969 |
| linkColor (Link) | #0068DA | #419CFF |

Auch bei den übrigen Akzenten wird die Auswahl dunkler als der Akzent abgeleitet. Rot, Violett, Gelb und Graphit liefern für hell und dunkel **verschiedene** `controlAccentColor`-Werte (Rot #E0383E / #FF5257, Violett #953D96 / #A550A7, Gelb #FFC726 / #FFC600, Graphit #989898 / #8C8C8C); Rosa, Orange, Grün und Blau liefern in beiden Erscheinungsbildern denselben Wert. Bei Graphit gibt das Skript für den Fokusring hell #99999E ohne Prozentangabe aus.

## 4. Fensterrahmen, Menü, Scrollbalken, Hover

Quelle: `MacReferenceWindow.swift` (Rahmen und Menü aus den echten AppKit-Ansichten, Scrollbalken-Teile von Hand gezeichnet).

**Titelleiste (Fenster mit Titel):**

| Maß | Wert |
|---|---|
| Höhe ohne Toolbar | 32 pt (66 pt mit Toolbar) |
| Ampel-Knöpfe | Ø 14 pt, Mittelpunkte bei x = 16, 39, 62 pt (Abstand 23 pt), y = 16 pt (mit Toolbar x = 26, 49, 72, y = 26) |
| Ampelfarben aktiv | rot #FF5C5F, gelb #FAC800, grün #34C759 (am Mittelpunkt gemessen) |
| Ampel-Ring | 0,5 pt dunkler: rot #FF2025 / #EF1015, gelb #F8B300 / #E8A400, grün #00B21C / #00A30C (hell / dunkel) |
| Ampel inaktiv | alle drei #DCDCDC hell, #414141 dunkel; Ring #CFCFCF / #4D4D4D |
| Ampel unter der Maus | × − + in der Farbe des Knopfs, um die Hälfte abgedunkelt, auch wo sich die Striche kreuzen (#763433 auf #EC6765 im Screenshot, hell und dunkel gleich); das × 7 pt breit, Striche etwa 2 pt mit runden Enden (`screenshots/desktop-ampel-nativ.*.png`, 2x); das − 8 pt lang, ebenso stark (#7A6522 auf #F2CA44, `desktop-ampel4.*.png`). Der grüne Knopf zeigt bei macOS das Vollbild-Symbol (zwei Dreiecke); NewGUIs Knopf zoomt, der Look zeichnet ein + so lang wie das −. Gegen den Screenshot stimmen 99,1 % der Pixel um das × (vorher, 6 pt und 1,25 pt in Schwarz mit 50 %: 79,7 %) |
| Ampel gedrückt | der Knopf 17 % dunkler (#C45554 statt #EC6765), das Zeichen die Hälfte davon (#622B2A), hell und dunkel (`desktop-ampel4-gedrueckt.*.png`) |
| Trennlinie unter der Leiste | 1 pt, #E6E6E6 hell / #232323 dunkel (nur ohne Toolbar) |
| Titel | fett (SF Bold 13 pt), linksbündig ab x = 84,5 pt (Fenster 320 pt breit, Text 51 pt lang), Grundlinie bei y ≈ 21,5 pt; Farbe aktiv #1F1F1F hell / #9A9A9A dunkel, inaktiv #858585 / #5F5F5F |
| Dunkel | oben eine Lichtkante von 1 pt: 0,5 pt #4B4B4B, darunter 0,5 pt #353535 |
| Fensterhintergrund | #FFFFFF hell, #1E1E1E dunkel |
| Fensterecke | Radius ≈ 18 pt (Handscreenshot, 2x), oben und unten gleich |
| Fensterschatten | schwarz, nach unten versetzt, linear auslaufend (`screenshots/window-*.png`, 2x): seitlich am Rahmen ≈ 19 % hell / 33 % dunkel über ≈ 31 pt, oben ≈ 6 % / 11 % über ≈ 22 pt, unten ≈ 31 % / 55 % über ≈ 50 pt |
| Fensterrand dunkel | 1 pt Außenlinie ≈ #525554, außen davor 0,5 pt fast Schwarz; innen Fläche ≈ #272B29 (Material über dem Hintergrund, im gerenderten Fenster #1E1E1E) |
| Fensterrand hell | 0,5 pt Außenlinie, Schwarz mit etwa 20 % Deckkraft (aus dem Handscreenshot, vom Schatten getrennt) |
| Menü (Material) | Radius ≈ 13–14 pt; Hintergrund halbtransparent mit Weichzeichner (hell ≈ #F8FBF9 über Inhalt, dunkel ≈ #282C2B); 1 pt Rand hell ≈ #B2B2B2, dunkel ≈ #060706 mit hellem Innenrand |
| Menüschatten | weich, ≈ 18 pt Ausdehnung, unten stärker |
| Menüzeile Auswahl | 130×24 pt, Abstand 5 pt seitlich, Radius ≈ 7; hell #6BA0F9, dunkel #315FC4 (halbtransparentes Akzentblau, nicht #007AFF) |

**Menü (Auswahlzeile, „Hover“):**

| Maß | Wert |
|---|---|
| Menübreite (3 Einträge) | 135 pt, Höhe 117 pt (4 Zeilen, 1 Trennlinie) |
| Zeilenhöhe | 24 pt |
| Seitenabstand der Auswahl | 5 pt links und rechts, Auswahl 125 × 24 pt |
| Radius der Auswahl | 7 pt |
| Farbe der Auswahl | hell #1881EF, dunkel #246CD9 (Akzent mit Menümaterial gemischt) |
| Text auf Auswahl | weiß |
| Tastenkürzel | rechtsbündig, gleiche Schrift |
| Menühintergrund, Schatten, Menüradius | **nicht erfasst** (Glasmaterial, eigene Ebene) |

**Scrollbalken (Legacy-Stil, an den 1x-Bildern gemessen; die 2x-Bilder enthalten dieselbe Zeichnung in 1x):** Breite 17 pt, keine Pfeile, kein Rand. Der Schlitz ist ein Band von 11 pt, 3 pt von den Seiten und Enden des Balkens, innen #FAFAFA / #2B2B2B (dunkel leicht schattiert) mit je 1 pt Kante: #EFEFEF / #2C2C2C oben bzw. rechts, #EAEAEA / #3B3B3B unten bzw. links. Der Knopf ist eine Kapsel von 8 pt, 1 pt von der helleren Kante (4 pt vom oberen Rand des waagerechten, 5 pt vom linken des senkrechten Balkens), #7D7D7D / #959595, dunkel mit einem dunkleren Saum. Im Overlay-Stil ist die Spur unsichtbar; Länge und Mindestlänge des Knopfs sind nicht belastbar.

**Hover:** Normale AppKit-Buttons, Checkboxen und Slider haben **keinen** eigenen Hover-Zustand. Hover gibt es bei Menüzeilen (siehe oben), Toolbar-Knöpfen, Ampel-Knöpfen (Symbole × − + erscheinen, gemessen siehe oben) und beim Overlay-Scrollbalken (wird breiter). Toolbar (`screenshots/desktop-toolbar.*.png`, `desktop-toolbar-gedrueckt.*.png`, 2x, macOS 26): Die Einträge stehen ohne Fläche in einer Glas-Kapsel; unter der Maus liegt ein Kreis von 27 pt um das Symbol, hell Schwarz mit ≈ 5 % (#F2F2F2 auf Weiß), dunkel Weiß mit ≈ 9 % (#3A403F auf #262C2B), gedrückt Schwarz 10 % (#E6E6E6) bzw. Weiß 15 % (#494F4E). Der Look zeichnet flache Buttons (`ControlState::Flat`) so, als Kapsel über ihr Rechteck (um ein Symbol ein Kreis). Der Overlay-Scrollbalken ist nicht gemessen.

## 5. Lücken und Folgerungen für die Umsetzung

- **Fensterhintergrund Hell:** `windowBackgroundColor` liefert hier #FFFFFF; das System kann im echten Fenster einen anderen Wert mit Material zeigen. Gegen einen Screenshot prüfen.
- **Checkbox und Radio-Button:** Der Look zeichnet die Ecken der Checkbox mit 5,5 pt Kreisradius,
  Häkchen (Linienzug (3,95 | 8,7) – (6,95 | 12,05) – (11,8 | 4,65), 2 pt, runde Enden), Strich
  (6,5 × 2 pt) und Punkt (Ø 5 pt) sind an die Referenzbilder angepasst (Punkte im 16-pt-Kästchen).
  Nicht gemessen: aus und deaktiviert (der Look nimmt die Aus-Farbe mit 50 % Deckkraft), gedrückt
  (aus wie der gedrückte Button, an wie der gedrückte Default-Button). Die Markierung deaktiviert
  ist Weiß mit 50 % Deckkraft (gemessen).
- **Fensterrahmen:** Der Look zeichnet die Außenlinie 1 pt breit (hell Schwarz 20 %, dunkel #525554)
  als Ring mit 18 pt an allen Ecken; NewGUI schneidet den Inhalt unten auf 17 pt (`ContentShape()`,
  NewGUI-Spezifikation 18.16). Der Schatten ist ein Kranz aus 16 Ringen mit linear fallender
  Deckkraft, 22 pt über, 31 pt neben und 50 pt unter dem Rahmen, am Rahmen 19 % hell und 33 %
  dunkel; macOS zeichnet ihn weich und unten stärker als seitlich. Klicks auf den Schatten gehen an
  das Fenster darunter, wo das Fenstersystem eine Eingabeform kennt. Die Symbole × − + unter der Maus siehe
  die Tabelle oben (gemessen am ×). Gedrückt siehe die Tabelle oben. Nicht gemessen: die Leiste eines schwebenden Fensters (wie die
  normale) und wo das Fenster seine Größe ändert (der Look: unten rechts über die ganze Rundung der Ecke, 18 pt in den Inhalt hinein (in einem kleinen Fenster
  höchstens ein Drittel des Inhalts), und 5 pt hinaus in den Schatten; mit 3 pt im Inhalt lag die Fläche ganz in der
  durchsichtigen Rundung und war nicht zu treffen, mit 8 pt tat der innere Teil der Rundung nichts, beides
  `desktop-test-macos.md`, der zweite Fall mit `frame-trace.txt` belegt; an den übrigen Rändern und Ecken wie macOS von
  der Außenlinie bis 4 pt hinaus in den Schatten, die untere linke Ecke ebenfalls über die Rundung, die oberen 8 pt die
  Ränder entlang, damit der Schließen-Button frei bleibt, `ResizeAreas()`, NewGUI-Spezifikation 18.9,
  Schnittstellenversion 16; nicht gemessen). Ein Fenster, schmaler als
  seine Buttons, behält eine Leiste von 78 pt.
- **Slider und Fortschrittsbalken:** Der Knopf füllt den Rahmen, den `BSlider` ihm gibt (18 × 14 bei der Spurdicke 6, macOS 20 × 16). Ohne eigene Füllfarbe der Anwendung füllt der Look den Teil vor dem Knopf in der Akzentfarbe, wie macOS. Nicht gemessen: der Schatten des Knopfs genau (der Look legt Ringe mit 3, 2 und 1,5 % Schwarz um ihn, macOS zeichnet ihn weich), ein deaktivierter Slider (Füllung wie ein deaktivierter Akzent, Knopf halb zum Fensterhintergrund) und ein fokussierter (Ring in der Fokusfarbe um den Knopf). Die Teilstriche sind Punkte (Quadrate von 2 pt, leicht gerundet, #C1C1C1 / #525252 als Mittel aus Innerem und Rand), 4 pt neben der Spur, wo Haiku seine Striche setzt. macOS hat nur einen Knopf; Haikus Dreieck-Knopf zeichnet der Look wie ihn.
- **Popup-Button:** `BMenuField` zeichnet den Rahmen um seine Menüleiste (der Look: Fokusring im 3-pt-Rand und 0,5 pt über der Fläche, wie beim Button), die Leiste ihren Hintergrund mit dem Doppelpfeil. Deaktiviert (`popup-disabled.*.2x.png`): die Fläche des deaktivierten Buttons (#F5F5F5 / #262626), der Doppelpfeil die Textfarbe mit 30 % (#B6B6B6 / #5C5C5C, wie die Winkel des deaktivierten Steppers); gegen das Bild 98,7 %. Ein Button mit Popup-Verhalten (`BButton`, `DrawButtonWithPopUpBackground()`, ein Pull-down-Button) ist der Push-Button mit einem Winkel nach unten an der Stelle des Doppelpfeils (nicht gemessen; macOS zeigt beim Pull-down-Button einen Winkel). Die Beschriftung bleibt bei offenem Menü, wie sie ist (`HighlightsMenuFieldLabel()`); Haiku hinterlegt sie in der Auswahlfarbe, im Look war das Blau.
- **Gruppenbox und Trennlinie:** Die Box ist eine gefüllte Fläche ohne Rand (Radius 11,5 pt als Kreis, an `box.*.2x.png` angepasst; der Kreis-Fit der Tabelle in 1 ergab 13), ihr Titel steht darüber. NewGUI legt die Views in der Box auf die Fläche und setzt den Titel darüber, weil der Look die Fläche nennt (`GroupBackground()`, NewGUI-Spezifikation 18.11). Nicht gemessen: der Abstand des Inhalts vom Rand der Fläche (der Look nimmt 6 pt, mehr als die Ecken brauchen) und Schrift und Lage des Titels (NewGUI zeichnet ihn fett wie Haiku, ab x = 10; macOS normal, kleiner). Die Trennlinie (`BSeparatorView`, eine Box von 1 pt Höhe) und die Ränder von `DrawBorder()` (Unterkante der Menüleiste, schlichte Tab-Ansicht) sind 1 pt in der Randfarbe der Controls.
- **Tab-Ansicht:** Die Tabs sind ein Segmented Control (Spur 8 % über dem Untergrund, gewähltes Segment in der Akzentfarbe mit weißer Beschriftung), mittig auf der Oberkante der Fläche, die durch ihre Mitte läuft; NewGUI ordnet sie so an, weil der Look es verlangt (`TabBar()`, NewGUI-Spezifikation 18.12). Die Seiten haben die Fläche der Gruppenbox, Radius 5 und einen weichen Rand von 1 pt (`DrawTabContentFrame()`, NewGUI-Spezifikation 18.13). Die Tabs sind 24 pt hoch bei 13 pt Schrift (`ControlHeight()`). Abweichungen: Die Breite der Tabs berechnet `BTabView` aus der Schrift (macOS: je Beschriftung); macOS rückt die Fläche 7 pt vom Rand der Ansicht ein, NewGUI nicht. Nicht gemessen: Trennlinien zwischen zwei nicht gewählten Segmenten (der Look zeichnet keine), ein deaktivierter Tab (Akzent wie deaktiviert), der Fokus (NewGUIs Strich unter dem Label). Ein eigenständiges Segmented Control hat NewGUI nicht.
- **Textfeld:** ein Ring von 1 pt (#E8E8E8 / #272727), außen 6 pt gerundet, innen die Dokumentfarbe; mit dem Tastaturfokus zusätzlich der Fokusring (siehe „Fokusring“). Das Feld liegt deshalb 2 pt innerhalb des Controls; der Rand nimmt den Teil des Fokusrings außerhalb auf (`ControlHeight()` 4 pt höher, `TextControlInsets()` je 2 pt mehr). Die Text-View liegt 4 pt von den Seiten des Felds und 3 pt von oben und unten (`TextControlInsets()`, NewGUI-Spezifikation 18.13), so dass die gerundeten Ecken frei bleiben; an die Stelle angepasst, an der macOS die Auswahl beginnt. Braucht die Zeile der Schrift mehr Platz, liegt die Text-View in der Mitte des Felds, oben und unten mindestens um den Ring vom Rand; reicht auch das nicht, wird das Feld höher (`ControlHeight()`). Mit NewGUIs Noto Sans in 12 pt (Zeile 18 pt, dazu 1 pt darüber und darunter) bleibt das Feld 22 pt hoch, die Text-View liegt 1 pt vom Rand; mit 3 pt schnitt sie die Unterlängen ab (`desktop-1b.hell.png`). Deaktiviert ist der Ring derselbe, nur der Text grauer (`textfield-disabled.*`). Such- und Combo-Feld hat NewGUI nicht (Haiku auch nicht). Ausgewählter Text liegt hellblau hinterlegt (#B3D7FF / #3F638B, `TextSelectionBackground()`, NewGUI-Spezifikation 18.18), der Text behält seine Farbe; NewGUIs Voreinstellung, Haikus Invertieren, machte die Auswahl schwarz (`desktop-test-macos.md`).
- **Split-View:** Der Teiler (`DrawSplitter()`) ist macOS' dünner Teiler von `NSSplitView`: der Hintergrund und in der Mitte eine Linie von 1 pt in der Farbe der übrigen Linien (#E6E6E6 / #343434), gedrückt gleich. Nicht gemessen (kein Referenzbild); vorher zeichnete NewGUIs flacher Look hier helle Kanten, auf einer dunklen Seite ein weißer Balken (`desktop-1.dunkel.png`).
- **Scrollbalken:** über dem Inhalt (`ScrollBarsOverlay()`, NewGUI-Spezifikation 18.15), wie macOS' Voreinstellung; NewGUI zeigt ihn beim Scrollen und blendet ihn aus. Gemessen in echten Fenstern (2x), nicht an `scroller-*-overlay.*` (`drawKnob` kennt den Zustand unter der Maus nicht):
  - ohne Maus (`screenshots/overlay-scroller-idle.{light,dark}.png`, Demo-Fenster): nur der Knopf, eine Kapsel von 6 pt, 2,5 pt vom Rand der Scroll-View, #808080 / #9D9E9E, ohne Saum;
  - unter der Maus (`screenshots/menu.light.png`, `menu-dark.png`): Knopf und Spur 11 pt breit, ebenfalls 2,5 pt vom Rand; der Knopf #7A7A7A / #A2A4A3, die Spur eine Kapsel #F3F3F3 / #313533, die 3 pt vor den Enden der Scroll-View endet.

  Der Look zeichnet es so; den Knopf rückt er an seinen Enden 3 pt ein (nicht gemessen). Wählt die Anwendung den Legacy-Stil (`BScrollBarInfo::style`), im Legacy-Stil (siehe 4), ohne Pfeile (`HasScrollBarArrows()`), dunkel mit Saum um den Knopf (#242424); ohne etwas zu scrollen ein leerer Schlitz. Der Rahmen einer Scroll-View ist eine Linie von 1 pt in der Randfarbe der Controls (gemessen #E5E5E5 / #353535).
- **Maße:** Bei macOS' Systemschrift von 13 pt sind Push- und Popup-Button 24 pt hoch, das Textfeld mit Ring 24, die Tabs 24 (`metrics.txt`), Checkbox und Radio-Button 16, der Slider-Knopf 20 × 16, der Switch 54 × 24. Der Look nennt NewGUI diese Maße (`ControlHeight()`, `SliderThumbSize()`, `SwitchSize()`, NewGUI-Spezifikation 18.13 und 18.14), mit der Schrift skaliert (bei NewGUIs 12 pt: 22, 15, 18 × 15, 50 × 22); Buttons und Popup-Buttons bekommen den Rahmen für den Fokusring dazu (3 pt je Seite bei 13 pt, aufgerundet skaliert, bei 12 pt also 3: 28 statt 22), Textfelder 2 pt je Seite (26 statt 22).
- **Fokusring** (`screenshots/desktop-fokus-*.png`, 2x, Desktop-Test 2026-12-05): 3,5 pt breit, in der Fokusfarbe mit 50 % (#0067F4 / #1AA9FF; im Screenshot #95B3F6 über Weiß, Rohwerte in Display P3). Am Button „Abbrechen“ liegt er 3 pt außerhalb der Fläche und 0,5 pt über ihr (die Fläche 46 statt 48 px hoch sichtbar, der Ring von 386 bis 445 px um die Fläche von 392 bis 439 px), am Textfeld 2 pt außerhalb und 1,5 pt über dem Rand (der Ring des Felds scheint durch). Der Look zeichnet ihn so: am Button den äußeren Teil im Rahmen (`DrawButtonFrame()`, `FrameInsets()` 3), den inneren über der Fläche (`DrawButtonBackground()`), am Textfeld in dem Raum, den das Control um das Feld lässt (`DrawTextControlBorder()`). Vorher waren es 2 pt, am Button ganz außen, am Textfeld ganz innen an Stelle des Rings. Weitere Controls (`desktop-fokus3-*.png`, 2x):
  - **Checkbox und Radio-Button:** wie am Button, 3 pt außerhalb des Kästchens und 0,5 pt darüber. Der Look zeichnet ihn so; NewGUI lässt den Platz dafür um das Kästchen (`MarkFocusInsets()` 3 pt bei 13 pt, aufgerundet skaliert, NewGUI-Spezifikation 18.14, Schnittstellenversion 23). Checkbox und Radio-Button werden dadurch 6 pt breiter und höher, die Beschriftung rückt 3 pt nach rechts. Vorher lag ein Ring von 2 pt innen im Kästchen.
  - **Slider:** 3,5 pt um den Knopf (`DrawSliderThumb()`); vorher ein Strich von 2 pt über seinem Rand.
  - **Farbfeld (Standard-Stil):** kein halbtransparenter Ring, sondern sein Ring von 3 pt deckend im Akzent (#0077F9 / #067DFF, im Screenshot #3375F0), wie bei offenem Farbwähler. Minimal und erweitert nicht gemessen (Rand von 2 pt in der Fokusfarbe).
  - Nicht gemessen: der Popup-Button (der Look nimmt den des Buttons).
- **Switch** (`BSwitch`, neu in NewGUI): Spur in der Akzentfarbe (aus: das Grau der Checkbox), Knopf 60 % so breit wie der Switch, 2 pt eingerückt, mit einem Schatten aus zwei Ringen (macOS zeichnet ihn weich). Der Knopf ist auch deaktiviert deckend: hell #FFFFFF, dunkel Weiß 85 % über der Spur (aus #E1E1E1, deaktiviert an #DCE4EC, deaktiviert aus #DFDFDF); nur die Spur wird blasser. Gemessen (`switch-*.{light,dark}.2x.png`, Spur in der Mitte des linken Endes):

  | Zustand | hell | dunkel | Look |
  |---|---|---|---|
  | an | #0077F9 | #067DFF | stimmt (Akzent) |
  | aus | #E6E6E6 | #343434 | stimmt (Grau der Checkbox) |
  | deaktiviert an | #8FC2FB | #154981 | stimmt (wie die deaktivierte Checkbox) |
  | deaktiviert aus | #F2F2F2 | #292929 | stimmt: Grau der Checkbox mit 50 % Deckkraft |
  | gedrückt an | #006DE4 | #1B88FF | hell Akzent 10 % dunkler; dunkel 9 % zu Weiß hin (macOS hellt auf) |
  | gedrückt aus | #D2D2D2 | #494949 | die gemessenen Werte |

  Nicht messbar: der Knopf des gedrückten Switchs. macOS zeichnet ihn dann als eigene Layer, die `cacheDisplay` nicht erfasst; im Bild fehlt er, nur die Spur ist belastbar. Das Drücken kommt als synthetisches `leftMouseDown` an das Fenster (öffentliche API), die Maus bleibt unten, bis die Bilder gemacht sind.
- **Stepper:** Die beiden Buttons eines Spinners sind ein Stepper (`HasStepper()`), übereinander; der Look zeichnet die Hälften (`DrawStepperButton()`). Gemessen (`stepper-pressed-up/down`, `stepper-disabled`): Gedrückt färbt sich nur die gedrückte Hälfte, #D4D4D4 / #444444 (genau wie `button-pressed`); die andere Hälfte, die Linie in der Mitte und die Winkel bleiben (die Linie liegt in der gedrückten Hälfte unter deren Farbe). Deaktiviert: Hälften #F5F5F5 / #262626 (wie `button-disabled`), Linie #E3E3E3 / #363636, Winkel #B6B6B6 / #5C5C5C, das sind ≈ 30 % der Winkelfarbe über der Fläche (hell 0,30, dunkel 0,29). Der Look zeichnet beides so.
- **Menü:** Ecken 13 pt (NewGUI rundet das Popup, `MenuCornerRadius()`, NewGUI-Spezifikation 18.16), das Material: wo die Plattform Materialien hat (macOS, NewGUI-Spezifikation 18.20), macOS' Glas hinter dem Popup (`NSGlassEffectView`; im Desktop-Test vom 2026-12-05 unter fünf Ansichten dem nativen Menü am nächsten), darüber die Tönung (`MaterialTint()`): hell Schwarz mit 3 %, dunkel Weiß mit 4 %. Gemessen über NewGUIs Fenster (`screenshots/desktop-glas2-nativ.*.png` gegen `desktop-glas2-glass.*.png`, 2x): Über Weiß zeigt macOS' Menü #F0F6FA bis #F3F9FD, das Glas ohne Tönung #FAFAFA (mit: #F2F2F2); über #1E1E1E macOS #222629 bis #262A2D, das Glas #1D1D1D (mit: #262626). Den bläulichen Stich nimmt macOS' Menü wohl vom Schreibtisch; der Look tönt neutral. Sonst deckend in der gemessenen Farbe. Der Rand (`screenshots/menu.light.png`, `menu-dark.png`, `desktop-glas2-nativ.*.png`, 2x): außen eine Linie von 0,5 pt über dem, was hinter dem Menü liegt, hell Schwarz ≈ 20 % (#B2B2B2 über #DDDDDD, #BCBCBC über #E8E8E8, #989898 über #C3C3C3, #B3B3B3 über dem Schatten neben dem Menü), dunkel #060706; innen davon eine Lichtkante, hell 0,5 pt #FFFFFF, dunkel 1 pt Weiß mit 28 % (#5D615F und #666C6A über #242726). Der Look füllt das Menü deshalb nur innerhalb der Linie. Gegen die Screenshots stimmen die drei Randpixel links und rechts zu 82 % (hell) und 78 % (dunkel) überein; der Rest ist vor allem die linke Lichtkante, durch die macOS' Glas das Grün dahinter bricht. Die gewählte Zeile 5 pt eingerückt, Radius 7, in der Auswahlfarbe der Palette. Der Schatten (`MenuShadowInsets()`, `DrawMenuShadow()`, NewGUI-Spezifikation 18.16; gemessen an `screenshots/menu.light.png` und `menu-dark.png` auf dem Fenster darunter): schwarz, am Rand des Menüs oben 9 %, seitlich 13,5 %, unten 18 % (dunkel 10, 15, 23 %), über etwa 15–20 pt auslaufend, hell schneller als linear. Der Look zeichnet 16 Ringe um das Menü, 3 pt kleiner und 3 pt tiefer, 20 pt weit (oben 14, seitlich 17, unten 20 pt über das Menü hinaus), die Deckkraft hell mit dem Quadrat des Abstands von 17 % fallend, dunkel linear von 21 %; an die Screenshots angepasst. NewGUI macht das Popup dafür größer und lässt Klicks auf den Schatten durch, wo das Fenstersystem es kann. Über dem Glas zeichnet der Look den Schatten nur neben das Menü (`DrawContext::materials`): Jeder Ring wird das kleinste gerundete Rechteck um ihn und das Menü, neben dem Menü bleibt er wie gemessen. Den Schatten des Fenstersystems nimmt NewGUI nicht mehr (NewGUI #325): macOS 26 zeichnet um ein randloses Fenster einen dunklen Rand von 1 pt (am Rand ≈ 50 % Schwarz, dunkel ein heller Rand), den seine Menüs nicht haben (`screenshots/desktop-glas2-*.png`).
- **Menüeinträge** (`screenshots/menu.light.png`, 2x, vom äußeren Rand des Menüs): Zeilen von 24 pt, die Beschriftung 25,5 pt eingerückt, der Haken eine Linie von 1,9 pt mit runden Enden von (12 | +1,2) über (14,65 | +4,3) nach (19,4 | −2,7), y von der Zeilenmitte, in der Farbe der Beschriftung. Der Look nennt NewGUI die Ränder (`MenuItemMargins()`: links 25,5, oben und unten so, dass die Zeile mit NewGUIs Schrift 24 pt hoch wird, rechts Haikus) und zeichnet den Haken (`DrawMenuItemMark()`, NewGUI-Spezifikation 18.16, Schnittstellenversion 15). Der Haken ist an den Screenshot angepasst: 80 % der Pixel, wo eines der Bilder Tinte hat, stimmen überein; der Rest ist die Kante von macOS' Glyphe. Mit Haikus Rand (14 px) lag der Haken auf dem linken Rand des Menüs (`desktop-test-macos.md`). Ein Menüfeld öffnet sein Menü so weit links, dass die Beschriftung an ihrer Stelle bleibt.
- **Listen** (NewGUI-Spezifikation 18.17, aus Abschnitt 6): Der Look zeichnet die gewählten Zeilen selbst (`ListRowsByLook()`, `DrawListRow()`). In einer Liste (`BListView`, macOS' Tabelle) ist die Auswahl 10 pt von den Seiten eingerückt und mit 8,5 pt gerundet, in einer Gliederung (`BOutlineListView`) und einer Liste mit Spalten (`BColumnListView`) geht sie über die ganze Zeile, eckig. Mit dem Fokus hat sie die Auswahlfarbe der Palette (#0064E1 / #0059D1), ohne ihn #DCDCDC / #464646; die Schrift ist nur mit dem Fokus weiß (`ListRowTextColor()`). Die Farben stammen aus den gerenderten Bildern (`table-inset*.2x.png`, `outline-inset.*.2x.png`), die sRGB sind; die Screenshots tragen die Farben im Profil des Displays (#2A62D9 statt #0064E1) und liefern nur die Form. Der Winkel einer Gliederung (`DrawDisclosure()`) ist ein Chevron, die Arme 3,5 pt von der Spitze zu jeder Seite und 3,5 pt tief, 1,5 pt stark mit runden Enden, #7F7F7F / #9A9A9A (aus `outline-inset.*.2x.png`). Die Zeilen sind mindestens 24 pt hoch (`ListRowHeight()`, Schnittstellenversion 14), der Text in der Mitte; in einer Liste beginnt er 19 pt vom linken Rand, 9 pt innerhalb der Auswahl (`ListRowTextInset()`), in einer Gliederung beim Abstand der Beschriftung wie bisher.
- **Spaltenköpfe** (aus Abschnitt 6, Farben aus `table-columns.*.2x.png`, sRGB): eine Leiste von 28 pt (`ColumnTitleHeight()`) auf dem Hintergrund der Liste, ohne Button (`DrawColumnTitleBackground()`); vor jedem Kopf eine Linie 1 × 16 pt, 6 pt unter der Oberkante (wie macOS vor dem ersten und zwischen den Köpfen, keine nach dem letzten), #E5E5E5 / #424242, unter der Leiste eine Linie von 1 pt, #E5E5E5 / #383838 (`DrawColumnTitleSeparator()`). Die erste Sortierspalte hat einen Chevron 7 × 4,5 pt, 1 pt stark, 7 pt links der Linie nach ihrem Kopf und 0,75 pt unter der Mitte, aufsteigend nach oben, #7F7F7F / #9E9E9E (`SortIndicatorFrame()`, `DrawSortIndicator()`), ihr Titel fett (`BoldSortedColumnTitle()`, macOS: halbfett). Gegen das gerenderte Bild stimmen Linien und Chevron zu 99,6 % überein, der Chevron allein zu 96,5 %.
- **Source List** (NewGUI-Spezifikation 18.17, Schnittstellenversion 19, aus Abschnitt 6): Eine Liste, die die Anwendung als Seitenleiste markiert (`BListView::SetSidebar(true)`, auch eine `BOutlineListView`), zeichnet der Look wie macOS' Source List:
  - **Hintergrund** über die ganze Liste #E4E4E4 / #3A3A3A (`ListBackground()`; `outline-sourcelist.*.2x.png`, sRGB; die Screenshots zeigen #E4E5E4 / #494B4A, getönt wie dort auch der Fensterhintergrund #292B29 statt #1E1E1E).
  - **Auswahl** eingerückt und gerundet wie in einer Tabelle; mit Fokus #006FFB / #00A2FF, mit einem anderen Systemakzent dieser; ohne Fokus #DADADA / #464646 mit dem Text im Akzent, #007AFF (`DrawListRow()`, `ListItemTextColor()`).
  - **Winkel** an derselben Stelle wie in einer Gliederung, aber dunkler: #656565 / #C6C6C6 (`DrawListLatch()`).
  - **Farben der Screenshots:** Ihre Rohwerte liegen in Display P3 (macOS' Rot #FF0000 erscheint dort als #EA3323, genau der P3-Wert); umgerechnet nach sRGB wird die Auswahl der Tabelle #2A62D9 zu #0364E1, wie `cacheDisplay` sie zeigt (#0064E1). Ebenso umgerechnet: #006DF2 → #006FFB, #259FFF → #00A2FF, #3478F6 → #007AFF. Die Grauwerte bleiben gleich; die Auswahl ohne Fokus hat in hell und dunkel denselben Abstand zum getönten Hintergrund der Screenshots wie im Look zum neutralen (geschätzt, kein `cacheDisplay`-Wert).
  - **Abweichungen:** Die Rollbalkenansicht um die Liste behält ihren Rand; macOS' Seitenleiste hat keinen, die Anwendung wählt `B_NO_BORDER`. Das durchscheinende Material der Seitenleiste ist deckend.
- **Zeilen einer Gliederung** (NewGUI-Spezifikation 18.17, Schnittstellenversion 20, `OutlineRow()`): Der Look legt Winkel und Element wie macOS an: die Mitte des Chevrons 18,5 pt vom linken Rand und 1 pt unter der Zeilenmitte (gemessen offen 18 pt und 1,5 pt, zu 19 pt und 0,75 pt; der Klick trifft ein Quadrat von 14 pt darum), das Element ab 27 pt (die Tinte von SF beginnt etwa 1 pt rechts davon, im Screenshot ab 28 pt), je Ebene 13 pt weiter, in der Source List 12 pt. Der Text beginnt ohne weiteren Einzug am Element (`ListRowTextInset()` 0).
- **Farbfeld** (NewGUI `BColorWell`, Spezifikation 18.19, Schnittstellenversion 21, aus Abschnitt 6, `colorwell-*.*.2x.png`, sRGB): `ColorWellSize()` 48 × 24 pt (Default, Minimal), 72 × 24 pt (Expanded); `DrawColorWell()`:
  - **Default:** Kapsel mit Ring von 3 pt, #E6E6E6 / #343434 (die Screenshots zeigen dunkel #3E403E, getönt), darin die Farbe als Kapsel 42 × 18 pt.
  - **Minimal:** nur die Farbe als Kapsel.
  - **Expanded:** die Farbe 47 pt breit, mit 5 pt gerundet, 1 pt Luft, ein Knopf 24 × 24 pt (gerundet 5, Fläche des Buttons #EBEBEB / #303030) mit einem Farbkreis von 16 pt; der Farbton läuft im Uhrzeigersinn von Rot rechts, aber nicht gleichmäßig über den Winkel (gemessen alle 45°: 9°, 42°, 66°, 93°, 168°, 213°, 288°, 324°, dazwischen linear), zur Mitte hin linear zu Weiß.
  - **Rand der Farbe:** 1 pt, 10 % dunkler (Schwarz mit 10 %), in allen Stilen; kein eigener Strich darüber hinaus.
  - **Zustände, gemessen** (`colorwell-*-{disabled,active}.*.2x.png`, Referenzwerkzeug, `activate(true)` für offen):
    - **Deaktiviert:** das ganze Feld mit 50 % Deckkraft: Ring #F2F2F2 / #292929 auf dem Fensterhintergrund, Rot #FF7F7F / #8F0F0F, der Knopf #F5F5F5 / #262626. Im Farbkreis verblassen nur die Farben zum Knopf hin (hell zu ≈ #FBFBFB, 50 %), die weiße Mitte bleibt; dunkel sieht man das deutlich.
    - **Offen (Picker):** Default: der Ring im Akzent der Checkbox (`ControlMark`, #0077F9 / #067DFF), nicht im Blau des Default-Buttons. Expanded: nur der Knopf dunkler bzw. heller, #DFDFDF / #3A3A3A; die Farbe ohne Rand. Minimal: unverändert.
  - **Zustände, nicht messbar:** gedrückt (ein Druck hält die Maus im Werkzeug fest) Ring und Knopf in der Farbe des gedrückten Buttons; mit Fokus (`cacheDisplay` zeichnet keinen Fokusring, die Bilder mit Fokus gleichen denen ohne) der Ring bzw. ein Rand von 2 pt in der Farbe des Fokusrings.
  - **Picker:** NewGUIs Popup mit Haikus `BColorControl`, nicht macOS' Farbpalette oder Raster.
- **Abweichungen der Listen:** Der Text der Köpfe und Felder einer Spaltenliste beginnt bei NewGUIs Abstand (8 pt). Das passt zur ersten Spalte (Tinte im Bild 9 pt hinter der Linie davor, mit SFs Abstand also ab 8 pt), nicht zur zweiten (11 pt): macOS rückt die Spalten verschieden ein, ein einheitlicher Wert (früher hier „10 pt“) träfe keine von beiden besser. Ein Kopf wird nur fett, nicht halbfett: Haikus `BFontFace` kennt kein Halbfett, und die Testschriften haben keinen solchen Schnitt, an dem es sich prüfen ließe. Zwischen den Zeilen einer Spaltenliste zeichnet der Look keine Linien, wie macOS (`ColumnRowDividers()`, Schnittstellenversion 17). Nicht gemessen: der gedrückte Winkel (der Look zeichnet ihn wie den normalen), der gedrückte Kopf (6 % dunkler, dunkel heller), die Auswahl einer `.plain`-Tabelle.
- **Default-Button gedrückt** (`button-default-pressed.*.2x.png`): hell #006EE6 (das Akzentblau 10 % dunkler, wie
  geschätzt), dunkel aber **heller**, #1987FF (10 % zu Weiß hin), so wie der normale Button dunkel beim Drücken heller
  wird (#303030 zu #444444). Der Look nimmt die Regel für jeden gedrückten Akzent außer dem Switch (eigener, gemessener
  Wert), also auch für die gedrückte Checkbox und den Radio-Button „an“ (gemessen: #006BE1 / #1E8AFF,
  `checkbox-on-pressed.*.2x.png`, `radio-on-pressed.*.2x.png`; die Regel stimmt). Die Checkbox „aus“ gedrückt ist das Grau
  10 % dunkler bzw. 10 % zu Weiß hin, #CFCFCF / #484848 (`checkbox-off-pressed.*.2x.png`; geschätzt war #D4D4D4 /
  #444444).
- **Weiter offen:** Fenster-/Menüwerte stammen aus Handscreenshots, Genauigkeit ±1 pt. Die Symbole der Ampel erscheinen in NewGUIs Fenster live und im Screenshot (`desktop-ampel2.*.png`, `desktop-ampel3.*.png`); im ersten Versuch fehlten sie, weil ein Menü offen war und die Maus festhielt.
- **Abstand zur Menüleiste (hingenommen):** Ein Fenster lässt sich nur bis 24 pt unter die Menüleiste ziehen. macOS hält den Rahmen des Fensters unter ihr, und der reicht mit dem Schatten (`kShadowTop`, 22 pt) über die Titelleiste hinaus. `constrainFrameRect:toScreen:` fragt macOS' Ziehen nicht (NewGUI #321, wieder entfernt mit #322; Desktop-Test 2026-12-05).
- **Weiter offen, andere Plattformen:** Der Look zeichnet überall gleich (Skia), geprüft ist er auf dem Desktop aber nur unter macOS. Unter **Windows** schneidet der Schatten von Fenstern und Menüs vermutlich ab: NewGUI gibt dort die Fläche, die die Maus nimmt, mit `SDL_SetWindowShape()` an, und SDL setzt sie mit `SetWindowRgn()`, das auch das Gezeichnete beschneidet (unter macOS war es dieselbe Ursache, behoben mit NewGUI #304). Abhilfe in NewGUI: unter Windows die Klickfläche nativ statt über `SDL_SetWindowShape()`, danach ein Desktop-Test unter Windows; die Wege (`HTTRANSPARENT` allein reicht nicht) stehen in `docs/memo-zurueckgestellt.md`, ebenso die Seitenleiste aus Glas. Unter X11 setzt SDL nur die Eingabeform (`ShapeInput`), dort sollte der Schatten bleiben; ungeprüft.
- **Palette** (`maclook::MacPalette()`, umgesetzt): Die Rollen aus 3 und 4 sind auf `BColorWhich` abgebildet. Fenster, Dokument, Liste und Titelleiste #FFFFFF / #1E1E1E; Text #000000 / #FFFFFF; Text der Controls und Menüs 85 % (deckend auf dem Fenster: #262626 / #DDDDDD); Titel der Titelleiste aktiv und inaktiv; Außenlinie (hell: 20 % Schwarz auf Weiß = #CCCCCC); Button #EBEBEB / #303030; Rand der Controls wie die Trennlinie; Menü-Material #F8FBF9 / #282C2B, gewählte Menüzeile #1881EF / #246CD9; Auswahl #0064E1 / #0059D1; Checkbox an #0077F9 / #067DFF; Fortschritt und Hervorhebung #007AFF; Tastaturfokus #0067F4 / #1AA9FF; Link #0068DA / #419CFF. **Nicht gemessen**, deshalb Haikus Farbe: Tooltip, Schreibtisch, Glanz und Schatten, Scrollbalken-Knopf, Link-Zustände (Hover, besucht, aktiv), Erfolg, Fehler, Navigationspuls. Mit der Akzentfarbe des Systems (Abschnitt 3, „Akzentfarbe des Systems“; Tabelle `kSystemAccents` in `libmaclook/libmaclook/private/MacColors.hpp`):
- **macOS' Blau** (auch „Mehrfarbig“, #007AFF) behält die gemessenen Farben; es sind genau macOS' Töne dazu.
- **Eine andere Akzentfarbe von macOS:** Checkbox an, Fortschritt, Hervorhebung und gewählte Menüzeile nehmen sie unverändert. Gewählte Zeilen, Tastaturfokus und Textauswahl nehmen die Töne, die macOS daraus ableitet. Nicht gemessen ist, wie macOS damit Checkboxen und Menüzeilen färbt.
- **Eine fremde Farbe** (die Akzentfarbe eines anderen Systems) nehmen alle Akzentrollen unverändert, die Textauswahl bleibt macOS' Blau. Der Look nimmt die Akzentfarben aus der Palette: Default-Button `ControlHighlight`, Checkbox und Radio-Button an `ControlMark`, Tastaturfokus `KeyboardNavigation` mit 50 %. Gedrückt ist ein Akzent hell um 10 % dunkler, dunkel um 10 % heller (am Default-Button gemessen: #006EE6 / #1987FF), deaktiviert liegt er mit 44 % über dem Fensterhintergrund (an `checkbox-disabled.*.2x.png` angepasst: hell #8FC3FC statt gemessen #8FC2FB, dunkel #134881 statt #154981). Die übrigen Farben der Controls (Button grau, Kästchen aus) und des Fensterrahmens bleiben die gemessenen festen Werte.
- **Zeichnen:** Mit `FillRRect`, Kapseln, `FillRing` und Alpha reicht das Core-Profil C2 aus (keine Gradienten nötig); nur Schatten (Slider-Knopf, Menü, Fenster) verlangen `blurFilter` oder eine Ersatzzeichnung mit gestapelten Alpha-Flächen.

## 6. Listen, Gliederungen, Spaltenköpfe, Farbfelder

Quelle: `MacReference.swift` (`table-*`, `outline-*`, `colorwell-*`, Hell/Dunkel, 1x/2x, `NSTableView`, `NSOutlineView`, `NSColorWell` mit öffentlicher API) und die Handscreenshots `screenshots/listen-fokus-{tabelle,gliederung,sourcelist}.{light,dark}.png` (2x, Fenster „Listen“ aus `demo.sh lists`; Zeilen „Eins“ bis „Vier“, die zweite bzw. in den Gliederungen das erste Kind von „Eins“ gewählt).

**Was `cacheDisplay` nicht trägt:** Die Auswahl zeichnet es anders als das echte Fenster (Inset ohne Einzug und Rundung, Source List schwarz, Farbe #0064E1 statt #2A62D9). Deshalb stammen alle Werte zur **Auswahl, zum Spaltenkopf und zum Farbfeld** aus den Screenshots (Rohwerte im Display-Profil des Macs, wie beim Menü; deshalb z. B. das gewählte Rot #EA3323 statt #FF0000; Fensterhintergrund dunkel dort #292B29 statt #1E1E1E). Zeilenabstände und Textlagen stehen in den `*.2x.png` und stimmen mit den Screenshots überein. Längen in pt, Ränder ± 0,5 pt.

### Zeilen

| Maß | Wert | Quelle |
|---|---|---|
| Zeilenhöhe | 24 pt (Zeilenabstand und Auswahlband), alle Stile | `table-*.2x.png`, Screenshots |
| Textlage `.plain` | Text beginnt 11 pt vom linken Rand der Tabelle | `table-plain.*.2x.png` |
| Textlage `.inset` | Text beginnt 19 pt vom linken Rand (10 pt Einzug der Auswahl + 9 pt) | `table-inset.*.2x.png`, Screenshots |
| Schrift | SF 13 pt, Oberlängen 10 pt hoch; Farbe hell #272727, dunkel #DEDFDF | `*.2x.png`, Screenshots |

### Auswahl

| Zustand | Hell | Dunkel |
|---|---|---|
| Inset-Tabelle, mit Fokus | Fläche #2A62D9, Text #FFFFFF | #2457C9, Text #FFFFFF |
| Inset-Tabelle, ohne Fokus | Fläche #DCDCDB, Text wie unmarkiert (#222121) | #464645, Text #E3E3E3 |
| Gliederung `.inset`, mit Fokus | #2962D9, Text #FFFFFF | #2457CA, Text #FFFFFF |
| Gliederung `.inset`, ohne Fokus | #DCDCDC | #464646, Text #E3E3E2 |
| Source List, mit Fokus | #006DF2, Text #FFFFFF | #259FFF, Text #FFFFFF |
| Source List, ohne Fokus | #DADBDA, Text in Akzentblau (#3478F6) | #545655, Text #3478F6 |

Quelle: `screenshots/listen-fokus-*.png`.

| Maß | Wert |
|---|---|
| Einzug links und rechts, Inset-Tabelle und Source List | 10 pt (Auswahl 280 × 24 in der 160 pt breiten Tabelle, 320 × 24 in der 180 pt breiten Source List) |
| Ecken, Inset-Tabelle und Source List | Radius ≈ 8 pt (Kreis-Fit an die Ecke, 2x) |
| Gliederung `.inset` | **kein** Einzug, **keine** Rundung: die Auswahl füllt die Zeile bis zum Rand (`outline-inset` im Screenshot) |
| Tabelle mit Spaltenkopf | ebenfalls ohne Einzug und Rundung, Auswahl über die ganze Breite |
| Verbundene Auswahl aufeinanderfolgender Zeilen | `table-inset-multi.*.2x.png`: jede Zeile für sich gerundet (an der Fuge Kerben an den Ecken), der untere Punkt der oberen Zeile 10 % heller (#1A74E4 / #1A6AD6 statt #0064E1 / #0059D1). Der Look zeichnet es so: jede Zeile für sich gerundet, und kommt die Zeile mit `ControlState::SelectedBelow` (NewGUI-Spezifikation 18.17, Schnittstellenversion 23), den letzten Punkt zwischen den Ecken in Weiß mit 10 %. Gegen das Bild 98,8 %, die Fuge 327 bzw. 328 von 328 Pixeln |
| `.plain`-Tabelle, Auswahl | nicht messbar (`cacheDisplay` zeichnet die Auswahl falsch, im Screenshot-Fenster fehlt eine Plain-Tabelle) |
| Auswahl in `cacheDisplay` | siehe oben, nicht zu verwenden |

### Gliederung und Source List

| Maß | Wert |
|---|---|
| Winkel (Disclosure) zu | 5 × 8,5 pt, Mitte 19 pt vom linken Rand der Gliederung, 0,75 pt unter der Zeilenmitte |
| Winkel auf | 8 × 5 pt, Mitte 18 pt vom linken Rand, 1,5 pt unter der Zeilenmitte |
| Strichstärke | ≈ 1,5 pt (aus dem Querprofil, grob) |
| Farbe `.inset` | #7F7F7F hell / #9F9F9F dunkel |
| Farbe `.sourceList` | #656565 hell / #C6C7C6 dunkel (ohne und mit Fokus gleich) |
| Einzug je Ebene | 13 pt: Tinte des Texts „Eins“ ab 28 pt, des Kinds ab 41 pt, im Fenster wie in `cacheDisplay` (früher hier „11 pt, Eins bei 30“: verlesen, nachgemessen in `listen-fokus-tabelle.*.png`) |
| Source List, Hintergrund | #E4E5E4 hell / #494B4A dunkel, deckend über die ganze Fläche (kein Rand); Fensterhintergrund #FFFFFF / #292B29 |
| Source List, Unterschied zur Inset-Gliederung | Hintergrund getönt; Auswahl mit 10 pt Einzug und 8 pt Rundung (die Inset-Gliederung hat beides nicht); dunklere Winkel; Text „Eins“ ab 28 pt, Kinder ab 40 pt (Einzug 12 pt; Inset: 41 pt) |

Quelle: `outline-*.*.2x.png`, `screenshots/listen-fokus-*.png`.

### Spaltenkopf

| Maß | Wert |
|---|---|
| Höhe | 28 pt (27 pt Kopf + 1 pt Linie darunter) |
| Hintergrund | keiner: Fensterfarbe (#FFFFFF / #292B29) |
| Linie unter dem Kopf | 1 pt, #E5E5E5 hell / #434543 dunkel, über die ganze Breite |
| Trennlinien zwischen Spalten | 1 pt, 16 pt hoch (6 pt Abstand oben und unten), #E5E5E5 / #4D4F4D; vor „Name“ bei 9 pt und nach der Spalte bei 134 pt vom linken Rand |
| Text | „Name“ (sortierte Spalte) halbfett, #222221 hell / #FFFFFF dunkel; „Größe“ normal, #212120 / #FFFFFF; erster Text 19 pt vom linken Rand |
| Sortierpfeil (aufsteigend) | Winkel 7 × 4 pt, Farbe #7F7F7E hell / #A9ACAA dunkel, 7 pt vor der Trennlinie rechts in der Spalte (x 120–127 pt) |

Quelle: `screenshots/listen-fokus-tabelle.*.png`. Die Zeile „Eins“ liegt in beiden Bildarten unter dem Kopf (die Tabelle beginnt unter dem schwebenden Kopf); gemessen sind nur „Zwei“ bis „Vier“.

### Farbfeld (Rot, #FF0000 gesetzt)

| Stil | Größe | Form |
|---|---|---|
| `.default` | 48 × 24 pt | Kapsel (Radius 12), Ring #E6E6E6 hell / #3E403E dunkel, Farbfläche 42 × 18 pt mit 3 pt Einzug rundum, Radius 9 (Kapsel) |
| `.minimal` | 48 × 24 pt | Kapsel (Radius 12), nur die Farbe, kein Ring |
| `.expanded` | 72 × 24 pt | Farbfeld 48 × 24 pt, Radius ≈ 6, danach 0,5 pt Luft und ein Knopf 24 × 24 pt, Radius ≈ 6, Fläche #ECECEC hell / #393B39 dunkel, mit dem Farbkreis (Ø ≈ 16 pt) |

Rand der Farbfläche (Breite, Farbe) bei `.default`: Ring 3 pt (siehe oben); bei `.minimal` und `.expanded` kein Rand (die Kante ist 1–2 Pixel dunkler als die Fläche, ≈ #D32E1F auf #EA3323, also kein eigener Strich). Quelle: `colorwell-*.*.2x.png`, `screenshots/listen-fokus-tabelle.*.png`.
