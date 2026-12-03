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

## Fensterecke, Schatten und Menühintergrund

Diese Teile lassen sich nicht aus der Anwendung heraus rendern
(`CGWindowListCreateImage` ist ab macOS 15 nicht mehr verfügbar, `screencapture`
braucht die Bildschirmaufnahme-Freigabe). Dafür gibt es ein Demo-Fenster:

```sh
tools/mac-reference/demo.sh
```

Im Fenster Hell oder Dunkel wählen, das Popup öffnen und einen Screenshot
machen (⇧⌘4, dann Leertaste und Fenster anklicken). Die Bilder nach
`build/mac-reference/screenshots/` legen. Sie sind 2x und können mit Pillow
wie oben ausgemessen werden.

### Overlay-Scrollbalken ohne Maus

`drawKnob` kennt den Zustand „ohne Maus“ nicht, er lässt sich nur im echten Fenster
fotografieren. Das Demo-Fenster blendet den Overlay-Balken (unten rechts) alle 0,5 s neu ein.
Mauszeiger weit weg vom Fenster halten, Fenster mit ⇧⌘4, Leertaste fotografieren, Hell und Dunkel
jeweils; Namen:

- `mac-reference/screenshots/overlay-scroller-idle.light.png`, `overlay-scroller-idle.dark.png`
  (ohne Maus)
- `mac-reference/screenshots/overlay-scroller-hover.light.png`, `overlay-scroller-hover.dark.png`
  (Zeiger auf dem Balken, zum Vergleich)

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
