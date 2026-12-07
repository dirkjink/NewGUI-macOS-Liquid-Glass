---
description: Ungemessene Zustände des macOS-Looks auf einem Mac mit macOS 26 rendern, ausmessen und als Referenztests festhalten
mode: agent
---

# Ungemessene Zustände des macOS-Looks nachmessen

## Ziel

Der macOS-Look zeichnet mehrere Zustände nach Schätzung, weil es von ihnen keine Referenzbilder gibt. Diese Zustände
sollen auf diesem Mac mit dem Referenzwerkzeug `tools/mac-reference/` gerendert, ausgemessen und mit dem Look
verglichen werden. Weicht der Look ab, wird er angepasst; jeder Zustand bekommt einen Referenzvergleich als Test.

| Zustand | heute im Look (Schätzung) | Stelle in `docs/mac-look-masse.md` |
|---|---|---|
| Switch aus | Spur im Grau der Checkbox | „Switch“ |
| Switch deaktiviert (an und aus) | deaktivierter Akzent, Knopf halb durchsichtig | „Switch“ |
| Switch gedrückt | Akzent 10 % dunkler | „Switch“ |
| Stepper gedrückt (obere und untere Hälfte) | wie der gedrückte Button | „Stepper“ |
| Stepper deaktiviert | Winkel mit 25 % | „Stepper“ |
| Menürand im hellen Modus | Schwarz 15 % | „Menü“ |
| Overlay-Scrollbalken ohne Maus | Knopf wie mit Maus, 7 pt | „Scrollbalken“ |

## Vorbereitung

- **macOS-Version:** `sw_vers -productVersion` muss mit `26.` beginnen. Der Look ist gegen macOS 26 (Liquid Glass)
  gemessen; auf einer anderen Version **nicht weitermachen**, sondern melden.
- **Systemeinstellungen:**
  - Akzentfarbe Blau (Standard), Kontrast normal, „Transparenz reduzieren“ aus.
  - „Scrollbalken einblenden“: automatisch.
  - Abweichungen melden.
- **Repository:**
  - Mit Submodul auschecken: `git submodule update --init`.
  - Der Build braucht vcpkg (`VCPKG_ROOT`), siehe `README.md`.
  - Der erste Build baut Skia (15–20 Minuten).
- **Werkzeug:**
  - Braucht die Command Line Tools.
  - `analyze.py` braucht eine venv mit Pillow und numpy (siehe `tools/mac-reference/README.md`).

## Hintergrund (bitte zuerst lesen)

- `README.md`, `libmaclook/tests/README.md`, `docs/mac-look-masse.md` (Abschnitt 5 „Umsetzung“ mit den „Nicht gemessen“-Stellen).
- `tools/mac-reference/README.md`, `MacReference.swift` (Controls), `MacReferenceWindow.swift` (Scrollbalken, Menü),
  `demo.sh` (Demo-Fenster für Screenshots), `analyze.py`.
- Bestehende Referenzvergleiche als Vorbild: `libmaclook/tests/look/SwitchStepperTest.cpp`, `libmaclook/tests/look/MenuTest.cpp`,
  `libmaclook/tests/look/ScrollBarTest.cpp` (`OverOtherContentOnlyTheThumbShows`), Hilfen in `libmaclook/tests/support/Reference.hpp`.
- Der Look: `libmaclook/libmaclook/MacControlLook.cpp` (`DrawSwitch()`, `DrawStepperButton()`, `DrawOverlayScrollBar()`,
  `DrawMenuBackground()`).
- `external/NewGUI` ist ein Submodul (das Toolkit). **Nicht ändern.** Braucht der Look dort etwas, im PR beschreiben
  und aufhören.

## Schritte

1. **`MacReference.swift` erweitern**, nur mit öffentlicher AppKit-API:
   - `switch-off`: `NSSwitch` mit `.off`.
   - `switch-disabled-on` und `switch-disabled-off`.
   - `switch-pressed`, falls AppKit den gedrückten Zustand ohne private API zeichnen lässt.
   - `stepper-disabled`.
   - `stepper-pressed-up` und `stepper-pressed-down`, falls möglich (z. B. über `NSStepperCell`).
   - Bestehende Einträge und Dateinamen nicht ändern.
2. **`MacReferenceWindow.swift` erweitern: Overlay-Knopf ohne Maus.**
   - Der Knopf eines Overlay-`NSScroller`s wird ohne Maus schmaler gezeichnet als mit.
   - Als `scroller-{v,h}-overlay-idle.*` ablegen.
   - Die bestehenden `scroller-*-overlay.*` (mit Maus) nicht ändern.
