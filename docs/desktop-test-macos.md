# Desktop-Test des macOS-Looks

Prüfung des Looks mit selbst gezeichneten Rahmen auf einem echten macOS-Desktop (Anleitung:
`.github/prompts/desktop-test-macos.prompt.md`). Bildschirmaktionen und Screenshots machte der Benutzer, Bauen, Starten
und Bericht der Agent. Am Code wurde nichts geändert.

# Durchgang 2026-12-06: offene Messbilder (Referenzbilder, Fokusring, Ampel, Werkzeugleiste)

| | |
| --- | --- |
| Datum | 2026-12-06 |
| macOS | 26.7.3 |
| Stand | `a4dbb49` |
| Programm | natives Demo (`tools/mac-reference/run.sh`, `demo.sh`, `demo.sh toolbar`) |

`AppleKeyboardUIMode` war vorher 2 (Tastaturnavigation an) und blieb unverändert; es war nichts zurückzustellen. Das
Referenzfenster zeigte „Tastaturnavigation an“. Am Code wurde nichts geändert.

**Teil R, Referenzbilder** (`run.sh` ohne Fehler): nach `mac-reference/` kopiert, je `.light`/`.dark`, `1x`/`2x`:
`checkbox-on-pressed`, `checkbox-off-pressed`, `radio-on-pressed`, `popup-disabled`, `table-inset-multi`.

- `cmp` gegen die ungedrückten `.light.2x`-Bilder: `checkbox-on`, `checkbox-off` und `radio-on` sind **verschieden**
  vom gedrückten Bild; der Druck ist angekommen.
- `table-inset-multi.light.2x.png`: zwei Zeilen („Zwei“, „Drei“) sind blau hinterlegt.

| Schritt | hell | dunkel |
| --- | --- | --- |
| A Fokusring Checkbox | gemacht | gemacht |
| A Fokusring Radio | gemacht | gemacht |
| A Fokusring Slider | gemacht | gemacht |
| A Fokusring Farbfeld | gemacht (zweiter Versuch) | gemacht |
| B1 Ampel mit × − + | gemacht (zweiter Versuch) | gemacht |
| B2 Ampel gedrückt (ganzer Bildschirm) | gemacht | gemacht |
| C Werkzeugleiste, Papierkorb unter der Maus | gemacht | gemacht |
| C Werkzeugleiste, Papierkorb gedrückt (ganzer Bildschirm) | gemacht | gemacht |

Antworten des Benutzers: Tastaturnavigation „es steht an“; Papierkorb unter der Maus hinterlegt: hell „ja“, dunkel „ja“.
Bei B2 (Ampel gedrückt) ging das Fenster nach dem Loslassen in beiden Durchgängen zu; das Demo wurde neu gestartet.

Screenshots (`mac-reference/screenshots/`), geprüft beim Ablegen:

- `desktop-fokus3-checkbox.{hell,dunkel}.png`, `-radio`, `-slider`: jeweils nur das Control mit blauem Fokusring, kein
  Menü.
- `desktop-fokus3-farbfeld.{hell,dunkel}.png`: Farbfeld mit blauem Rahmen. Der erste helle Versuch zeigte nur einen
  hellgrauen Rand (Fokus lag nicht auf dem Farbfeld) und wurde wiederholt.
- `desktop-ampel4.{hell,dunkel}.png`: ganzes Referenzfenster, × − + in den drei Knöpfen sichtbar. Der erste helle Versuch
  zeigte keine Zeichen und wurde wiederholt.
- `desktop-ampel4-gedrueckt.{hell,dunkel}.png`: ganzer Bildschirm; der rote Knopf ist gedrückt (Zeiger darauf). Im
  Hintergrund sind Terminal und Demo-Fenster „Hintergrund“ zu sehen. (Nach der Auswertung auf die Ecke des Fensters
  zugeschnitten.)
- `desktop-toolbar.{hell,dunkel}.png`: ganzes Fenster „Werkzeugleiste“, Papierkorb hinterlegt.
- `desktop-toolbar-gedrueckt.{hell,dunkel}.png`: ganzer Bildschirm; der Papierkorb ist gedrückt (Zeiger darauf). Im
  Hintergrund ist ein Browserfenster mit Anmelde-URL sichtbar; auf Wunsch des Benutzers trotzdem aufgenommen. (Nach
  der Auswertung auf die Titelleiste des Fensters zugeschnitten; das Browserfenster ist nicht mehr darauf.)

Ausgemessen und in den Look übernommen ist noch nichts; das folgt später.

# Kurzdurchgang 2026-12-05 (7): Menü ohne dunklen Außenrand (nach NewGUI #326), Fokusring, Ampel

