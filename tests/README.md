# Die Tests des macOS-Looks

GoogleTest mit NewGUIs Test-Kit (`ngui::testkit_main`), gerendert mit Skia, zum Vergleich auch mit
Blend2D (vcpkg-Feature `tests`).

| Datei | Inhalt |
|---|---|
| `MacLookTest.cpp` | wer der Look ist, dass er sich registrieren und als Plugin laden lässt, und dass er zeichnet und misst, was noch nicht in macOS-Gestalt gezeichnet wird, wie NewGUIs flacher Look |
| `CrossBackendTest.cpp` | der Look auf NewGUIs beiden Backends: jede Zeichenmethode in jedem Zustand, auch NewGUIs Erweiterungen (Switch, Stepper, Farbfeld, Listenzeilen, Menüschatten …), und der Fensterrahmen, hell und dunkel, mit Skalierung 1 und 2, mit Skia und Blend2D gerendert; beide müssen gleich aussehen (`CompareRasterizers()`) |
| `AccentTest.cpp` | die Controls in der Akzentfarbe des Systems: Default-Button, Checkbox und Radio-Button an, gedrückt und deaktiviert, Fokusring, mit Skia gerendert |
| `ButtonTest.cpp` | der Push-Button: Rahmen, Fläche, Fokusring, Beschriftung des Default-Buttons; mit Skia gegen die Referenzbilder in `mac-reference/` und gegen seinen Snapshot |
| `WindowFrameTest.cpp` | der Fensterrahmen (`MacWindowDecorator`): Geometrie mit Schatten und runden Ecken des Inhalts, Flags, schmale Fenster, Symbole unter der Maus; mit Skia gegen `window-plain-*.2x.png` und gegen seinen Snapshot; ein Fenster im macOS-Look auf NewGUIs Headless-Plattform |
| `CheckBoxTest.cpp` | Checkbox und Radio-Button: Kästchen, Markierung je Wert, Fokusring; mit Skia gegen die Referenzbilder und gegen ihren Snapshot |
| `PaletteTest.cpp` | die Systemfarben (`MacPalette()`): gemessene Rollen hell und dunkel, die Akzentfarbe, der Look bringt sie der Anwendung |
| `SliderTest.cpp` | Slider und Fortschrittsbalken: Füllung in der Akzentfarbe oder der Farbe der Anwendung, Teilstriche als Punkte, der Dreieck-Knopf als Knopf; mit Skia gegen `slider.*`, `slider-ticks.*` und `progress.*.2x.png` und gegen ihren Snapshot |
| `BoxTest.cpp` | Gruppenbox und Trennlinie: Fläche, Linie, Ränder, Abstand des Inhalts; mit Skia gegen `box.*` und `separator.*.2x.png`; eine `BBox` mit Controls in einem Fenster im macOS-Look, die auf der Fläche liegen, und ihr Snapshot |
| `TabTest.cpp` | die Tab-Leiste als Segmented Control und die Seiten darunter: Segmente mit geteiltem Pixel, gewähltes Segment, weiße Beschriftung nur am Tab; mit Skia gegen `tabs.*.2x.png`; eine `BTabView` in einem Fenster im macOS-Look als Snapshot |
| `PopUpTest.cpp` | der Popup-Button (`BMenuField`): Rahmen mit Fokus, Fläche mit und ohne Doppelpfeil; mit Skia gegen `popup.*.2x.png` und gegen seinen Snapshot; der Pull-down-Button (`BButton` mit Menü) |
| `TextFieldTest.cpp` | das Textfeld: Ring, Fokusring, Abstand der Text-View, ein `BTextControl` im Fenster; mit Skia gegen `textfield.*.2x.png` und gegen seinen Snapshot |
| `ScrollBarTest.cpp` | der Scrollbalken: Schlitz, Knopf, keine Pfeile, Rahmen der Scroll-View; mit Skia gegen `scroller-*-legacy.*.1x.png`; über dem Inhalt ohne und unter der Maus, gegen Ausschnitte von `screenshots/overlay-scroller-idle.*.png` und `menu*.png`, Ausblenden; `BScrollBar` im Fenster in beiden Stilen als Snapshot |
| `SwitchStepperTest.cpp` | Switch, Stepper und die Maße von Checkbox, Radio-Button und Slider-Knopf; mit Skia gegen `switch-*` und `stepper*.2x.png` (an, aus, gedrückt, deaktiviert) und gegen ihren Snapshot |
| `ListTest.cpp` | die Zeilen von Listen nach Art der Liste und Fokus, ihre Höhe, Textlage und Textfarbe, der Chevron, die Spaltenköpfe; mit Skia gegen `outline-inset.*`, `table-inset-unfocused.*` und `table-columns.*.2x.png`, die Form der Auswahl gegen `screenshots/listen-fokus-tabelle.*.png`; Liste, Gliederung und Spaltenliste im Fenster als Snapshot |
| `MenuTest.cpp` | das Menü: runde Ecken, Fläche mit Rand (Linie und Lichtkante), über macOS' Glas die Tönung und der Schatten nur neben dem Menü, gewählte Zeile, Schatten; mit Skia gegen `menu.*.2x.png`, Schatten und Rand gegen `screenshots/menu*.png`, und gegen seinen Snapshot |
| `MetricsTest.cpp` | die Höhen von Button, Popup-Button, Textfeld und Tabs (`ControlHeight()`) und die Controls zusammen in einem Fenster im macOS-Look als Snapshot |
| `Reference.h` | Lesen der Referenzbilder, das Control darin finden, eine Darstellung damit vergleichen |
| `fuzz/` | die Fuzz-Ziele und ihr Korpus (unten) |
| `embedding/` | kein Test des Testprogramms, sondern ein CMake-Projekt: eine Anwendung, die NewGUI selbst einbindet und den Look dazu; es prüft beim Konfigurieren, dass der Look NewGUIs Einstellungen der Anwendung unverändert lässt; `embedding/look-only/` dasselbe für eine Anwendung ohne eigenes NewGUI, der der Look NewGUI mitbringt (CI-Job „Embedding“) |

