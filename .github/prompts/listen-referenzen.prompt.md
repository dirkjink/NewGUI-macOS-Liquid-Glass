---
description: Referenzbilder und Maße von Tabellen, Gliederungen, Spaltenköpfen und Farbfeldern auf macOS 26 erzeugen und ausmessen
mode: agent
---

# Referenzen für Listen, Gliederungen und Farbfelder

## Ziel

Der macOS-Look soll als Nächstes Listen (NewGUIs `BListView`), Gliederungen (`BOutlineListView`), Listen mit Spalten
(`BColumnListView`) und die Farbwahl (`BColorControl`) zeichnen. Dafür fehlen Referenzbilder. Erzeuge sie auf diesem
Mac mit dem Referenzwerkzeug `tools/mac-reference/` und miss sie aus.

**Nur Bilder und Maße:** keine Änderungen am Look (`src/`), an den Tests oder an `external/NewGUI`. Die Umsetzung folgt
in einem eigenen PR.

## Vorbereitung

- **macOS-Version:** `sw_vers -productVersion` muss mit `26.` beginnen; sonst anhalten und melden.
- **Systemeinstellungen:** Akzentfarbe Blau, Kontrast normal, „Transparenz reduzieren“ aus. Abweichungen melden.
- **Unterwegs berichten:** Kommst du an einer Stelle nicht weiter (Build, Rendern, ein leeres Bild), halt dort an und
  sag dem Benutzer, was fehlt. Hör nicht ohne Meldung und ohne Daten auf.
- **Lesen:**
  - `tools/mac-reference/README.md`, `MacReference.swift` (Controls), `MacReferenceWindow.swift`, `analyze.py`;
  - `docs/mac-look-masse.md` (Aufbau der Tabellen, Abschnitt 5);
  - den Auftrag `.github/prompts/ungemessene-zustaende-messen.prompt.md`: wie dort ablegen, messen und dokumentieren.

## Was rendern

In `MacReference.swift` neue Einträge, hell und dunkel, 1x und 2x, nur mit öffentlicher AppKit-API. Bestehende
Einträge und Dateinamen nicht ändern. Inhalt jeweils Zeilen „Eins“, „Zwei“, „Drei“, „Vier“, die zweite gewählt.

| Datei | Was |
|---|---|
| `table-plain` | `NSTableView`, Stil `.plain`, eine Spalte ohne Kopf, 160 × 110 |
| `table-inset` | dasselbe im Stil `.inset` (macOS' Voreinstellung für Tabellen) |
| `table-inset-unfocused` | `table-inset`, aber die Tabelle ist nicht der First Responder (Auswahl ohne Fokus) |
| `table-columns` | `NSTableView` mit Kopf (`NSTableHeaderView`), zwei Spalten „Name“ und „Größe“, nach „Name“ aufsteigend sortiert, 220 × 120 |
| `outline-inset` | `NSOutlineView`, Stil `.inset`: „Eins“ aufgeklappt mit zwei Kindern, „Zwei“ zugeklappt (mit Kindern), ein Kind gewählt |
| `outline-sourcelist` | dasselbe im Stil `.sourceList` |
| `colorwell-default`, `colorwell-minimal`, `colorwell-expanded` | `NSColorWell` in den drei Stilen, Farbe Rot (#FF0000) |

Das Rendern mit `tools/mac-reference/run.sh` braucht **keine Freigabe**: Die Programme zeichnen ihre eigenen Fenster
in Bilder (`cacheDisplay`). Auf diesem Mac lassen sich „Bildschirmaufnahme“ und „Bedienungshilfen“ nicht einschalten;
benutze kein `screencapture` und frag nicht nach diesen Freigaben.

Erfasst `cacheDisplay` einen Teil nicht (z. B. die Auswahl, wenn macOS sie als eigene Layer zeichnet; prüf jedes Bild
mit Pillow), dann:

1. Zeig ihn in einem Demo-Fenster: `tools/mac-reference/MacReferenceDemo.swift` erweitern, gestartet mit
   `tools/mac-reference/demo.sh`.
2. Bitte den Benutzer um einen Screenshot mit ⇧⌘4, Leertaste und Klick auf das Fenster (macOS' eigenes Werkzeug, ohne
   Freigabe). Nenn ihm den Dateinamen unter `mac-reference/screenshots/` und sag, was im Fenster vorher einzustellen ist
   (hell oder dunkel, welche Zeile gewählt, Fokus).
3. Prüf, ob die Datei da ist und das Richtige zeigt, bevor du weitermachst.

## Was messen

Hell und dunkel, in Punkten, mit Farbe als Hex:

- **Zeilen:** Zeilenhöhe; Abstand des Texts vom linken Rand; Schriftgröße, soweit messbar.
- **Auswahl, mit und ohne Fokus:**
  - Farbe und Textfarbe der gewählten Zeile;
  - Einzug links und rechts, Radius der Ecken;
  - ob aufeinanderfolgende gewählte Zeilen verbunden sind, falls ohne Aufwand darstellbar.
- **Gliederung:**
  - Winkel (Disclosure) zu und auf: Größe, Strichstärke, Farbe, Lage;
  - Einzug je Ebene.
- **Source List:** Hintergrund; Unterschiede zur Inset-Tabelle.
- **Spaltenkopf:**
  - Höhe, Hintergrund, Textfarbe und -gewicht;
  - Trennlinien zwischen Spalten und unter dem Kopf;
  - Sortierpfeil: Größe, Lage, Farbe.
- **Farbfeld:** Größe, Radius, Rand (Breite, Farbe), Einzug der Farbfläche, bei `.expanded` der Knopf daneben.

## Ablage und Dokumentation

1. **Bilder:** `tools/mac-reference/run.sh`, dann die **neuen** Bilder und die aktualisierten `metrics*.txt` und
   `colors.txt` nach `mac-reference/` kopieren. Ändern sich bestehende Bilder: anhalten und melden, nicht überschreiben.
2. **`docs/mac-look-masse.md`:** ein neuer Abschnitt „Listen, Gliederungen, Spaltenköpfe, Farbfelder“ mit den
   Messwerten in Tabellen, je mit der Bilddatei als Quelle. Was nicht messbar war: „nicht messbar (Grund)“.
3. **`tools/mac-reference/README.md`:** die neuen Einträge, falls nötig ein Abschnitt für neue Screenshots.
4. **PR:** gegen `main` auf einem eigenen Branch, z. B. `look/list-references`.

## Regeln

- **Keine private AppKit-API.**
- **Grenzen:** keine Änderungen an `src/`, `tests/`, `external/NewGUI`, `vcpkg.json` oder den Workflows.
- **Staging:** Dateien einzeln stagen, kein `git add -A` oder `git add .`; gebaute Programme nicht einchecken.
- **Sprache:** Commit-Message und PR-Text auf Deutsch, Kommentare im Swift-Code auf Englisch, im Stil der Datei (Tabs).
- **Nicht raten:** Werte, die du nicht gemessen hast, nicht als gemessen eintragen.

## Abnahme

- [ ] Die neuen Bilder stammen von macOS 26; die bestehenden sind unverändert.
- [ ] Jeder Eintrag der Tabelle oben ist gerendert oder begründet als nicht darstellbar vermerkt.
- [ ] Die Messwerte stehen in `docs/mac-look-masse.md`, mit Quelle.
- [ ] Die CI ist grün (die Bilder ändern keine Tests).
