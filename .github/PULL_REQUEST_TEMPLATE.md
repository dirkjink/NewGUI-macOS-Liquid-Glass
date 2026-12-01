## Was

<!-- Was ändert dieser PR? -->

## Warum

<!-- Warum ist die Änderung nötig? Issue verlinken, falls vorhanden: Fixes #... -->

## Checkliste

- [ ] `cmake --workflow --preset ci` läuft lokal durch (Bauen und Tests, Warnungen als Fehler)
- [ ] `cmake --build --preset asan` und `ctest --preset asan` laufen durch
- [ ] Verhaltensänderungen sind durch Tests abgedeckt, geänderte Controls durch Referenzbilder
- [ ] Neue Maße stehen in `docs/mac-look-masse.md`, mit ihrer Quelle
- [ ] README ist angepasst, wo nötig