| | |
| --- | --- |
| Datum | 2026-12-05 |
| macOS | 26.7.3 |
| Stand | `f8c2164` (Repository), `d41fbfc` (Submodul `external/NewGUI`, Merge von #326) |
| Programm | `ngui_example_button` (Skia-Preset) mit `ngui-look-mac-liquid-glass.so`; natives Demo `tools/mac-reference/demo.sh` |

Alle Builds liefen ohne Fehler. `AppleKeyboardUIMode` war vorher 2 (Tastaturnavigation an) und blieb unverändert; es
war nichts zurückzustellen. Am Code wurde nichts geändert.

| Schritt | hell | dunkel |
| --- | --- | --- |
| A Menü: dunkle, scharfe Außenlinie? | bestanden: „nein“ | bestanden: „nein“ |
| B1 Fokusring Button „Klick mich“ | bestanden (Rahmen am richtigen Button) | bestanden (Rahmen am richtigen Button) |
| B2 Fokusring Textfeld „Name:“ | Screenshot gemacht | Screenshot gemacht |
| B3 Button-Rahmen NewGUI vs. nativ | bestanden: „gleich breit“ | bestanden: „gleich breit“ |
| B3 Textfeld-Rahmen NewGUI vs. nativ | bestanden: „gleich breit“ | bestanden: „gleich breit“ |
| C1 Ampel mit × − + | bestanden (Zeichen sichtbar) | bestanden (Zeichen sichtbar) |

Screenshots (`mac-reference/screenshots/`), geprüft beim Ablegen:

- `desktop-glas4.hell.png`, `desktop-glas4.dunkel.png`: ganzes Menü „Zurücksetzen/Über“ mit Teil des Buttons; keine
  dunkle Außenlinie erkennbar, nur ein feiner heller Rand (dunkel).
- `desktop-fokus2-button.hell.png`, `desktop-fokus2-button.dunkel.png`: „Klick mich“ mit breitem blauen Fokusring;
  kein anderes Element hat den Ring (anders als im letzten Durchgang, wo hell „Option 12“ ihn hatte).
- `desktop-fokus2-textfeld.hell.png`, `desktop-fokus2-textfeld.dunkel.png`: Feld „Name:“ mit blauem Fokusring.
- `desktop-fokus2-button-nativ.dunkel.png`: natives „Abbrechen“ mit blauem Fokusring.
- `desktop-ampel3.hell.png`, `desktop-ampel3.dunkel.png`: die drei Knöpfe mit sichtbaren Zeichen × − +.

Der Vergleich der Ringbreiten beruht auf dem Augenmaß des Benutzers, nicht auf einer Pixelmessung.

# Kurzdurchgang 2026-12-05 (6): Glas-Menüs mit Tönung (nach NewGUI #325), Fokusring, Ampel

| | |
| --- | --- |
| Datum | 2026-12-05 |
| macOS | 26.7.3 |
| Stand | `7f669ba` (Repository), `3c83232` (Submodul `external/NewGUI`, Merge von #325) |
| Programm | `ngui_example_button` (Skia-Preset) mit `ngui-look-mac-liquid-glass.so`, ohne `NGUI_MATERIAL`; natives Demo `tools/mac-reference/demo.sh` (nur hell) |

Alle Builds liefen ohne Fehler. `AppleKeyboardUIMode` war vorher 0 (aus); der Benutzer schaltete die
Tastaturnavigation für Teil B an und am Ende wieder aus. Am Code wurde nichts geändert.

Zeilen „macOS: material …“:

- hell: `NSGlassEffectView (glass) at 17 14 142 64, radius 13`
- dunkel: `NSGlassEffectView (glass) at 17 14 142 64, radius 13, dark`

## A Menüs aus Glas

| Schritt | hell | dunkel |
| --- | --- | --- |
| A1 natives Menü | Screenshot gemacht | Screenshot gemacht |
| A2 NewGUI-Menü | Screenshot gemacht | Screenshot gemacht |
| Helligkeit | bestanden: „etwa gleich hell, aber das native hat eine etwas leichte Färbung, ist blau“ | bestanden: „gleich“ |
| Durchscheinen des Blaus | bestanden: „etwa gleich stark, nur das Blau war etwas anders“ | bestanden: „gleich“ |
| Dunkle scharfe Außenlinie | **fehlgeschlagen**: „ja“ (soll nein sein) | **fehlgeschlagen**: „ja“ (soll nein sein) |
| Schatten | bestanden: „weich und blass“ | bestanden: „weich und blass“ |
| Eckige Stellen / dunkler Innenstreifen | bestanden: „nein“ | bestanden: „nein“ |
| Helle Lichtkante innen | – | bestanden: „ja“ |
| A4 Bedienen | bestanden: „ja/ja“ | bestanden: „ja/ja“ |

Befund: In beiden Schemata sieht der Benutzer um das NewGUI-Menü eine dunkle, scharfe Außenlinie, die das native Menü
nicht hat. Nicht weiter eingegrenzt (Ursache offen; Screenshots `desktop-glas3*.png` vergleichen).
Hell hat das native Menü eine leicht bläuliche Färbung, die beim NewGUI-Menü anders ausfällt.

## B Fokusring

| Schritt | Ergebnis |
| --- | --- |
| B1 nativ hell: Button „Abbrechen“ | bestanden (Ring sichtbar). Der Benutzer nahm das ganze Referenzfenster statt nur den Button auf. |
| B1 nativ hell: Textfeld | bestanden (Screenshot gemacht) |
| B2 hell: Button „Klick mich“ | bestanden: Rahmen ja (Tab-Reihenfolge lief zuvor über den Listeneintrag „Option 12“) |
| B2 hell: Feld „Name:“ | bestanden: Rahmen ja |
| B2 dunkel: Button „Klick mich“ | bestanden: Rahmen ja |
| B2 dunkel: Feld „Name:“ | bestanden: Rahmen ja |

Der Vergleich nativ gegen NewGUI ist anhand der Screenshots noch auszuwerten.

## C Ampel unter der Maus

| Schritt | hell | dunkel |
| --- | --- | --- |
| C1 × − + erscheinen | bestanden: „ja“ | bestanden: „ja“ |
| C1 verschwinden beim Verlassen | bestanden: „ja“ | bestanden: „ja“ |
| C3 × − + auf dem Screenshot | „ja“ | „ja“ |

Damit fehlen die Symbole live nicht; auch der Fensterscreenshot (Leertaste/Kamera) zeigt sie.

C2 Spur (`grep -E 'hover|window system' | tail -30`): Zeilen „hover …“ sind vorhanden (hell 27, dunkel mehr). Beispiele hell:

```
ngui frame: hover (41.390625, -11.464844): minimize button
ngui frame: hover (66.39453, -11.214844): zoom button
ngui frame: hover (18.386719, -22.90625): close button
```

Dunkel (letzte Zeilen):

```
ngui frame: hover (44.777344, -11.238281): minimize button
ngui frame: hover (55.515625, -18.683594): zoom button
ngui frame: hover (44.898438, -18.683594): minimize button
ngui frame: hover (59.703125, 2.3203125): none
```

Dunkel meldet die Spur `minimize button` und `zoom button`, aber keine Zeile `close button`, obwohl der Benutzer das
× im roten Knopf sah. Die Hover-Koordinaten liegen mit y ≈ −11 bis −23 über der Fensterkante, also im Rahmenbereich.

## Screenshots

Alle in `mac-reference/screenshots/`: `desktop-glas3-nativ.{hell,dunkel}.png`, `desktop-glas3.{hell,dunkel}.png`,
`desktop-fokus-button-nativ.hell.png`, `desktop-fokus-textfeld-nativ.hell.png`,
`desktop-fokus-button.{hell,dunkel}.png`, `desktop-fokus-textfeld.{hell,dunkel}.png`,
`desktop-ampel2.{hell,dunkel}.png`.

# Kurzdurchgang 2026-12-05 (5): Glas der Menüs, Ansichten verglichen (nach NewGUI #324), Fokusring, Ampel

| | |
| --- | --- |
| Datum | 2026-12-05 |
| macOS | 26.7.3 |
| Stand | `75b7bc5` (Repository), `d32fa06` (Submodul `external/NewGUI`, Merge von #324) |
| Programm | `ngui_example_button` (Skia-Preset) mit `ngui-look-mac-liquid-glass.so`, `NGUI_MATERIAL` je Ansicht; natives Demo-Fenster `tools/mac-reference/demo.sh` |

Alle drei Builds liefen ohne Fehler. Klicks und Screenshots machte der Benutzer. Abweichungen vom Ablauf: Das
Kontextmenü öffnete sich nur mit dem Zwei-Finger-Tipp (Rechtsklick mit der Maus öffnete es nicht). Das native Menü war
nicht „Text“, sondern ein anderes Menü der Menüleiste (der blaue Button war von „Text“ nicht verdeckt). Hell lief nur
das Menü mit `menu`, dunkel nur `menu` und `glass`, wie vorgesehen.

Zeilen „macOS: material …“ (`/tmp/ngui-<ansicht>.txt`):

| Ansicht | Zeile |
| --- | --- |
| `menu` hell | `NSVisualEffectView (menu)` (Menü 234 × 98 und 125 × 50) |
| `popover` hell | `NSVisualEffectView (popover) at 0 0 125 50, radius 13` |
| `hud` hell | `NSVisualEffectView (hud) at 0 0 125 50, radius 13` |
| `glass` hell | `NSGlassEffectView (glass) at 0 0 125 50, radius 13` |
| `glass-clear` hell | `NSGlassEffectView (glass-clear) at 0 0 125 50, radius 13` |
| `menu` dunkel | `NSVisualEffectView (menu) at 0 0 125 50, radius 13, dark` |
| `glass` dunkel | `NSGlassEffectView (glass) at 0 0 125 50, radius 13, dark` |

## A Glas der Menüs

| Punkt | hell | dunkel | Beobachtung |
| --- | --- | --- | --- |
| 1 Nativ | bestanden | bestanden | Screenshots `desktop-glas2-nativ.hell.png`, `desktop-glas2-nativ.dunkel.png`. |
| 2 `menu` | bestanden | fehlgeschlagen (Screenshot fehlt) | Hell: Der Button scheint durch (`desktop-glas2-menu.hell.png`). Dunkel: Benutzer „passt“, der Screenshot `desktop-glas2-menu.dunkel.png` liegt nicht vor. |
| 2 `popover` | bestanden | nicht geprüft | Hell: kein Unterschied zu `menu` erkennbar (`desktop-glas2-popover.hell.png`). |
| 2 `hud` | bestanden | nicht geprüft | Live durchscheinend, im Screenshot dagegen deckend (`desktop-glas2-hud.hell.png`); die Ansicht scheint beim Aufnehmen nicht mitzukommen. |
| 2 `glass` | bestanden | bestanden | Hell und dunkel durchscheinend, auch im Screenshot (`desktop-glas2-glass.hell.png`, `desktop-glas2-glass.dunkel.png`). |
| 2 `glass-clear` | bestanden | nicht geprüft | Durchscheinend, Screenshot wie live (`desktop-glas2-glass-clear.hell.png`). |
| 3 Am nächsten | `glass-clear` | `glass` (zu dunkel) | Hell kommt `glass-clear` dem nativen Menü am nächsten. Dunkel ist das Menü dunkler als das native. Zu Verwischung, Ecken, Text und Schatten je Ansicht machte der Benutzer keine Angaben: nicht prüfbar. |
| 4 Bedienen | bestanden | nicht geprüft | Mit `menu` hell: Eintrag „Reset“ wählbar, Menü schließt; Klick daneben schließt. |

## B Fokusring

| Punkt | hell | dunkel | Beobachtung |
| --- | --- | --- | --- |
| 5 Nativ | fehlgeschlagen (Screenshots fehlen) | Button und Textfeld vorhanden | `desktop-fokus-button-nativ.dunkel.png`, `desktop-fokus-textfeld-nativ.dunkel.png`; hell liegen die Screenshots nicht vor. |
| 6 NewGUI | fehlgeschlagen (Screenshots fehlen) | fehlgeschlagen (Screenshots fehlen) | `desktop-fokus-button.<hell\|dunkel>.png` und `desktop-fokus-textfeld.<hell\|dunkel>.png` liegen nicht vor. Beobachtungen zum Ring machte der Benutzer nicht. |

## C Ampel unter der Maus

| Punkt | hell | dunkel | Beobachtung |
| --- | --- | --- | --- |
| 7 Nativ | bestanden | bestanden | Symbole sichtbar (`desktop-ampel-nativ.hell.png`, `desktop-ampel-nativ.dunkel.png`). |
| 8 NewGUI | fehlgeschlagen | fehlgeschlagen | Unter der Maus erscheinen keine Symbole × − + (`desktop-ampel.hell.png`, `desktop-ampel.dunkel.png`). Reproduzierbar hell und dunkel: Maus über den roten Knopf des NewGUI-Fensters. |

# Kurzdurchgang 2026-12-05 (4): Menüs aus macOS' Glasmaterial (nach NewGUI #323)

| | |
| --- | --- |
| Datum | 2026-12-05 |
| macOS | 26.7.3 |
| Stand | `b74d6d3` (Repository), `6d47d84` (Submodul `external/NewGUI`, Merge von #323) |
| Programm | `ngui_example_button` (Skia-Preset) mit `ngui-look-mac-liquid-glass.so`, einmal hell, einmal dunkel |

Beide Builds liefen ohne Fehler. Klicks und Screenshots machte der Benutzer.

| Punkt | hell | dunkel | Beobachtung |
| --- | --- | --- | --- |
| 1 Durchscheinend | fehlgeschlagen | fehlgeschlagen | Hell: Das Menü ist nicht (halb) transparent, nichts scheint verwischt durch. Dunkel: nicht durchscheinend, hellgrau mit weißer Schrift. Das Material wirkt nicht (`desktop-glas.hell.png`, `desktop-glas.dunkel.png`). |
| 2 Form | nicht prüfbar (Material nicht sichtbar) | nicht prüfbar (Material nicht sichtbar) | Benutzer: Hell „wie vorher“, dunkel „ok“; ein Unterschied zum bisherigen deckenden Menü ist nicht erkennbar. |
| 3 Schatten | nicht prüfbar (Material nicht sichtbar) | nicht prüfbar (Material nicht sichtbar) | Wie Punkt 2: hell „wie vorher“, dunkel „ok“. Ob der Schatten von macOS stammt, ließ sich nicht beobachten. |
| 4 Vergleich | bestanden (Vergleich) | bestanden (Vergleich) | Das native Menü ist über demselben Hintergrund durchscheinend, das des Looks nicht (`desktop-glas-nativ.hell.png`, `desktop-glas-nativ.dunkel.png`). Helligkeit, Unschärfe, Rand und Schatten ließen sich daher nicht vergleichen. |
| 5 Bedienen | bestanden | bestanden | Eintrag wählen, Menü schließt, Auswahl ändert sich; Klick daneben schließt. |

Fazit: Das Glasmaterial erscheint auf dem Desktop weder hell noch dunkel; das Menü bleibt deckend. Ursache nicht
untersucht (Code bewusst nicht angefasst). Zu prüfen wäre, ob die `NSVisualEffectView` (`CocoaMaterials.mm`,
`NSVisualEffectBlendingModeBehindWindow`) hinter dem Menüfenster liegt und ob der Look das Menü noch deckend zeichnet.

# Kurzdurchgang 2026-12-05 (3): Menüleiste, Spur beim Vergrößern, Enter im Picker, Referenzbilder (nach NewGUI #320 und #321)

| | |
| --- | --- |
| Datum | 2026-12-05 |
| macOS | 26.7.3 |
| Stand | `64b7221` (Repository), `527085b` (Submodul `external/NewGUI`, Merge von #321; #320 liegt davor) |
| Programm | `ngui_example_button` (Skia-Preset) mit `ngui-look-mac-liquid-glass.so`, hell mit `NGUI_TRACE_FRAME=1`, dunkel ohne Spur |

Beide Builds liefen ohne Fehler. Klicks und Screenshots machte der Benutzer.

| Punkt | Ergebnis | Beobachtung |
| --- | --- | --- |
| 1 Nach oben ziehen | fehlgeschlagen | Die Titelleiste bleibt 24 pt unter der Menüleiste (Screenshot: Menüleiste endet bei 66 px, Titelleiste beginnt bei 114 px, Differenz 48 px = 24 pt; `desktop-menueleiste.hell.png`). Die Grenze von NewGUI #321 greift nicht. |
| 2 Spur dazu | fehlgeschlagen | 0 Zeilen „macOS: frame top … limited to …, allowed …“ in `frame-trace.txt` (226 Zeilen). macOS' Ziehen fragt `constrainFrameRect:toScreen:` im Fenster also nicht. |
| 3 Weiter oben loslassen | fehlgeschlagen | Mit dem Zeiger in der Menüleiste bleibt das Fenster mit Abstand unter der Titelleiste stehen und lässt sich nicht weiter schieben. Es verschwindet nicht unter der Menüleiste. |
| 4 Zurück | bestanden | Das Fenster folgt der Maus ohne Sprung. |
| 5 Spur beim Vergrößern | bestanden | Benutzer: funktioniert wie erwartet. `grep -c "ignores the mouse"` = 16, `grep -c "takes the mouse"` = 15, `wc -l` = 226; die Zeilen wechseln sich ab, keine Folge von „takes the mouse“. |
| 6 Enter im Picker (dunkel) | bestanden | Grün, Rot und Blau: Die Farbe ändert sich jedes Mal sofort, die Beschriftung zeigt den Farbcode, nicht „… geklickt“. |
| 7 Tastaturnavigation | bestanden | War vorher aus; der Benutzer schaltete sie für Punkt 8 ein und danach wieder aus. |
| 8 Rendern | bestanden | `tools/mac-reference/run.sh`: 212 Bilder, `metrics.txt`, `colors.txt`. |
| 9 Übernehmen | bestanden | 48 Bilder nach `mac-reference/` kopiert (`colorwell-{default,minimal,expanded}-{disabled,active}`, `colorwell-default-focused`, `button-default-pressed`, `button-focused`, `textfield-focused`, je hell/dunkel, 1x/2x). |

Zeilen mit `focused=` aus `metrics.txt`:

```
light colorwell-default-focused focused=yes
light button-focused focused=yes
light textfield-focused focused=yes
dark colorwell-default-focused focused=yes
dark button-focused focused=yes
dark textfield-focused focused=yes
```

Wichtigstes Ergebnis: Punkt 1 bis 3 schlagen fehl. Die 24 pt bleiben, und die Methode wird beim Ziehen nicht gefragt.

# Kurzdurchgang 2026-12-05 (2): Enter im Picker, Spur der Maus, Menüleiste (nach NewGUI #318 und #319)

| | |
| --- | --- |
| Datum | 2026-12-05 |
| macOS | 26.7.3 |
| Stand | `286e4ac` (Repository), `c1f64d4` (Submodul `external/NewGUI`, Merge von #318; #319 liegt davor) |
| Programm | `ngui_example_button` (Skia-Preset) mit `ngui-look-mac-liquid-glass.so`, hell mit `NGUI_TRACE_FRAME=1`, dunkel ohne Spur |

Beide Builds liefen ohne Fehler. Klicks und Screenshots machte der Benutzer.

| Punkt | Ergebnis | Beobachtung |
| --- | --- | --- |
| 1 Enter im Picker | hell bestanden; dunkel: Screenshot vorhanden, Ergebnis nicht ausdrücklich bestätigt | Grün = 200 und Enter: Farbe wird sofort übernommen (`desktop-farbfeld-enter.hell.png`, `desktop-farbfeld-enter.dunkel.png`). |
| 2 Rot und Blau | nicht ausdrücklich bestätigt | Der Benutzer meldete nur das Grün-Feld; im Screenshot stehen Rot 200, Grün 200, Blau 30. |
| 3 Default-Button | bestanden (hell) | Enter im Farbwähler oben löst „Klick mich“ aus, nicht eine Wertübernahme. Dunkel nicht ausdrücklich bestätigt. |
| 4 Spur der Maus | bestanden mit Anmerkung | `frame-trace.txt`: 124 Zeilen, 23 „ignores the mouse“, 45 „takes the mouse“ (vorher 814 von 939). Draußen keine Folge von „ignores“-Zeilen. Anmerkung: „takes the mouse“ steht auch mehrfach hintereinander, solange die Maus im Fenster ist (Zeilen 6–41, teils mit gleicher Position). |
| 5 Klick durch den Schatten | bestanden | 10 pt neben dem Rand wird das Terminal aktiv, 2 pt innerhalb wieder NewGUI. |
| 6 Nach oben schieben | Fenster lässt sich nicht ganz an die Menüleiste schieben | `desktop-menueleiste.hell.png`, `desktop-menueleiste-terminal.hell.png`. |
| 7 Messen | siehe unten | |

Messwerte zu 7: Bildschirm `frame` 1512 × 982 pt, `visible` 1512 × 948 pt (Ursprung 0, 0), `scale` 2. Menüleiste also
982 − 948 = 34 pt (im Screenshot ca. 66 px = 33 pt). Abstand Menüleiste bis sichtbare Oberkante der Titelleiste: NewGUI
ca. 24 pt (Menüleiste endet bei ca. 66 px, Fensteroberkante bei ca. 114 px, geteilt durch 2); Terminal ca. 0 pt
(Titelleiste beginnt unmittelbar darunter). Die Werte stammen aus den Screenshots und sind auf wenige Pixel genau. Die
Zeilen „release: content …“ kamen in der Spur nicht vor; die letzten Zeilen sind „window system at (776, 333): normal“
(nach Größenänderung). Die Vermutung (Rahmen mit Schatten reicht über die Titelleiste hinaus und wird von macOS unter
der Menüleiste gehalten) passt zu den ca. 24 pt, ist aber nicht bewiesen.

# Kurzdurchgang 2026-12-05: Farbfelder `BColorWell` (nach NewGUI #317)

| | |
| --- | --- |
| Datum | 2026-12-05 |
| macOS | 26.7.3 |
| Stand | `93a152b` (Repository), `6a3ad10` (Submodul `external/NewGUI`, Merge von #317) |
| Programm | `ngui_example_button` (Skia-Preset) mit `ngui-look-mac-liquid-glass.so`, einmal hell, einmal dunkel |

Beide Builds liefen ohne Fehler. Klicks und Screenshots machte der Benutzer. Geprüft wurde die Seite „Colors“ mit den
drei Farbfeldern (Default, Minimal, Expanded).

| Punkt | hell | dunkel | Beobachtung |
| --- | --- | --- | --- |
| 1 Aussehen | bestanden | bestanden | Wie beschrieben (`desktop-farbfeld.hell.png`, `desktop-farbfeld.dunkel.png`). |
| 2 Öffnen | bestanden | bestanden | Picker direkt unter dem oberen Feld, Ring blau (`desktop-farbfeld-picker.hell.png`, `desktop-farbfeld-picker.dunkel.png`). |
| 3 Wählen | bestanden | bestanden | Feld, Farbwähler oben und „Color: #…“ folgen sofort. |
| 4 Tippen | **fehlgeschlagen** | **fehlgeschlagen** | Zahl im Grün-Feld ersetzt und Enter: Die Farbe wird nicht bei Enter übernommen, erst wenn das Feld den Fokus verliert. In beiden Schemata gleich. |
| 5 Schließen | bestanden | bestanden | Klick daneben, Klick aufs Feld (öffnet nicht erneut), Escape und Programmwechsel schließen den Picker. |
| 6 Andere Stile | bestanden | bestanden | Mittleres und unteres Feld (auch Knopf mit Farbkreis) öffnen und wählen wie das obere. |
| 7 Tastatur | bestanden | bestanden | Tab zeigt Fokus, Leertaste öffnet, Escape schließt, an allen drei Feldern. |

Fehler Punkt 4 (nicht repariert): Im Zahlenfeld des Pickers übernimmt Enter den getippten Wert nicht; erst der
Fokusverlust übernimmt ihn. Reproduzierbar, hell und dunkel; ob nur Grün oder auch Rot/Blau betroffen sind, wurde nicht
geprüft. Ein Screenshot `desktop-farbfeld-4.<hell|dunkel>.png` liegt nicht vor.

Nicht geprüft: Vergleich mit einem echten macOS-Farbfeld (nicht zur Hand).

# Kurzdurchgang 2026-12-05: Source List und Zeilen der Gliederung (nach NewGUI #315/#316)

| | |
| --- | --- |
| Datum | 2026-12-05 |
| macOS | 26.7.3 |
| Stand | `edcfa21` (Repository), `522d080` (Submodul `external/NewGUI`, Merge von #316) |
| Programm | `ngui_example_button` (Skia-Preset) mit `ngui-look-mac-liquid-glass.so`, einmal hell, einmal dunkel |

Beide Builds liefen ohne Fehler. Klicks und Screenshots machte der Benutzer. Die Seite heißt im Programm „Listen“.

| Punkt | hell | dunkel | Beobachtung |
| --- | --- | --- | --- |
| 1 Hintergrund | bestanden | bestanden | Rechte Liste über die ganze Fläche grau (hell heller/dunkel dunkler abgesetzt), auch unter der letzten Zeile; linke Liste ohne. |
| 2 Auswahl mit Fokus | bestanden | bestanden | Zeile blau, gerundet, seitlich eingerückt, Text weiß (hell „BCheckBox“, dunkel „Controls“). |
| 3 Auswahl ohne Fokus | bestanden | bestanden | Auswahl rechts grau, Text blau (`desktop-2-start.hell.png`, `desktop-sourcelist-3.dunkel.png`). |
| 4 Winkel | bestanden | bestanden | Winkel zeigen nach unten/rechts, Klick klappt auf und zu. |
| 5 Zeilen | bestanden | bestanden | Am Screenshot (2×) gemessen, hell: Chevron ≈ 19 pt, Text oberste Ebene ≈ 27,5 pt, je Ebene +12 pt. Klick auf Chevron klappt, Klick auf Text wählt. |
| 6 Vergleich Finder | bestanden | bestanden | Nach Angabe des Benutzers keine sichtbare Abweichung. |

Beobachtung ohne Wertung: In `desktop-sourcelist.dunkel.png` ist an der linken (einfachen) Liste keine graue Auswahl
für „Storage Kit“ sichtbar, obwohl das Programm „Gewählt: Storage Kit“ zeigt; hell ist sie sichtbar. Nicht Teil der
Source List und nicht weiter untersucht.

Screenshots: `desktop-sourcelist.hell.png`, `desktop-sourcelist.dunkel.png`, `desktop-sourcelist-3.dunkel.png`,
`desktop-2-start.hell.png` (alle in `mac-reference/screenshots/`).

# Kurzdurchgang 2026-12-05, zweiter Durchlauf (nach Look #48 und NewGUI #314: Ecke innen, Größen-Cursor)

| | |
| --- | --- |
| Datum | 2026-12-05 |
| macOS | 26.7.3 |
| Stand | `ddca62e` (Repository), `fd5aafe` (Submodul `external/NewGUI`, Merge von #314) |
| Programm | `ngui_example_button` (Skia-Preset) mit `ngui-look-mac-liquid-glass.so`, hell, `NGUI_TRACE_FRAME=1` |

Beide Builds liefen ohne Fehler. Klicks und Screenshots machte der Benutzer. Spur: `mac-reference/frame-trace.txt`.

| Punkt | Ergebnis | Beobachtung |
| --- | --- | --- |
| 1 Vergrößern, Ecke innen | bestanden | Rechte und linke untere Ecke lassen sich auf der ganzen sichtbaren Rundung vergrößern. Der Benutzer hat zur Dokumentation einen Screenshot aufgenommen (`desktop-kurz-1.png`). |
| 2 Vergrößern, Ecke außen und Kante | bestanden | Ecke im Schatten und rechte Kante vergrößern wie erwartet. |
| 3 Klick durch den Schatten | bestanden | Das Fenster dahinter wird aktiv, Ampel grau; Klick 2 pt innerhalb macht NewGUI wieder aktiv. |
| 4 Verschieben | bestanden | Fenster folgt der Maus, keine Reste, kein Flackern. |
| 5 Größen-Cursor | bestanden | Cursor wie erwartet über Kanten und Ecken, Pfeil im Fenster und im Schatten. |

Die beiden früheren Fehler (Ecke innen, fehlender Größen-Cursor) sind behoben. Derselbe Auftrag wie im Abschnitt darunter, ein zweites Mal ausgeführt, mit demselben Ergebnis; `frame-trace.txt` stammt aus diesem Durchlauf.

# Kurzdurchgang 2026-12-05 (nach Look #48 und NewGUI #314: Ecke innen, Größen-Cursor)

| | |
| --- | --- |
| Datum | 2026-12-05 |
| macOS | 26.7.3 |
| Stand | Look `ddca62e`, NewGUI `fd5aafe` |
| Start | hell, `NGUI_WINDOW_FRAMES=look`, `NGUI_TRACE_FRAME=1` (`mac-reference/frame-trace.txt`) |

| Nr. | Punkt | Ergebnis | Beobachtung |
| --- | --- | --- | --- |
| 1 | Vergrößern an der Ecke innen (rechts und links unten) | bestanden | Fenster wird größer und kleiner wie erwartet, Größen-Cursor bleibt beim Ziehen |
| 2 | Vergrößern an der Ecke außen und an der rechten Kante | bestanden | wie erwartet |
| 3 | Klick durch den Schatten und Gegenprobe innen | bestanden | Fenster dahinter aktiv, Ampel grau; Klick innen aktiviert wieder |
| 4 | Verschieben an der Titelleiste | bestanden | folgt der Maus, keine Reste, kein Flackern |
| 5 | Größen-Cursor an Rändern und Ecken | bestanden | wie erwartet |

Es gab keine Fehler und keine Screenshots. Am Code wurde nichts geändert.

# Kurzdurchgang 2026-12-05 (nach NewGUI #313: Vergrößern, Schatten, Verschieben)

| | |
| --- | --- |
| Datum | 2026-12-05 |
| macOS | 26.7.3 |
| Stand | `43a849f` (Repository), `e78dd0c` (Submodul `external/NewGUI`, Merge von #313) |
| Programm | `ngui_example_button` (Skia-Preset) mit `ngui-look-mac-liquid-glass.so`, hell, `NGUI_TRACE_FRAME=1` |

Beide Builds liefen ohne Fehler. Klicks und Screenshots machte der Benutzer. Spur: `mac-reference/frame-trace.txt`.

| Punkt | Ergebnis | Beobachtung |
| --- | --- | --- |
| 1 Vergrößern, Ecke innen | **fehlgeschlagen (teilweise)** | Von innen wie von außen lässt sich das Fenster vergrößern, solange die Maus nur wenige Pixel innerhalb der Rundung steht (`desktop-fenster-vergrößern.png`). Ein paar Pixel weiter in der Rundung lässt es sich nicht mehr vergrößern (`desktop-fenster-nicht-vergrößern.png`). Der Fehler ist also kleiner geworden, aber nicht behoben. |
| 2 Vergrößern, Ecke außen und Kante | bestanden | Ecke im Schatten und rechte Kante (bis 4 pt außerhalb) vergrößern; die Grenze zeigt `desktop-fenster-vergrößern-außen.png`. |
| 3 Klick durch den Schatten | bestanden | Klick 10 pt neben das Fenster aktiviert das Fenster dahinter, Ampel grau; Klick 2 pt innerhalb des Rands macht NewGUI wieder aktiv. |
| 4 Verschieben | bestanden | Fenster folgt der Maus an der Titelleiste, keine Reste, kein Flackern. |

Zu Punkt 1: In der Spur steht für Drücke in diesem Bereich „macOS: ignores the mouse“, d. h. macOS gibt dem Fenster die
Maus dort nicht; nur an der Stelle, wo es sie nimmt, erscheint „resize right bottom“. Die genaue Uhrzeit des
Fehlschlags wurde nicht notiert; ein eigener Screenshot `desktop-kurz-1.png` wurde nicht aufgenommen.

# Durchgang 2026-12-05 (nach „Menü: Spalte für den Haken“ und NewGUI #305 bis #311)

| | |
| --- | --- |
| Datum | 2026-12-05 |
| macOS | 26.7.3 |
| Mac | MacBook Pro, Apple M1 Pro (Apple Silicon, arm64) |
| Stand | `2b0c936` (Repository), `cfc0325` (Submodul `external/NewGUI`) |
| Programm | `ngui_example_button` (Skia-Preset) mit `ngui-look-mac-liquid-glass.so`, `NGUI_CONTROL_LOOK=mac-liquid-glass NGUI_WINDOW_FRAMES=look` |

Der Commit „Menü: Spalte für den Haken und Zeilen wie macOS“ und die Merges von NewGUI #305 bis #311 waren im Stand
enthalten. Beide Builds liefen ohne Fehler; das Programm gab hell wie dunkel keine Meldung zum Look aus. Bildschirm-
aktionen und Screenshots machte der Benutzer, Bauen, Starten und Bericht der Agent. Farben wurden nicht aus den
Screenshots gemessen. Neu aufgenommen sind die Screenshots zu den Punkten 1, 3, 5 und 6 (hell und dunkel); die zu
Punkt 7 und 8 sind die des vorigen Laufs (auf Wunsch des Benutzers übernommen), `desktop-7-auswahl.hell.png` und
`desktop-8.hell.png` gibt es in diesem Lauf nicht neu. Für Punkt 2 und 4 gibt es keinen Screenshot.

## Ergebnis

| Punkt | Hell | Dunkel |
| --- | --- | --- |
| 1 Fenster (Ecken, Schatten) | bestanden | bestanden |
| 2 Klick durch den Schatten | bestanden | bestanden |
| 3 Menü | bestanden | bestanden |
| 4 Overlay-Scrollbalken | bestanden | bestanden |
| 5 Listen | bestanden | bestanden |
| 6 Spaltenköpfe | bestanden | bestanden |
| 7 Behobene Fehler | bestanden (Screenshots alt, `auswahl` ohne Screenshot) | bestanden (Screenshots alt) |
| 8 Verschieben und Vergrößern | Verschieben bestanden, Vergrößern **teilweise fehlgeschlagen** | bestanden (ohne neuen Screenshot) |
| 9 Sonst Auffälliges | bestanden | bestanden |

### 1 Fenster

**Hell und dunkel: bestanden.** `desktop-1-start.{hell,dunkel}.png`, `desktop-1-inaktiv.{hell,dunkel}.png`.
- Ecken oben und unten rund, außerhalb der Rundung durchsichtig; Schatten rundum, ohne Abbruch an geraden Kanten,
  ohne schwarzen oder weißen Rand. Dunkel ist der Schatten auf dem Hintergrund schwächer sichtbar, aber vorhanden.
- Inaktiv: Ampel und Titel grau, Schatten weiter vorhanden.
- Die Tableiste ist rechts bei „Ic…“ abgeschnitten (Fenster zu schmal für alle Tabs); nicht Gegenstand dieser Prüfung.

### 2 Klick durch den Schatten

**Hell und dunkel: bestanden.** Ein Klick etwa 10 pt links neben das Fenster machte das Fenster dahinter aktiv und das
NewGUI-Fenster inaktiv. Die Gegenprobe (2 pt innerhalb des Rands) machte NewGUI aktiv (Angabe des Benutzers; dunkel
zuerst mit „nein“ beantwortet, auf Rückfrage als erwartetes Verhalten bestätigt).

### 3 Menü

**Hell und dunkel: bestanden.** `desktop-3.hell.png`, `desktop-3.dunkel.png`.
- Ecken rund; der Schatten ist im Screenshot nur als dezenter Rand erkennbar (hell wie dunkel).
- Öffnet sich beim Klick ganz rechts beim Doppelpfeil; die Beschriftung „Skalenstriche:“ bleibt unverändert ohne blaue
  Fläche; Haken, Text und Zeilenhöhe wie erwartet, der Text des gewählten Eintrags steht über dem des Buttons;
  Hervorhebung nur unter der Maus, ohne Versatz an oberer und unterer Kante; Klick löst den Eintrag aus (Angaben des
  Benutzers).

### 4 Overlay-Scrollbalken

**Hell und dunkel: bestanden.** Der Balken erscheint beim Scrollen, schmal, blendet nach etwa 1 s aus und wird mit Spur
breiter, wenn die Maus darauf steht (Angabe des Benutzers, ohne Screenshot).

### 5 Listen

**Hell und dunkel: bestanden.** `desktop-5.hell.png`, `desktop-5.dunkel.png`. „Interface Kit“ links blau, eingerückt,
mit runden Ecken; in der Gliederung rechts blau über die ganze Breite, eckig, Text weiß; die Auswahl links dann grau
mit dunklem (dunkel: hellem) Text. Bei inaktivem Fenster beide grau, beim Zurückklicken wieder blau; Chevrons grau,
Auf- und Zuklappen per Klick (Angabe des Benutzers).

### 6 Spaltenköpfe

**Hell und dunkel: bestanden.** `desktop-6.hell.png`, `desktop-6.dunkel.png`. Linien vor „Name“, „Größe“ und
„Geändert“, keine nach der letzten Spalte, Linie darunter; „Name“ fett mit Winkel nach oben; Zeilen ohne Linien.
Sortierung, Winkel, gedrückter Kopf, Spaltenbreite ändern und Zeilenauswahl laut Benutzer wie erwartet; zum gedrückten
Kopf liegt keine genauere Beschreibung vor. Im dunklen Screenshot ist das Fenster inaktiv (graue Ampel).

### 7 Behobene Fehler

**Hell und dunkel: bestanden (Angaben des Benutzers).** Screenshots sind die des vorigen Laufs:
`desktop-7-{textfeld,teiler,fortschritt,notizen,dateien}.{hell,dunkel}.png`, `desktop-7-auswahl.dunkel.png`. Zu
`auswahl` hell gibt es keinen Screenshot. `textfeld` und `teiler` hell sowie `auswahl` und `fortschritt` dunkel sind
teils byte-gleiche Dateien und belegen nur eines der Themen.

### 8 Verschieben und Vergrößern

- **Verschieben (hell und dunkel): bestanden**, ohne Reste, Flackern oder schwarze Flächen.
- **Vergrößern hell: teilweise fehlgeschlagen.** Auf die erste Frage antwortete der Benutzer „vergrößern geht nicht
  mehr“ (Ecke und Ränder „nein“). Bei der genaueren Prüfung ließ sich das Fenster an der **rechten unteren Ecke
  knapp außerhalb** (3 pt im Schatten) und an der **rechten Kante** (2 pt außerhalb) vergrößern, an der **Ecke knapp
  innerhalb der Rundung (3 pt) aber nicht**. Erwartet ist laut Anleitung, dass die Ecke 8 pt ins Fenster reicht.
  Genauere Reproduktion (Position, ob das Fenster stattdessen verschoben wird oder nichts geschieht) liegt nicht vor;
  ob es nach einem Neustart ebenso ist, weiß der Benutzer nicht.
- **Vergrößern dunkel: bestanden**: Ecke innen und außen, übrige Ränder und Ecken; ohne Einzelangaben zu
  links/oben. Hell und dunkel verhalten sich beim Innenbereich der Ecke also unterschiedlich; nicht geklärt, ob das am
  Zustand des Fensters (zuvor schon verschoben oder vergrößert) liegt.
- Screenshots: `desktop-8.hell.png` und `desktop-8.dunkel.png` sind die des vorigen Laufs, nicht neu aufgenommen.
- Der Mauszeiger über den Rändern wurde nicht geprüft (bekannt, wie im Prompt beschrieben).

### 9 Sonst Auffälliges

Hell und dunkel: nichts gemeldet.

# Durchgang 2026-12-04, dritter Lauf (nach „Menü: Spalte für den Haken“ und NewGUI #305 bis #311)

| | |
| --- | --- |
| Datum | 2026-12-04 |
| macOS | 26.7.3 |
| Mac | MacBook Pro, Apple M1 Pro (Apple Silicon, arm64) |
| Stand | `8809202` (Repository), `28217a6` (Submodul `external/NewGUI`) |
| Programm | `ngui_example_button` (Skia-Preset) mit `ngui-look-mac-liquid-glass.so`, `NGUI_CONTROL_LOOK=mac-liquid-glass NGUI_WINDOW_FRAMES=look` |

Der Commit „Menü: Spalte für den Haken und Zeilen wie macOS“ und die Merges von NewGUI #305 bis #311 waren im Stand
enthalten. Beide Builds liefen ohne Fehler; das Programm gab hell wie dunkel keine Meldung zum Look aus. Bildschirm-
aktionen und Screenshots machte der Benutzer, Bauen, Starten und Bericht der Agent. Farben wurden nicht aus den
Screenshots gemessen. Die gleichnamigen Screenshots der früheren Durchgänge in `mac-reference/screenshots/` sind
ersetzt. Für Punkt 2 gibt es keinen Screenshot (der Klick ist am Bildschirm zu beobachten).

## Ergebnis

| Punkt | Hell | Dunkel |
| --- | --- | --- |
| 1 Fenster (Ecken, Schatten) | bestanden | bestanden |
| 2 Klick durch den Schatten | bestanden | bestanden |
| 3 Menü | bestanden | bestanden |
| 4 Overlay-Scrollbalken | bestanden | bestanden |
| 5 Listen | bestanden | bestanden |
| 6 Spaltenköpfe | bestanden | bestanden |
| 7 Behobene Fehler | bestanden | bestanden (Auswahlfarbe siehe 9) |
| 8 Verschieben und Vergrößern | bestanden (Zeiger siehe unten) | bestanden (Zeiger siehe unten) |
| 9 Sonst Auffälliges | 2 Auffälligkeiten | 2 Auffälligkeiten |

### 1 Fenster

**Hell und dunkel: bestanden.** `desktop-1-start.{hell,dunkel}.png`, `desktop-1-inaktiv.{hell,dunkel}.png`.
- Ecken oben und unten rund, außerhalb der Rundung durchsichtig, kein eckiges Rechteck.
- Schatten rundum (oben, unten, links, rechts), ohne Abbruch an geraden Kanten, ohne schwarzen oder weißen Rand. Im
  Screenshot mit dem Menü (`desktop-3`) reicht er unten am weitesten.
- Inaktiv: Ampel und Titel grau, Schatten weiter vorhanden. Im dunklen Lauf zeigte die Menüleiste danach „Finder“; der
  Klick ging also an den Finder statt ans Streifenfenster.

### 2 Klick durch den Schatten

**Hell und dunkel: bestanden.** Ein Klick etwa 10 pt links neben das Fenster ging an das Fenster dahinter, das
NewGUI-Fenster wurde inaktiv. Die Gegenprobe (2 pt innerhalb des Rands) machte es aktiv (Angabe des Benutzers).

### 3 Menü

**Hell und dunkel: bestanden.** `desktop-3.hell.png`, `desktop-3.dunkel.png`.
- Ecken rund; hell weicher Schatten nur schwach erkennbar, dunkel nicht erkennbar (Randlinie sichtbar).
- Zeilen im Screenshot 48 px = 24 pt hoch; Haken etwa 15 pt vom linken Rand, Text etwa 26 pt; der Text des gewählten
  Eintrags („Unten“) steht auf der Höhe des Button-Textes. Laut Benutzer liegt der Haken jetzt weiter vom Rand, „das
  passt jetzt so“.
- Hervorhebung unter der Maus an oberer und unterer Kante richtig, Klick löst den Eintrag aus (Angabe des Benutzers).
  Das Öffnen ganz rechts beim Doppelpfeil wurde nicht gesondert gemeldet; das Menü öffnete sich bei den Tests.

### 4 Overlay-Scrollbalken

**Hell und dunkel: bestanden.** Der Balken erscheint beim Scrollen, schmal, blendet nach etwa 1 s aus und wird mit
Spur breiter, wenn die Maus darauf steht (Angabe des Benutzers, ohne Screenshot).

### 5 Listen

**Hell und dunkel: bestanden.** `desktop-5.hell.png`, `desktop-5.dunkel.png`. Links ohne Fokus grau, eingerückt, runde
Ecken, 24 pt hoch; rechts blau über die ganze Breite, eckig; Chevrons grau. Bei inaktivem Fenster beide Auswahlen grau,
beim Zurückklicken blau, Klick auf Chevrons klappt auf und zu (Angabe des Benutzers).

### 6 Spaltenköpfe

**Hell und dunkel: bestanden.** `desktop-6.hell.png`, `desktop-6.dunkel.png`. Leiste 56 px = 28 pt, Linien vor „Name“,
„Größe“ und „Geändert“, keine nach der letzten Spalte, Linie darunter; „Name“ fett mit Winkel nach oben; Zeilen 24 pt
ohne Linien. Sortierung, Wechsel des Winkels, gedrückter Kopf, Spaltenbreite ändern und Zeilenauswahl laut Benutzer „wie
beschrieben“. Zum gedrückten Kopf liegt keine genauere Beschreibung vor.

### 7 Behobene Fehler

**Hell und dunkel: bestanden.** `desktop-7-{textfeld,teiler,fortschritt,notizen,dateien}.{hell,dunkel}.png`,
dunkel zusätzlich `desktop-7-auswahl.dunkel.png`.
- `textfeld`: Unterlängen ganz zu sehen (hell „gjpqy“, dunkel „gpqjy“ getippt).
- `teiler`: dünne graue Linie, dunkel kein weißer Balken.
- `fortschritt`: keine weiße Fläche hinter dem Balken.
- `notizen`: 日本語, 한국어, ไทย, Ελληνικά, Arabisch und Hebräisch erscheinen als Schrift, keine Kästchen.
- `dateien`: Zeilen reichen bis an den rechten Rand, „Geändert“ ganz lesbar.
- `textfeld`/`teiler` hell sind dieselbe Datei.

### 8 Verschieben und Vergrößern

**Hell und dunkel: bestanden.** `desktop-8.hell.png`, `desktop-8.dunkel.png`.
- Verschieben an der Titelleiste: Rahmen, Ecken und Schatten folgen ohne Reste, Flackern oder schwarze Flächen.
- Vergrößern an der rechten unteren Ecke funktioniert (die Breite ist nicht mehr begrenzt); die Screenshots zeigen
  das vergrößerte Fenster mit richtigen Ecken und Schatten. Ränder und Ecken verhalten sich wie erwartet: links und oben
  bewegt sich die Kante, die gegenüberliegende bleibt stehen (Angabe des Benutzers, hell). Dunkel: „alles fertig“, ohne
  Einzelangaben.
- Bekannt, wie im Prompt beschrieben: Der Mauszeiger ändert sich über den Rändern nicht.
- Die Unterscheidung „knapp innerhalb“ und „knapp außerhalb“ der Rundung wurde nicht einzeln gemeldet.

### 9 Sonst Auffälliges

Keine Fehler beim Zeichnen, Flackern oder falsche Farben gemeldet. Zwei Auffälligkeiten, nicht repariert:
- **Textauswahl im Feld „Name“:** Der markierte Text hat hell einen **schwarzen** Hintergrund mit weißem Text
  (`desktop-7-fortschritt.hell.png`), dunkel einen **hellgrauen** mit dunklem Text (`desktop-7-auswahl.dunkel.png`).
  Bei macOS wäre die Auswahl eines Felds mit Fokus blau. Wie der Text markiert wurde (Doppelklick, ⌘A), ist nicht
  bekannt. Reproduzierbar auf diesem Mac.
- **Label „Skalenstriche:“ blau hinterlegt**, solange das Menü offen ist (`desktop-3.hell.png`,
  `desktop-3.dunkel.png`). Hell wie dunkel reproduzierbar. Nicht geklärt, ob es vor dem Öffnen schon so war (die
  Rückfrage blieb unbeantwortet).

# Durchgang 2026-12-04, zweiter Lauf (nach Korrekturen #35 und NewGUI #304)

| | |
| --- | --- |
| Datum | 2026-12-04 |
| macOS | 26.7.3 |
| Mac | MacBookPro18,3, Apple M1 Pro (Apple Silicon, arm64) |
| Stand | `dc12544` (Repository), `4724de3` (Submodul `external/NewGUI`) |
| Programm | `ngui_example_button` (Skia-Preset) mit `ngui-look-mac-liquid-glass.so`, `NGUI_CONTROL_LOOK=mac-liquid-glass NGUI_WINDOW_FRAMES=look` |

Die Merges von #30, #31, #35 (Look) und #297, #298, #300, #304 (NewGUI) waren im Stand enthalten. Beide Builds liefen
ohne Fehler; das Programm gab hell wie dunkel keine Meldung zum Look aus. Bildschirmaktionen und Screenshots machte der
Benutzer. Farben wurden nicht aus den Screenshots gemessen. Die gleichnamigen Screenshots des früheren Durchgangs in
`mac-reference/screenshots/` sind ersetzt.

## Ergebnis

| Punkt | Hell | Dunkel |
| --- | --- | --- |
| 1 Fenster (Ecken, Schatten) | bestanden | bestanden |
| 2 Klick durch den Schatten | bestanden | bestanden |
| 3 Menü | bestanden (Anmerkungen) | bestanden (Anmerkung) |
| 4 Overlay-Scrollbalken | bestanden | bestanden |
| 5 Listen | bestanden | bestanden |
| 6 Spaltenköpfe | bestanden | bestanden |
| 7 Behobene Fehler | bestanden (Anmerkung zu `notizen`) | bestanden (Anmerkungen) |
| 8 Verschieben und Vergrößern | Verschieben bestanden, Vergrößern **fehlgeschlagen** | Vergrößern **fehlgeschlagen** |
| 9 Sonst Auffälliges | bestanden | bestanden |

### 1 Fenster

**Hell und dunkel: bestanden.** `desktop-1-start` und `desktop-1-inaktiv` (je `.hell.png` und `.dunkel.png`).
Die Ecken oben und unten sind rund, der Schatten läuft rundum ohne Unterbrechung und bricht an keiner geraden Kante ab,
im aktiven wie im inaktiven Zustand (inaktiv: Ampel grau, Schatten schwächer). Kein eckiger Rand, kein schwarzer oder
weißer Rahmen. Damit ist der Fehler des ersten Laufs (kein Schatten, eckige Ränder) behoben.

### 2 Klick durch den Schatten

**Hell und dunkel: bestanden.** `desktop-2.hell.png`, `desktop-2.dunkel.png`. Ein Klick etwa 10 pt neben das Fenster
in den Schatten ging an das Fenster dahinter, das NewGUI-Fenster wurde inaktiv. Die Gegenprobe (2 pt innerhalb des
Rands) machte es aktiv. Im dunklen Lauf stand danach „Terminal“ in der Menüleiste, unter dem Klick lag also ein
anderes Fenster als das Streifenfenster; für den Test ohne Belang.

### 3 Menü

**Hell und dunkel: bestanden.** `desktop-3.hell.png`, `desktop-3.dunkel.png`.
- Runde Ecken und weicher Schatten, kein schwarzes Rechteck mehr (behoben mit NewGUI #304).
- Hell: Um das Menü liegt eine feine graue Linie an allen vier Seiten. Der Menüschatten ist im Screenshot kaum vom
  Fensterschatten zu trennen. Der Haken beim gewählten Eintrag sitzt sehr dicht am linken Rand.
- Dunkel: Ob Schatten und feine Linie vorhanden sind, ist auf dem dunklen Hintergrund nicht erkennbar (nicht prüfbar).
- Ein Eintrag hebt sich genau dann hervor, wenn die Maus darauf steht; keine Verschiebung an oberer oder unterer Kante.
  Ein Klick auf einen Eintrag löst ihn aus.

### 4 Overlay-Scrollbalken

**Hell und dunkel: bestanden.** `desktop-4.hell.png`, `desktop-4.dunkel.png`. Der Balken erscheint beim Scrollen,
verschwindet etwa 1 s danach und wird mit Spur breiter, wenn die Maus darauf steht.

### 5 Listen

**Hell und dunkel: bestanden.** `desktop-5.hell.png`, `desktop-5.dunkel.png`. Auswahl links mit Fokus blau, eingerückt
und mit runden Ecken, ohne Fokus grau; rechts blau über die ganze Breite, eckig; bei inaktivem Fenster beide grau;
Chevrons grau, Klick klappt auf und zu.

### 6 Spaltenköpfe

**Hell und dunkel: bestanden.** `desktop-6.hell.png`, `desktop-6.dunkel.png`. Leiste, Trennlinien, Winkel,
Sortierung, gedrückter Kopf, Spaltenbreite ändern und Zeilenauswahl wie erwartet (Beobachtungen vom Benutzer
gemeldet: „alles wie erwartet“). Im dunklen Screenshot ist die Spalte „Geändert“ rechts abgeschnitten, siehe Punkt 7.

### 7 Behobene Fehler

**Hell und dunkel: bestanden, mit Anmerkungen.** `desktop-7-{textfeld,teiler,fortschritt,notizen,dateien}.{hell,dunkel}.png`.
Der Benutzer meldete alle fünf als behoben.
- `notizen`: Auf beiden Screenshots fehlen chinesische und japanische Zeichen (Lücke hinter „→“). Am Bildschirm war
  die Schrift laut Benutzer sichtbar (hell). Die Abweichung zwischen Bildschirm und Screenshot ist ungeklärt.
- `dateien` dunkel: Auf dem Screenshot ist „Geändert“ rechts abgeschnitten (hell vollständig), obwohl der Benutzer
  „wie erwartet“ meldete. Nicht weiter geprüft, da sich das Fenster nicht vergrößern lässt (Punkt 8).
- `teiler` und `fortschritt` (dunkel) sowie `textfeld` und `teiler` (hell) sind jeweils dieselbe Datei.

### 8 Verschieben und Vergrößern

**Hell und dunkel: fehlgeschlagen (Vergrößern).** `desktop-8.hell.png`, `desktop-8.dunkel.png` (Fenster in
Originalgröße, da es sich nicht vergrößern ließ).
- Verschieben an der Titelleiste: ohne Fehler; Rahmen, Ecken und Schatten folgen ohne Reste, Flackern oder schwarze
  Flächen.
- Vergrößern an der rechten unteren Ecke, sowohl knapp innerhalb der Rundung als auch knapp außerhalb im Schatten:
  das Fenster wird **nicht** größer, der Mauszeiger ändert sich nicht (hell gemeldet; dunkel: Fenster lässt sich nicht
  vergrößern). Die Ecke aus Look #35 (8 pt hinein, 5 pt hinaus) greift auf diesem Mac also nicht.
- Grüner Knopf (hell): vergrößert nur vertikal und verschiebt das Fenster in die Mitte.
- Nicht ermittelt: Ursache (nicht geprüft, nicht geändert).

### 9 Sonst Auffälliges

Hell und dunkel hat der Benutzer ausdrücklich bestätigt: kein Flackern, keine falschen Farben, keine falsch gezeichneten Rahmen.

# Durchgang 2026-12-04 (nach Korrekturen #30, #31 und NewGUI #297, #298, #300)

| | |
| --- | --- |
| Datum | 2026-12-04 |
| macOS | 26.7.3 |
| Mac | MacBookPro18,3, Apple M1 Pro (Apple Silicon, arm64) |
| Stand | `648438e` (Repository), `492be2b` (Submodul `external/NewGUI`) |
| Programm | `ngui_example_button` (Skia-Preset) mit `ngui-look-mac-liquid-glass.so`, `NGUI_CONTROL_LOOK=mac-liquid-glass NGUI_WINDOW_FRAMES=look` |

Das Programm gab hell wie dunkel (auch mit `SDL_RENDER_DRIVER=opengl`) keine Meldung zum Look aus. Beide Builds liefen
ohne Fehler. Die Screenshots liegen in `mac-reference/screenshots/`; die gleichnamigen Dateien des früheren Durchgangs
(`desktop-3` bis `desktop-6`) sind damit ersetzt. Farben wurden nicht aus den Screenshots gemessen.

## Ergebnis

| Punkt | Hell | Dunkel |
| --- | --- | --- |
| 1 Fenster (Ecken, Schatten) | fehlgeschlagen (kein Schatten, eckige Ränder) | fehlgeschlagen (kein Schatten, eckige Ränder) |
| 2 Klick durch den Schatten | bestanden | bestanden |
| 3 Menü | fehlgeschlagen (schwarzes Rechteck statt Schatten) | fehlgeschlagen (schwarzes Rechteck statt Schatten) |
| 4 Overlay-Scrollbalken | bestanden | bestanden |
| 5 Listen | bestanden | bestanden |
| 6 Spaltenköpfe | bestanden | bestanden |
| 7 Behobene Fehler | alle behoben | alle behoben |
| 8 Verschieben und Vergrößern | Verschieben bestanden, Vergrößern fehlgeschlagen | Vergrößern fehlgeschlagen |
| 9 Sonst Auffälliges | siehe unten | siehe unten |

### 1 Fenster

**Hell und dunkel: fehlgeschlagen.** `desktop-1-start`, `desktop-1-inaktiv`, `desktop-1-opengl` (je `.hell.png` und
`.dunkel.png`).

| Variante | Schatten | Beobachtung |
| --- | --- | --- |
| start (aktiv) | keiner (oben, unten, links, rechts) | Ecken oben und unten rund |
| inaktiv | keiner | Ampel grau |
| OpenGL | keiner | wie `start` |

- Um die Fensterfläche liegt ein dünnes, leicht getöntes Rechteck mit eckigen Ecken (hell grau, dunkel auf den Streifen
  violett getönt). Die Fläche außerhalb der runden Ecken ist also nicht durchsichtig. Ein schwarzer oder weißer Rand
  wurde nicht gesehen.
- Der Schatten fehlt in allen Varianten, auch beim ersten Start. Der Renderer ändert daran nichts.

### 2 Klick durch den Schatten

**Hell und dunkel: bestanden.** Ein Klick etwa 10 pt links neben dem Fenster aktiviert das Streifenfenster, die Ampel
von NewGUI wird grau. Die Gegenprobe (2 pt innerhalb des Rands) aktiviert NewGUI wieder. Kein eigener Screenshot.

### 3 Menü

**Hell und dunkel: fehlgeschlagen.** `desktop-3.hell.png`, `desktop-3.dunkel.png` (Popup „Skalenstriche“).

- Die Ecken des Menüs sind rund, aber um das Menü liegt ein **schwarzer, rechteckiger Rahmen** statt eines Schattens
  (die Fläche für den Schatten wird undurchsichtig schwarz gezeichnet). Hell fällt das stark auf, dunkel schwächer.
- Die Hervorhebung steht auf dem Eintrag unter der Maus („Oben“), ohne sichtbaren Versatz an der oberen und unteren
  Kante. Ein Klick auf einen Eintrag löst ihn aus.
- **Zusatzbefund:** Das Popup öffnet sich nur, wenn man in die Nähe des Textes klickt, nicht auf der ganzen Fläche des
  Elements.

### 4 Overlay-Scrollbalken

**Hell und dunkel: bestanden.** `desktop-4.hell.png`, `desktop-4.dunkel.png`. Der Balken erscheint beim Scrollen,
schmal, blendet nach etwa 1 s aus und wird breiter mit Spur, wenn die Maus darauf steht.

### 5 Listen

**Hell und dunkel: bestanden.** `desktop-5.hell.png`, `desktop-5.dunkel.png`. Alles wie erwartet: „Interface Kit“
blau, eingerückt, rund, weißer Text; die Gliederung blau über die ganze Breite und eckig, die Auswahl links dann grau;
bei inaktivem Fenster beide grau, nach Rückklick wieder blau; graue Chevrons, die auf- und zuklappen.

### 6 Spaltenköpfe

**Hell und dunkel: bestanden.** `desktop-6.hell.png`, `desktop-6.dunkel.png`. Alles wie beschrieben: schlichte Leiste,
„Name“ fett mit Winkel, Klick auf „Name“ und „Size“ wechselt Winkel und Reihenfolge, gedrückter Kopf und Spaltenziehen
wie erwartet (die Abdunklung ist ungemessen), Zeilenauswahl blau, eckig, mit weißem Text.

### 7 Behobene Fehler des letzten Durchgangs

**Hell und dunkel: alle behoben.** `desktop-7-<zusatz>.<hell|dunkel>.png`.

- `textfeld`: Unterlängen von „gjpqy“ ganz zu sehen.
- `teiler`: dünne graue Linie, dunkel kein weißer Balken.
- `fortschritt`: hinter dem Balken liegt nur die graue Spur (hell grau, dunkel etwas heller grau), keine weiße Fläche.
- `notizen`: arabische, chinesische, japanische, koreanische, thailändische, griechische und hebräische Zeichen
  erscheinen als Schrift, keine Kästchen.
- `dateien`: Zeilen reichen bis an den rechten Rand, ohne grauen Streifen; „Geändert“ ist hell wie dunkel ganz lesbar.

### 8 Verschieben und Vergrößern

**Fehlgeschlagen (Vergrößern).** `desktop-8.hell.png`, `desktop-8.dunkel.png`.

- Verschieben an der Titelleiste: ohne Artefakte (hell bestätigt; dunkel nicht ausdrücklich gemeldet).
- Vergrößern an der rechten unteren Ecke: das Fenster lässt sich **nicht** vergrößern. Der grüne Knopf der Ampel
  vergrößert nur in der Höhe, nicht in der Breite. Mögliche Ursache (nicht geprüft, nicht geändert): Die Fläche zum
  Vergrößern ist im Look nur 3 pt groß (`libmaclook/libmaclook/MacWindowDecorator.cpp`, `kResizeCorner`).

### 9 Sonst Auffälliges

- **Abstand zur Menüleiste:** Das NewGUI-Fenster lässt sich nicht bis an die Menüleiste nach oben schieben, es bleibt
  ein Abstand (zu sehen auf `desktop-1-start.dunkel.png`).
- **Menü:** schwarzer Rahmen und Klickfläche des Popups, siehe Punkt 3.
- **Dateinamen:** Drei Screenshots wurden nach dem Anlegen umbenannt, damit sie dem Schema folgen
  (`desktop-7-notizen.hell.png`, `desktop-8.hell.png`, `desktop-7-dateien.dunkel.png`).
- **Offen:** `desktop-2` hat keinen Screenshot (laut Anleitung optional).

---

# Früherer Durchgang 2026-12-04

| | |
| --- | --- |
| Datum | 2026-12-04 |
| macOS | 26.7.3 |
| Mac | MacBookPro18,3, Apple M1 Pro (Apple Silicon, arm64) |
| Stand | `580dabd` (Repository), `5cfcc7a` (Submodul `external/NewGUI`) |
| Programm | `ngui_example_button` (Skia-Preset) mit `ngui-look-mac-liquid-glass.so`, `NGUI_CONTROL_LOOK=mac-liquid-glass NGUI_WINDOW_FRAMES=look` |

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
