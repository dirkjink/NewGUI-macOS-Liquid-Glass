# Sicherheitsrichtlinie

## Unterstützte Versionen

Der macOS-Look entsteht gerade, eine Freigabe gibt es noch nicht. Sicherheitskorrekturen fließen
in `main` ein. Ab der ersten Freigabe erhält nur die jeweils neueste Version Korrekturen.

## Eine Schwachstelle melden

Schwachstellen bitte **nicht** als Issue melden, sondern vertraulich über
[GitHub Security Advisories](https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass/security/advisories/new).

Hilfreich sind:

- eine Beschreibung der Schwachstelle und ihrer Auswirkung
- die betroffene Version bzw. der Commit
- Schritte zur Reproduktion, wenn möglich mit einem kleinen Programm oder einer Eingabe, die den
  Fehler auslöst

Eine Eingangsbestätigung kommt innerhalb weniger Tage. Bitte vor einer Veröffentlichung
angemessen Zeit für eine Korrektur lassen. Fehler, die im Toolkit liegen, gehören zu
[NewGUI](https://github.com/dirkjink/NewGUI/security/advisories/new).

## Hinweise zum Umfang

Der Look zeichnet in jedem Fenster einer Anwendung. Er bekommt von den Views ihre Grenzen, ihren
Zustand und ihre Beschriftungen, so wie sie sind: leere, umgedrehte oder riesige Rechtecke und
Beschriftungen aus beliebigen Bytes. Als Plugin lädt ihn eine Anwendung mit ihren eigenen Rechten.
Ausdrücklich willkommen sind Meldungen über:

- **Speicherfehler** (Überläufe, Use-after-free, undefiniertes Verhalten) beim Zeichnen oder
  Vermessen,
- ein **Plugin**, das NewGUIs Loader trotz anderem Build-Schlüssel oder anderer
  Schnittstellenversion annimmt.

Bereits umgesetzte Maßnahmen:

- **Der Look zeichnet nur über den `DrawContext`** (Canvas, Palette, Textsystem), wie NewGUI es
  von jedem Look verlangt (Regel L3); er hält nach dem Erzeugen keinen veränderlichen Zustand
  (Regel L4).
- **Abhängigkeiten werden laufend geprüft.** Der Build-Workflow erzeugt eine SBOM (SPDX 2.3) von
  allem, was der Look ausliefert: die vcpkg-Abhängigkeiten (bisher keine) und NewGUI mit dem
  Commit des Submoduls. Er schlägt fehl, wenn eine davon von einer in [OSV](https://osv.dev/)
  bekannten Schwachstelle betroffen ist, bei jeder Änderung und wöchentlich. Ausnahmen stehen
  begründet und befristet in `osv-scanner.toml`. Die SBOM liegt jedem Lauf als Artefakt bei.
  Dependabot schlägt Aktualisierungen der vcpkg-Baseline, des NewGUI-Submoduls, der per SHA
  gepinnten Actions und der Python-Pakete der Doku vor.
- **Die Zeichenmethoden und der Fensterrahmen werden gefuzzt.** Das Fuzz-Ziel `libmaclook.MacControlLook.fuzz` ruft
  die Zeichenmethoden in beliebiger Folge mit beliebigen Rechtecken, Zuständen, Farben und
  Beschriftungen auf, `libmaclook.MacWindowDecorator.fuzz` gibt dem Fensterrahmen einen beliebigen Zustand (Größe, Titel,
  Flags, Buttons) und prüft seine Geometrie (`libmaclook/libmaclook/*.fuzz.cpp`, `libmaclook/tests/README.md`). Der Workflow Fuzz
  untersucht beide jede Nacht mit AddressSanitizer und
  UndefinedBehaviorSanitizer, NewGUIs Code eingeschlossen; jeder Testlauf spielt die
  eingecheckten Funde erneut ab.
- **Jede Änderung läuft durch AddressSanitizer und UndefinedBehaviorSanitizer.** Der
  Build-Workflow führt alle Tests auch im Preset `asan` aus.
- **Der Build ist reproduzierbar.** Gleicher Commit und gleicher Compiler ergeben eine
  byte-identische Bibliothek und ein byte-identisches Plugin. Der Build-Workflow prüft das bei
  jeder Änderung.
- **Release-Assets tragen eine SLSA-Provenance.** Der Release-Workflow baut Quellarchiv, Plugin
  und SBOM aus dem Release-Tag, hängt sie an das GitHub-Release und ergänzt eine mit Sigstore
  signierte SLSA-Provenance (`*.intoto.jsonl`), prüfbar mit
  [slsa-verifier](https://github.com/slsa-framework/slsa-verifier) (README, Abschnitt „Release“).
- **Statische Analyse und Scorecard, sobald das Repository öffentlich ist.** CodeQL (C++, die
  Workflows und die Python-Skripte) und OpenSSF Scorecard sind eingerichtet; solange das
  Repository privat ist, überspringen sie sich (README, Abschnitt „Privates Repository“).
