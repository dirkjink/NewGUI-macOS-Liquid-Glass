# macOS-Referenzbilder

Rendert native AppKit-Controls als PNG und misst Radien, Linien und Farben aus.
Xcode ist nicht nötig, die Command Line Tools (`xcode-select --install`) genügen.
Die Ergebnisse stehen in `docs/mac-look-masse.md`.

## Bilder erzeugen

Im Repo-Wurzelverzeichnis, auf einem Mac mit angemeldeter Benutzersitzung:

```sh
tools/mac-reference/run.sh            # Ausgabe nach build/mac-reference
tools/mac-reference/run.sh /pfad      # anderes Ausgabeverzeichnis
```

Das Skript baut `MacReference.swift` (Controls, Hell/Dunkel, 1x/2x) und
`MacReferenceWindow.swift` (Fensterrahmen, Scrollbalken, Menü) mit `swiftc`,
startet beide und schreibt PNGs sowie `metrics*.txt` und `colors.txt`.
Während des Laufs erscheinen kurz Fenster; nicht bedienen.

## Auswerten

`analyze.py` braucht Pillow und numpy. macOS verbietet `pip` im System-Python,
deshalb in einer venv:

```sh
python3 -m venv /tmp/pv && /tmp/pv/bin/pip install pillow numpy
/tmp/pv/bin/python tools/mac-reference/analyze.py
```

## Schriften des Systems für fehlende Zeichen

`font-fallback.sh` zeigt, welche Schrift macOS für Zeichen nimmt, die NewGUIs mitgelieferte Schriften nicht haben
(chinesisch, japanisch, koreanisch, thailändisch, griechisch, hebräisch, arabisch, Pfeil), so wie NewGUIs
`CoreTextSource` fragt, und welche Tabellen jede Fläche ihrer Datei hat. Eine Fläche ohne `glyf`, `CFF ` oder `CFF2`
hat keine Umrisse, die FreeType und damit Skia zeichnen kann. Die Zeile „NewGUI:“ unter jedem Zeichen zeigt die
Schrift, die NewGUI seit NewGUI #306 nimmt, das solche Schriften überspringt. Das Ergebnis steht danach in
`mac-reference/font-fallback.txt`; das Skript liest nur, es braucht keine Freigabe.

```sh
tools/mac-reference/font-fallback.sh
```

## Akzentfarbe des Systems

`AccentColors.swift` gibt die Akzentfarbe aus, wie NewGUI sie von macOS bekommt (`NSColor.controlAccentColor` in
sRGB, je Kanal auf ein Byte gerundet, wie `CocoaAccent.mm`), dazu die Töne, die macOS daraus ableitet
(Listenauswahl, Auswahl ohne Fokus, Fokusring, Textauswahl, Link), hell und dunkel als Markdown-Tabelle. Die
Akzentfarbe stellt man vorher in den Systemeinstellungen unter Erscheinungsbild ein; das Skript liest nur.

```sh
swift tools/mac-reference/AccentColors.swift
```

## Fensterecke, Schatten und Menühintergrund

Diese Teile lassen sich nicht aus der Anwendung heraus rendern
(`CGWindowListCreateImage` ist ab macOS 15 nicht mehr verfügbar, `screencapture`
braucht die Bildschirmaufnahme-Freigabe). Dafür gibt es ein Demo-Fenster:

```sh
tools/mac-reference/demo.sh
```

Im Fenster Hell oder Dunkel wählen, das Popup öffnen und einen Screenshot
machen (⇧⌘4, dann Leertaste und Fenster anklicken). Ein Rechtsklick auf die
Streifen des Fensters „Hintergrund“ öffnet ein natives Menü über ihnen, zum
Vergleich mit dem Material der Menüs von NewGUI. Oben rechts setzt das
Aufklappmenü „Fokus: …“ den Fokus auf „Abbrechen“, das Textfeld, die Checkbox
„Option“, den Radio-Button, den Slider oder das Farbfeld, für Screenshots des
Fokusrings, ohne durch das Fenster zu tabben. Buttons und die übrigen Controls
nimmt macOS nur mit eingeschalteter Tastaturnavigation (Systemeinstellungen →
Tastatur); die Zeile darunter zeigt, ob sie an ist. `demo.sh toolbar` zeigt
statt dessen ein Fenster „Werkzeugleiste“ mit drei Einträgen, für ihr Aussehen
unter der Maus. Die Bilder nach `build/mac-reference/screenshots/` legen. Sie sind 2x und können mit Pillow
wie oben ausgemessen werden.

### Listen, Gliederungen, Spaltenköpfe, Farbfelder

`MacReference.swift` rendert `table-plain`, `table-inset`, `table-inset-unfocused`, `table-columns`,
`outline-inset`, `outline-sourcelist` und `colorwell-{default,minimal,expanded}`. Textlagen und Zeilenabstände
stimmen, die **Auswahl** zeichnet `cacheDisplay` aber anders als das echte Fenster (Inset ohne Einzug und
Rundung, Source List schwarz). Dafür zeigt `tools/mac-reference/demo.sh lists` das Fenster „Listen“: oben wählt
„Hell/Dunkel“ den Modus, „Fokus: Tabelle / Gliederung / Source List“ setzt den Fokus. In die Listen nichts
anklicken. Screenshot mit ⇧⌘4, Leertaste und Klick aufs Fenster; Namen:

- `mac-reference/screenshots/listen-fokus-{tabelle,gliederung,sourcelist}.{light,dark}.png` (vorhanden)

### Overlay-Scrollbalken ohne Maus

`drawKnob` kennt den Zustand „ohne Maus“ nicht, er lässt sich nur im echten Fenster
fotografieren. Das Demo-Fenster blendet den Overlay-Balken (unten rechts) alle 0,5 s neu ein.
Mauszeiger weit weg vom Fenster halten, Fenster mit ⇧⌘4, Leertaste fotografieren, Hell und Dunkel
jeweils; Namen:

- `mac-reference/screenshots/overlay-scroller-idle.light.png`, `overlay-scroller-idle.dark.png`
  (ohne Maus; vorhanden)

### Gedrückte Zustände

`MacReference.swift` schickt für Einträge mit `pressAt` ein `leftMouseDown` an das Fenster und
hält die Maus unten, bis beide Maßstäbe gerendert sind (`switch-pressed`, `switch-off-pressed`,
`stepper-pressed-up`, `stepper-pressed-down`). Beim gedrückten Switch fehlt der Knopf im Bild
(eigene Layer, die `cacheDisplay` nicht erfasst); die Spur stimmt.

`build/` ist git-ignoriert. Der Stand, aus dem `docs/mac-look-masse.md` gemessen ist,
liegt in `mac-reference/` (Bilder, `metrics*.txt`, `colors.txt`, `screenshots/`); nach einem
neuen Lauf die Ausgabe dorthin kopieren. Die Bilder sind nur Vergleichsmaterial, keine Assets des
Looks; die gebauten Programme bleiben draußen (`.gitignore`). Ausmessen des eingecheckten
Stands: `/tmp/pv/bin/python tools/mac-reference/analyze.py mac-reference`.
