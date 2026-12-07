# Memo: Zurückgestellte Themen

Stand: 2026-12-06. Zwei Themen sind bewusst zurückgestellt. Dieses Memo hält fest, was über sie bekannt ist, welche
Wege es gibt und was vor dem Beginn zu entscheiden ist. Beide verlangen Änderungen in NewGUI zuerst; der Look folgt.

| Thema | Plattform | Beobachtet? | Aufwand (geschätzt) | Zu entscheiden |
| --- | --- | --- | --- | --- |
| 1. Schatten unter Windows abgeschnitten | Windows | nein, aus SDLs Quelltext gefolgert | mittel: Win32 in NewGUI, ein Test unter Windows | wo und wie unter Windows getestet wird |
| 2. Seitenleiste aus Glas | macOS | ja: macOS' Seitenleiste ist durchscheinend, unsere deckend | groß: Canvas, Material, Look | ob das Canvas einen ersetzenden Mischmodus bekommt |

## 1. Schatten von Fenstern und Menüs unter Windows

### Befund

NewGUIs Fenster mit eigenem Rahmen (`BWindowFrames::Look`) und die Popups der Menüs sind transparente Fenster: Der Look
zeichnet Schatten und runde Ecken hinein. Damit Klicks auf den Schatten an das gehen, was darunter liegt, sagt NewGUI der
Plattform, wo das Fenster die Maus nimmt (`WindowFrameLayout::input`, Spezifikation 18.16). Unter Windows setzt
`ApplyInputShape()` (`libngui/libngui/platform/sdl3/SdlPlatform.cpp`) das mit `SDL_SetWindowShape()` um:

- **Windows:** SDL macht daraus `SetWindowRgn()` (`SDL_windowsshape.c`). Eine Fensterregion beschneidet aber nicht nur die
  Maus, sondern auch das Gezeichnete. **Der Schatten wird vermutlich abgeschnitten.** Unter macOS war es dieselbe Ursache
  (SDLs Renderer maskierte das Fenster); behoben mit NewGUI #304 und dem nativen Weg in `CocoaInputShape.mm`
  (`ignoresMouseEvents`, je nach Lage der Maus umgeschaltet).
- **Linux (erledigt, NewGUI #347):** Die Vermutung, unter X11 bleibe der Schatten stehen, war falsch. SDL setzt dort
  zwar nur die Eingabeform, sein Renderer maskiert das Bild beim Anzeigen aber trotzdem mit der Form
  (`SDL_RenderApplyWindowShape()`), unter Wayland ebenso. Unter GNOME war der Schatten des Rahmens wenige Pixel außerhalb
  rechteckig abgeschnitten (2026-12-06, über XWayland). Seit NewGUI #347 setzt NewGUI die Eingabeform unter Wayland und
  X11 nativ (`LinuxInputShape.cpp`), ohne `SDL_SetWindowShape()`.

Unter Windows ist nichts beobachtet: Es gibt keinen Desktop-Test unter Windows. Der Look selbst zeichnet überall gleich
(Skia). Weil SDLs Renderer unter Windows ebenso maskiert, ist der Schatten dort mit hoher Wahrscheinlichkeit
abgeschnitten, auch ohne `SetWindowRgn()`.

### Wege

Eine einfache Korrektur der Notiz in `docs/mac-look-masse.md`: `WM_NCHITTEST` mit `HTTRANSPARENT` über dem Schatten reicht
allein nicht. Windows reicht den Klick damit nur an Fenster **desselben Threads** weiter, nicht an andere Programme unter dem
Schatten. Außerdem kennt SDLs Hit-Test (`SDL_SetWindowHitTest`, über den NewGUI schon Ziehen und Vergrößern meldet) keinen
Wert für „durchlässig“.

| Weg | Wie | Schatten | Klick auf den Schatten | Bemerkung |
| --- | --- | --- | --- | --- |
| A | Kein `SDL_SetWindowShape()` unter Windows; Fensterprozedur unterklassen (`SetWindowSubclass`), `WM_NCHITTEST` außerhalb der Klickfläche `HTTRANSPARENT` | bleibt | geht an eigene Fenster darunter; über fremden Programmen nimmt ihn das Fenster | klein, ein erster Schritt |
| B | wie macOS: das Fenster je nach Lage der Maus durchlässig schalten (`WS_EX_TRANSPARENT`, unter Windows nur zusammen mit `WS_EX_LAYERED` wirksam), die Lage der Maus über einen Zeitgeber oder einen Maus-Hook verfolgen | bleibt, falls `WS_EX_LAYERED` mit SDLs Transparenz (DWM, `DwmEnableBlurBehindWindow`) zusammengeht | geht überall an das, was darunter liegt | vollständig; ob `WS_EX_LAYERED` die Darstellung ändert, ist auszuprobieren |
| C | nichts ändern, Schatten unter Windows abschalten (`MenuShadowInsets()` und Rahmen-Schatten nur, wo die Plattform es kann) | keiner | – | Rückfall, falls A und B scheitern |

**Empfehlung:** A zuerst (behebt das Sichtbare), B danach, wenn A sich bewährt. Beides gehört in NewGUI
(`libngui/libngui/platform/sdl3/`, eine `WinInputShape.cpp` neben `CocoaInputShape.mm`), mit Spezifikation 18.16 und einem Eintrag im
ADR zu runden Ecken und Schatten (ADR-114).

### Prüfen

- Die CI baut Windows schon (MSVC 2022); Unit-Tests können die Darstellung nicht prüfen.
- Nötig ist ein Durchgang auf einem echten Windows-Desktop: Fenster und Menü mit Schatten, Klick auf den Schatten über dem
  eigenen Fenster und über einem fremden Programm, Vergrößern an den Rändern. **Offen: Wo?** Bisher gibt es nur einen
  Mac (Copilot). Möglich wären ein Windows-Rechner mit Copilot wie am Mac (eigener Prompt nach dem Muster von
  `.github/prompts/desktop-test-macos.prompt.md`) oder eine VM.
- Bei der Gelegenheit X11 (Linux-Desktop) mitprüfen.

## 2. Seitenleiste aus Glas

### Befund

macOS 26 zeichnet die Seitenleiste (Source List, `NSOutlineView` im Stil `.sourceList`) aus Glas: Was hinter dem Fenster
liegt, scheint verwischt durch. Der Look zeichnet eine Liste, die die Anwendung als Seitenleiste markiert
(`BListView::SetSidebar(true)`), deckend in der gemessenen Farbe (#E4E4E4 / #3A3A3A, `docs/mac-look-masse.md`, Source
List). In macOS 26 schwebt die Seitenleiste außerdem als gerundete Glasfläche etwas vom Fensterrand abgesetzt; Form und
Abstand sind nicht gemessen.

### Was es schon gibt

Die Menüs haben das Material bereits (ADR-128, Spezifikation 18.20):

- `PlatformWindow::SetMaterials(areas)` legt macOS' `NSGlassEffectView` hinter beliebige Flächen eines transparenten
  Fensters. Hauptfenster mit NewGUIs Rahmen sind schon transparent (`spec.transparent = fDecorator != nullptr`).
- `ControlLook::MaterialTint(material, palette)` und `DrawContext::materials` sagen dem Look, dass er tönt statt deckend zu
  füllen.

### Was fehlt

1. **Löcher ins Fenster:** Ein Menü ist ein eigenes Fenster, das nichts deckend füllt. Eine Seitenleiste liegt dagegen
   **in** einem Fenster, dessen Eltern-Views ihren Hintergrund schon deckend gemalt haben. Damit das Glas durchscheint,
   müssen die Pixel unter der Seitenleiste wieder durchsichtig werden. Das Core-Profil des Canvas kennt genau einen
   Mischmodus, SrcOver (Spezifikation 4.3); `Caps::blendModes` ist vorgesehen, aber nicht umgesetzt (Blend2D
   meldet ihn nicht). Gebraucht wird ein ersetzendes Füllen (Skia: `SkBlendMode::kSrc` oder `kClear`), etwa
   `Canvas::ClearRect()`/`ClearRRect()` oder ein Mischmodus am `Paint`.
2. **Material der Seitenleiste:** `Material::Sidebar` neben `Material::Menu`; macOS' Ansicht dafür (Glas oder
   `NSVisualEffectMaterialSidebar`) im Desktop-Vergleich wählen, wie bei den Menüs.
