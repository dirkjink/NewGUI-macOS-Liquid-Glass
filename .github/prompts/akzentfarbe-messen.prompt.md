---
description: Die Akzentfarbe von macOS 26 auslesen, wie NewGUI sie bekommt, für das Standardblau und eine andere Farbe
mode: agent
---

# Akzentfarbe von macOS messen

## Ziel

Folgt eine NewGUI-Anwendung dem System, liest NewGUI die Akzentfarbe von macOS
(`NSColor.controlAccentColor`, in sRGB, je Kanal auf ein Byte gerundet) und gibt sie dem Look. Der macOS-Look
soll beim **Standardblau** seine gemessenen Töne behalten, ersetzt sie heute aber durch die gelieferte Farbe.
Um das zu korrigieren, muss bekannt sein, **welchen Wert macOS beim Standardblau genau liefert**, hell und dunkel.
Außerdem: welche Töne macOS selbst daraus für Listenauswahl und Fokusring ableitet.

Das ist eine reine Messung. Der Look wird **nicht** geändert, das passiert danach in einem eigenen PR.

## Vorbereitung

- `sw_vers -productVersion` muss mit `26.` beginnen; sonst **nicht weitermachen** und melden.
- Die Command Line Tools müssen da sein (`swift --version`). Ein Build des Looks ist **nicht** nötig.
- Das Skript ist schon da: `tools/mac-reference/AccentColors.swift`. Es gibt eine Markdown-Tabelle aus; hell und
  dunkel rechnet es selbst, das Erscheinungsbild des Systems muss dafür nicht umgestellt werden.

## Mit dem Benutzer reden

Der Benutzer sitzt am Mac und stellt die Akzentfarbe um; du startest das Skript und schreibst die Ergebnisse auf.
Er sieht nur deine Nachrichten, nicht diesen Prompt. Deshalb:

- **Die Texte unten wörtlich nehmen.** Zu jedem Schritt steht unter „Sag:“ der Text für den Benutzer. Schick ihn so,
  formuliere ihn nicht um und fasse nicht mehrere Schritte zusammen.
- **Ein Schritt je Nachricht**, dann auf die Antwort warten. Antwortet er knapp oder unklar („passt“), frag einmal
  nach, was er genau eingestellt hat.
- **Programme:** Es kommt nur eines vor.

  | Name in den Texten | Was der Benutzer sieht |
  | --- | --- |
  | **Systemeinstellungen** | die App „Systemeinstellungen“ (Zahnrad-Symbol im Dock) |

- Screenshots braucht diese Aufgabe nicht.

## Schritte

1. **Mehrfarbig (Voreinstellung).**

   Sag: „Bitte öffne die **Systemeinstellungen** und klick links auf **Erscheinungsbild**. Rechts gibt es die Zeile
   **Akzentfarbe** mit einer Reihe farbiger Kreise. Klick auf den **ersten Kreis ganz links**, den mit allen Farben
   (er heißt **Mehrfarbig**, der Name erscheint, wenn du mit der Maus darauf bleibst). Antworte mit **fertig**, wenn
   er ausgewählt ist, oder mit **gibt es nicht**, wenn es diesen Kreis nicht gibt.“

   Danach `swift tools/mac-reference/AccentColors.swift` ausführen und die Ausgabe vollständig festhalten. Steht
   in der ersten Zeile ein Wert für `AppleAccentColor`, war die Einstellung nicht Mehrfarbig: einmal nachfragen.

2. **Blau.**

   Sag: „Bitte klick in den **Systemeinstellungen** unter **Akzentfarbe** jetzt auf den **blauen Kreis** (der
   zweite von links). Antworte mit **fertig**, wenn er ausgewählt ist.“

   Das Skript erneut ausführen und die Ausgabe festhalten. Die erste Zeile sollte `AppleAccentColor: 4` zeigen.

3. **Grün** (für später: wie macOS Töne aus einer anderen Farbe ableitet).

   Sag: „Bitte klick unter **Akzentfarbe** auf den **grünen Kreis**. Antworte mit **fertig**, wenn er ausgewählt
   ist.“

   Das Skript erneut ausführen und die Ausgabe festhalten.

4. **Zurückstellen.**

   Sag: „Danke, das war alles. Bitte stell die **Akzentfarbe** in den **Systemeinstellungen** wieder auf den
   **ersten Kreis ganz links (Mehrfarbig)** oder auf das, was du vorher hattest. Antworte mit **fertig**.“

## Ergebnis

- In `docs/mac-look-masse.md`, Abschnitt 3 „Farben“, nach der Farbtabelle einen Unterabschnitt
  **„Akzentfarbe des Systems (`controlAccentColor`)“** anlegen. Für jede der drei Einstellungen die Tabelle des
  Skripts einfügen, mit Überschrift (Mehrfarbig, Blau, Grün), macOS-Version und dem Wert von `AppleAccentColor`.
- Darunter zwei Sätze Vergleich: Liefert `controlAccentColor` bei Mehrfarbig und bei Blau denselben Wert? Stimmen
  `selectedContentBackgroundColor` und `keyboardFocusIndicatorColor` bei Blau mit den gemessenen Werten der Tabelle
  oben überein (Auswahl #0064E1 / #0059D1, Tastaturfokus #0067F4 / #1AA9FF)? Abweichungen mit beiden Werten nennen.
- Die rohe Ausgabe der drei Läufe zusätzlich als `mac-reference/accent-colors.txt` ablegen.
- Einen PR „Akzentfarbe von macOS gemessen“ öffnen, mit den drei Tabellen im Text.

## Nicht tun

- `src/`, `include/`, `tests/` und `external/NewGUI` nicht ändern.
- Das Skript nur ändern, wenn es nicht läuft; dann die Änderung im PR begründen.
- Keine Werte schätzen oder runden, die das Skript nicht ausgibt.