Ein Control in macOS-Gestalt bekommt eine eigene Testdatei, und seine Methoden kommen in
`kMacStyle` in `MacLookTest.cpp`: Von da an vergleicht der Test sie nicht mehr mit dem flachen
Look. Wo es ein Referenzbild gibt, prüft der Test die Pixel außerhalb der Beschriftung dagegen
(die Beschriftung ist bei macOS SF, bei NewGUI eine andere Schrift).

Snapshots vergleicht `EXPECT_IMAGE_SNAPSHOT` aus dem Test-Kit: Referenzen liegen unter
`tests/snapshots/`, neue oder geänderte entstehen mit `--update-snapshots` beim Aufruf von
`maclook_tests` (oder `NGUI_UPDATE_SNAPSHOTS=1 ctest --preset <Preset>`); ein fehlgeschlagener
Vergleich legt seinen Bericht in `build/<Preset>/snapshot-report/`, in der CI als Artefakt
`snapshot-report-<Job>`. Ein neuer Snapshot wird vor dem Einchecken angesehen.

## Begründungsblock

Jeder Test beginnt, wie in NewGUI, mit drei Kommentaren in genau dieser Reihenfolge:
`What is tested:`, `Success criteria:`, `Why it matters:`. Ein Label darf über mehrere Zeilen
gehen, ein viertes gibt es nicht. Folgen Given/When/Then-Kommentare, steht davor eine Zeile, die
nur `//` enthält.

```cpp
TEST(MacLookTest, IdentifiesItselfAsTheMacLook)
{
	// What is tested: ...
	// Success criteria: ...
	// Why it matters: ...
	//
	// Given
	...
}
```

Aus den Blöcken und dem Testlauf erzeugt `.github/scripts/generate-test-catalog.py` die Seite
**Test-Nachweis** der Doku-Site; der Build-Workflow prüft die Form der Blöcke bei jedem PR
(`--check`). Die erzeugte Seite wird nicht eingecheckt.

## Fuzzing

Code, der Daten von außen verarbeitet, bekommt ein Fuzz-Ziel `tests/fuzz/<Name>Fuzz.cpp` mit
`MACLOOK_FUZZ_TARGET(Name) { … }` aus `tests/fuzz/FuzzTarget.h` (aus NewGUI übernommen). Der
Rumpf prüft seine Invarianten mit `MACLOOK_FUZZ_CHECK` und trägt denselben Begründungsblock wie
ein Test. Beim Look sind das seine Zeichenmethoden: Views geben ihm ihre Grenzen, ihren Zustand
und ihre Beschriftungen, wie sie sind. `LookDraw` liest seine Eingabe als Folge von Aufrufen: ein
Byte wählt die Methode (sein oberstes Bit die dunkle Palette), die folgenden Bytes ihre Argumente;
es erreicht alle Zeichenmethoden und Maße, die der Look überschreibt. Der Korpus hat je Methode
eine Eingabe, hell und dunkel (`method-NN`, `method-NN-dark`). `WindowFrame` gibt dem Fensterrahmen
einen Zustand (Fenster-Look, Flags, Größe, Fokus, Titel, gedrückter Button, Hover) und fragt ihn
dann nach beliebigen Punkten. Ein Ziel läuft auf zwei Arten:

- **Regression, in jedem Testlauf** und mit jedem Compiler als Test `FuzzRegressionTest.<Name>`:
  die leere Eingabe und alle Dateien in `tests/fuzz/corpus/<Name>/`. Die Umgebungsvariable
  `MACLOOK_FUZZ_CORPUS_DIR` lässt einen anderen Korpus laufen, etwa die Funde eines Laufs.
- **Fuzzing, nachts** im Workflow `fuzz.yml`: libFuzzer mit AddressSanitizer und
  UndefinedBehaviorSanitizer (Preset `fuzz`, nur Clang, `CC=clang CXX=clang++`), je Ziel ein
  eigener Job, NewGUIs Code eingeschlossen; PRs, die die Ziele oder den Look ändern, fuzzen eine
  Minute je Ziel. Lokal: `cmake --preset fuzz && cmake --build --preset fuzz`, dann
  `build/fuzz/tests/maclook_fuzz_<Name> <Arbeitsverzeichnis>`.

Ein Fund (Artefakt `fuzz-finding-<Name>`) kommt nach `tests/fuzz/corpus/<Name>/` und ist damit
dauerhaft eine Regressionseingabe. Danach wird der Code korrigiert; liegt der Fehler in NewGUI,
dort.