3. **Menürand und -material im hellen Modus:**
   - `cacheDisplay` erfasst die Layer des Menüfensters nicht, deshalb ist `menu.light.*` außerhalb der gewählten
     Zeile durchsichtig.
   - Auf diesem Mac geht es per Screenshot. Der Weg aus `tools/mac-reference/README.md` (Abschnitt „Fensterecke,
     Schatten und Menühintergrund“): `demo.sh`, Popup öffnen, Fenster-Screenshot, oder `screencapture -l
     <Fenster-ID>`.
   - Ablage unter `mac-reference/screenshots/`, mit sprechendem Namen.
   - Braucht `screencapture` die Freigabe „Bildschirmaufnahme“: den Benutzer fragen, nicht umgehen.
4. **Neu erzeugen und übernehmen:**
   - `tools/mac-reference/run.sh` ausführen.
   - Die **neuen** Bilder und die aktualisierten `metrics*.txt`/`colors.txt` nach `mac-reference/` kopieren.
   - Bestehende Bilder sollen sich nicht ändern. Tun sie es doch (andere macOS-Version, andere Einstellungen):
     anhalten und melden, nicht überschreiben.
   - Gebaute Programme nicht einchecken (`.gitignore`).
5. **Ausmessen:**
   - Mit `analyze.py` und eigenen Pillow/numpy-Auswertungen: Farben, Breiten, Einzüge, Deckkraft, hell und dunkel.
   - Auswertungsskripte nicht einchecken.
6. **Je Zustand einen Referenzvergleich** in den bestehenden Testdateien, nach dem Muster der vorhandenen:
   - Skia, Maßstab 2 (Overlay-Scrollbalken: 1).
   - `Compare(..., 6, region)`.
   - **Schwelle setzen:** erst mit `AtLeast(101)` messen, dann die Schwelle unter den Messwert legen; den Messwert
     und den Grund für den Rest in den Kommentar „Success criteria“.
   - Jeder Test hat die Blöcke „What is tested / Success criteria / Why it matters“.
7. **Den Look nur anpassen, wo die Messung abweicht.**
   - Neue Konstanten oben in `MacControlLook.cpp`, mit Kommentar zur Quelle (Bilddatei, Wert).
   - Ziel: dieselbe Übereinstimmung wie bei den bestehenden Vergleichen, mindestens etwa 90 %.
8. **Snapshots** (`libmaclook/tests/snapshots/`):
   - Nur erneuern, wenn sich der Look sichtbar ändert: `--snapshot-dir=libmaclook/tests/snapshots --update-snapshots`.
   - Im PR nennen, welche und warum.
9. **Dokumentation:**
   - `docs/mac-look-masse.md`: Messwerte in die Tabellen; die „Nicht gemessen“-Stellen streichen oder begründen,
     warum etwas nicht messbar war.
   - `libmaclook/tests/README.md` und `tools/mac-reference/README.md` ergänzen.

## Regeln

- **Branch und PR:**
  - Auf einem eigenen Branch von `main` arbeiten, z. B. `look/measured-states`; PR gegen `main`.
  - Dateien einzeln stagen, kein `git add -A` oder `git add .`: lokale Notizen sollen nicht mitkommen.
- **Sprache und Stil:** Commit-Messages und PR-Text auf Deutsch, Code-Kommentare auf Englisch, im Stil der Datei
  (Tabs, Haiku-Stil).
- **Warnungsfreier Build:** Warnungen beheben, nicht unterdrücken.
- **Keine private AppKit-API.**
- **Grenzen:** keine Änderungen an `external/NewGUI`, `vcpkg.json` oder den Workflows.
- **Nicht raten:** Lässt sich ein Zustand nicht rendern, wird er als „nicht messbar (Grund)“ dokumentiert, nicht
  geschätzt.

## Prüfen vor dem Abschluss

```sh
cmake --workflow --preset ci
cmake --preset asan && cmake --build --preset asan && ctest --preset asan
python3 .github/scripts/generate-test-catalog.py --check
```

Die CI baut auch unter Linux, Windows und älterem macOS. Die Referenztests müssen dort genauso bestehen; sie
vergleichen nur Bilder aus `mac-reference/`, nicht das laufende System.

## Abnahme

- [ ] Die neuen Referenzbilder stammen von macOS 26; die bestehenden sind unverändert.
- [ ] Jeder Zustand der Tabelle oben hat einen Referenztest, oder ist begründet als nicht messbar dokumentiert.
- [ ] Die Schwellen liegen unter den Messwerten; die Messwerte stehen in den Testkommentaren.
- [ ] `docs/mac-look-masse.md`, `libmaclook/tests/README.md` und `tools/mac-reference/README.md` sind aktuell.
- [ ] CI ist grün.