3. **Flächen verfolgen:** Das Fenster sammelt die Flächen seiner Seitenleisten (in Fensterkoordinaten, mit Radius) und
   meldet sie bei jeder Änderung von Lage und Größe neu (`SetMaterials()`), auch beim Ein- und Ausblenden.
4. **Look:** `ListBackground()` der Seitenleiste tönt mit `materials`, statt deckend zu füllen; die Auswahl bleibt deckend.
   Form der schwebenden Seitenleiste messen.

### Risiken

- Der Canvas-Mischmodus berührt das Core-Profil und alle Backends (Skia, Blend2D, SVG-Export, Dump), dazu die Regeln für
  Teilaktualisierung (nur geänderte Flächen werden neu gerastert) und Snapshots.
- Text über durchsichtigen Pixeln: Skia glättet ihn dort nur in Graustufen, nicht subpixelweise; er kann etwas weicher
  wirken.
- Nur macOS hat Materialien; anderswo bleibt die Seitenleiste deckend (wie bisher).

### Zu entscheiden

- Soll das Canvas einen ersetzenden Mischmodus bekommen (ein ADR: als Teil des Core-Profils oder als Fähigkeit über
  `Caps::blendModes`)? Davon hängt alles Weitere ab.
- Gilt das nur für Seitenleisten oder allgemein für Flächen, die eine View als Material markiert (spätere Werkzeugleisten,
  Inspektoren)? Allgemein wäre sauberer, ist aber mehr.

### Reihenfolge, wenn es losgeht

1. ADR und Spezifikation zum Mischmodus, Umsetzung in den Backends (NewGUI).
2. `Material::Sidebar`, Flächen im Fenster sammeln, `SetMaterials()` für Hauptfenster (NewGUI, Schnittstellenversion
   erhöhen).
3. Look: Tönung der Seitenleiste.
4. Desktop-Vergleich am Mac (Ansichten wie bei den Menüs), dann Tönung messen.

## Verweise

- `docs/mac-look-masse.md`: „Weiter offen, andere Plattformen“ (Windows) und „Source List“ (Seitenleiste).
- NewGUI: ADR-114 (runde Ecken und Schatten), ADR-128 (Materialien hinter Menüs), Spezifikation 18.16, 18.17, 18.20,
  4.3 (Farbe und Blending).
- NewGUI #304 (Klickfläche unter macOS nativ), #319/#320 (`CocoaInputShape`), #323 bis #325 (Material der Menüs).
