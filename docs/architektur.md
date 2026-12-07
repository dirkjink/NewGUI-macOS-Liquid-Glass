# Architektur des macOS-Looks

Dieses Dokument beschreibt, woraus der macOS-Look (Liquid Glass) besteht, wie er in NewGUI eingebunden ist und
wie seine Teile zusammenarbeiten. Grundlage ist das UML-2.0-Diagramm unten. Es zeigt nicht jede Methode, sondern
die, an denen der Zweck einer Klasse sichtbar wird. Die Regeln L1 bis L15 und die Abschnitte 18.x verweisen auf
NewGUIs Spezifikation (`external/NewGUI/docs/canvas-core-profil-spezifikation.md`, Abschnitt 18 „Looks“).

![Komponenten und Einbindung des macOS-Looks (UML 2.0)](architektur.svg)

## 1. Überblick

Ein **Look** entscheidet in NewGUI, wie Controls aussehen: wie ein Button, eine Checkbox, eine Liste oder ein
Fensterrahmen gezeichnet wird und wie groß sie sind. Die Controls (`BButton`, `BCheckBox`, `BListView` …) wissen
das nicht selbst. Sie fragen beim Zeichnen den Look ihres Fensters und übergeben ihm Rechteck, Zustand und Farbe.

Der macOS-Look ist ein solcher Look, aber kein Teil von NewGUI. Er liegt in einem eigenen Repository und bindet
NewGUI als Git-Submodul (`external/NewGUI`) ein. Er hat drei Rollen, die das Diagramm als Komponenten zeigt:

| Komponente | Art | Was sie ist |
|---|---|---|
| **Anwendung** | fremder Code | ein Programm, das NewGUI benutzt und den macOS-Look wählt |
| **NewGUI-macOS-Liquid-Glass** | dieses Repository | der Look als statische Bibliothek `maclook::maclook` und als Look-Plugin `ngui-look-mac-liquid-glass` |
| **NewGUI** | Submodul | das Toolkit: Basisklassen der Looks, Registry, Anwendung, Zeichenschicht |

Der Look hängt nur von NewGUIs **Core** ab, ohne Plattform, Backend oder Text-Subsystem. Er zeichnet
ausschließlich über den `DrawContext`, den NewGUI ihm übergibt (Regel L1). Deshalb läuft er auf jedem Backend
und jeder Plattform, die NewGUI hat (Abschnitt 6).

## 2. Die Komponenten

### 2.1 `maclook::maclook`: die Bibliothek

Die Bibliothek (statisch, mit `BUILD_SHARED_LIBS` gemeinsam) enthält den ganzen Look. Sie ist das Paket
`libmaclook/` nach dem Layout P1204R0. Eine Anwendung, die NewGUI mit `add_subdirectory()` baut, bindet das
Paket daneben ein und linkt sie direkt:

```cmake
add_subdirectory(external/NewGUI-macOS-Liquid-Glass/libmaclook)
target_link_libraries(app PRIVATE maclook::maclook)
```

Das Paket benutzt das NewGUI der Anwendung oder, für sich gebaut, ein installiertes (`find_package(libngui)`),
und lässt dessen Einstellungen unverändert. Eine Anwendung ohne eigenes NewGUI bindet stattdessen das
Wurzelverzeichnis ein, den Workspace: Er bringt NewGUI aus dem Submodul mit und schaltet nur ein, was die Tests
des Looks brauchen (Test-Kit, Skia, Blend2D); die übrigen Optionen wählt die Anwendung, etwa
`-DLIBNGUI_WITH_SKIA=ON`. `libmaclook/tests/embedding`,
`libmaclook/tests/embedding/look-only` und der CI-Job „Embedding“ prüfen beide Fälle.

| Datei | Inhalt |
|---|---|
| `libmaclook/libmaclook/MacLook.hpp` | die öffentliche Schnittstelle (der einzige öffentliche Header) |
| `libmaclook/libmaclook/MacControlLook.cpp`, `private/MacControlLook.hpp` | die Klasse `MacControlLook`: alles, was Controls betrifft |
| `libmaclook/libmaclook/MacWindowDecorator.cpp`, `private/MacWindowDecorator.hpp` | die Klasse `MacWindowDecorator`: der Fensterrahmen |
| `libmaclook/libmaclook/MacPalette.cpp` | die Systemfarben von macOS (`MacPalette()`) |
| `libmaclook/libmaclook/private/MacColors.hpp` | `Shade` und `Hex()`: Farben für hell und dunkel |

### 2.2 `ngui-look-mac-liquid-glass`: das Plugin

Dasselbe als ladbares Modul (`.so`, unter Windows `.dll`) für Anwendungen, die den Look nicht linken, sondern
zur Laufzeit laden. `libmaclook/libmaclook/MacLookPlugin.cpp` enthält nur die Fabrik `CreatePluginLook()` und das Makro
`NGUI_LOOK_PLUGIN`. Das Makro exportiert drei C-Funktionen, mit dem eigenen, von CMake erzeugten
Export-Makro des Plugins (`LIBMACLOOK_PLUGIN_EXPORT`):

- `ngui_create_control_look(interfaceVersion)` erzeugt den Look, oder `nullptr`, wenn die Schnittstellenversion
  nicht passt (Regel L12);
- `ngui_destroy_control_look(look)` gibt ihn frei;
- `ngui_look_plugin_build_key()` nennt Compiler und NewGUI-Version, mit denen das Plugin gebaut wurde.

Das Plugin kompiliert die Quellen des Looks selbst und linkt `libngui` statisch («link» im Diagramm). Es hat also eine eigene Kopie von
NewGUIs Code. Darum prüft NewGUI beim Laden den Build-Key und lehnt ein Plugin ab, das nicht mit demselben
Compiler und derselben NewGUI-Version gebaut wurde. Das ist sicherer, als ein unpassendes Plugin abstürzen zu
lassen. Die Kopie bleibt im Plugin: NewGUI ist mit Sichtbarkeit `hidden` übersetzt (NewGUIs ADR-131), das Plugin
exportiert von ihr nichts und überlagert so nicht das NewGUI einer Anwendung.

### 2.3 NewGUI

Aus NewGUI zeigt das Diagramm nur die Teile, mit denen der Look zu tun hat:

| Teil | Rolle für den Look |
|---|---|
| `ControlLook` | abstrakte Basisklasse aller Looks: rund 100 virtuelle Methoden (Zeichnen, Maße, Farben), Schnittstellenversion 23 |
| `WindowDecorator` | abstrakte Basisklasse der Fensterrahmen: Geometrie, Trefferflächen, Zeichnen |
| `FlatLook` | NewGUIs flacher Look; der macOS-Look gibt ihm ab, was er noch nicht selbst zeichnet |
| `LookRegistry` | verwaltet die Looks unter ihrer Id, lädt Plugins, kennt den aktuellen Look |
| `BApplication` | stellt die Farben der Anwendung ein und fragt dafür den aktuellen Look |
| `DrawContext` | das, womit ein Look zeichnet: Canvas, Palette, TextSystem, Skalierung |
| `gfx::Canvas` | zeichnet Operationen als DisplayList auf |
| `gfx::Backend` | rendert eine DisplayList: Skia (Standard) oder Blend2D |

## 3. Die Klassen

### 3.1 Die öffentliche Schnittstelle (`maclook`, «utility»)

`libmaclook/libmaclook/MacLook.hpp` ist alles, was eine Anwendung vom Look sieht. Die Klassen dahinter sind privat:

| Element | Zweck |
|---|---|
| `kMacLookId = "mac-liquid-glass"` | die Id des Looks in der Registry, in `NGUI_CONTROL_LOOK` und in Einstellungen |
| `CreateMacLook()` | erzeugt den Look als `shared_ptr<const ControlLook>` |
| `RegisterMacLook(registry)` | trägt ihn in eine `LookRegistry` ein; `false`, wenn die Id schon belegt ist |
| `MacPalette(dark, accent)` | die Systemfarben von macOS 26, hell oder dunkel, auf Wunsch mit einer Akzentfarbe |

Die Id nennt Apples Designgeneration, nicht eine macOS-Version. Kleine Änderungen späterer macOS-Versionen werden
in diesem Look nachgemessen; dann steigt `LookInfo::version`. Ein neues Design von Apple wird ein eigener Look in
einem eigenen Repository.

### 3.2 `MacControlLook`

Die zentrale Klasse. Sie erbt von `ControlLook` und ist `final`. Ihre Methoden fallen in vier Gruppen:

| Gruppe | Beispiele aus dem Diagramm | Wozu |
|---|---|---|
| Identität | `Info(): LookInfo` | Id, Anzeigename „macOS Liquid Glass“, Version, verlangte Konformitätsstufe C2 |
| Zeichnen | `DrawButtonBackground()`, `DrawCheckBox()`, `DrawListRow()`, `DrawMenuShadow()` | jedes Control in jedem Zustand (fokussiert, gedrückt, deaktiviert, an …), hell und dunkel |
| Maße | `ControlHeight(kind, text)`, auch `SwitchSize()`, `MarkFocusInsets()` | macOS' Größen, mit der Schrift skaliert; NewGUIs Controls fragen sie für ihre bevorzugte Größe |
| Farben und Rahmen | `Colors(dark, accent)`, `CreateWindowDecorator(text)` | bringt die Palette und den Fensterrahmen mit |

Typisch für eine Zeichenmethode ist `DrawCheckBox()`: Sie bekommt den `DrawContext`, das Rechteck, eine
Grundfarbe und die Zustände als Flags. Mit der privaten Hilfe `_DrawMarkBox()` zeichnet sie das gerundete
Kästchen in der Farbe des Zustands, mit `FillRRect()` und für den Fokusring `FillRing()` auf der Canvas. Danach
setzt sie den Haken als `StrokePolyline()`.

**Das Attribut `fBase`.** Der Look hält NewGUIs flachen Look (`FlatLook`, erzeugt mit `CreateFlatLook()`) und
gibt ihm alles weiter, was er noch nicht in macOS-Gestalt zeichnet («delegate» im Diagramm). Heute sind das zum
Beispiel die Pfeile der Scrollbalken, die Menüleiste und die Beschriftungen bis auf ihre Farbe. So ist der Look
von Anfang an vollständig: Jede Methode zeichnet etwas Brauchbares, und die macOS-Gestalt ersetzt die flache
Methode für Methode. Weil der flache Look lineare Verläufe zeichnet, verlangt der macOS-Look Konformitätsstufe C2.

**Unveränderlich.** Alle Methoden sind `const`, und nach dem Konstruktor ändert sich am Objekt nichts mehr
(Regel L4). Mehrere Fenster, jedes mit eigenem Thread, zeichnen gleichzeitig mit demselben Look. Auch `fBase`
wird nur im Konstruktor gesetzt.

**Rechteck per Referenz.** Wie in Haiku verkleinern die `Draw…Frame()`-Methoden das übergebene Rechteck um den
Rand, den sie verbraucht haben, damit `Draw…Background()` im Rest zeichnet (Regel L6). Beim Push-Button ist der
„Rand“ der Platz für den Fokusring außerhalb der Fläche.

### 3.3 `MacWindowDecorator`

Der Fensterrahmen, wenn NewGUI ihn selbst zeichnet (`NGUI_WINDOW_FRAMES=look`, Abschnitt 18.9): Titelleiste mit
den drei farbigen Knöpfen, Titel, Umriss, Schatten. `MacControlLook::CreateWindowDecorator()` erzeugt für jedes
Fenster einen eigenen Rahmen («create» im Diagramm). Den Rahmen kann eine Anwendung auch getrennt vom Look der
Controls wählen (`NGUI_WINDOW_FRAMES=look:mac-liquid-glass`): Dann erzeugt NewGUI ihn mit diesem Look für Fenster,
deren Controls ein anderer Look zeichnet.

| Operation | Zweck |
|---|---|
| `Draw(context)` | zeichnet Schatten, Umriss, Titelleiste, Knöpfe und Titel |
| `RegionAt(where): Region` | welcher Teil an einem Punkt liegt: Titelleiste, ein Knopf, eine Kante, eine Ecke |
| `ResizeAreas()` | die Flächen, an denen das Fenster vergrößert wird, wie unter macOS an allen Kanten |
| `ContentShape(): RRect` | die Form des Inhalts, unten mit runden Ecken |
| `_DrawShadow(context)` | der Schatten als Ringe abnehmender Deckkraft, weil NewGUI keinen Blur kennt |

Anders als ein Look **hat ein Rahmen Zustand**: Titel, Fokus, gedrückte Knöpfe und die Maus über ihnen. Er
gehört dem Thread seines Fensters, das ihn nur von dort aufruft (Regel L13). Das Fenster hält den Look, der den
Rahmen gemacht hat, bis der Rahmen zerstört ist (Regel L14), denn der Code des Rahmens kann in einem Plugin liegen.

### 3.4 `Shade` und `Hex()`

Fast jede Farbe des Looks gibt es zweimal, hell und dunkel. `Shade` hält beide, `For(palette)` wählt nach
`Palette::IsDark()`. `Hex(0xRRGGBB, alpha)` schreibt eine Farbe so, wie sie in den Messungen steht. Beide nutzen
`MacControlLook`, `MacWindowDecorator` und `MacPalette()` («use»).

## 4. Abläufe

### 4.1 Den Look wählen

Eine Anwendung hat drei Wege, die das Diagramm oben zeigt:

1. **Als Bibliothek:** `maclook::RegisterMacLook(LookRegistry::Default())` trägt die Fabrik `CreateMacLook` in
   die Registry ein («call» `Register()`). Danach `LookRegistry::Default().SetCurrent(maclook::kMacLookId)`.
2. **Als Plugin:** `LookRegistry::Default().LoadPlugin("ngui-look-mac-liquid-glass.so")` lädt das Modul
   («load»), prüft Build-Key und Schnittstellenversion und trägt den Look unter seiner Id ein.
3. **Ohne Code-Änderung:** `NGUI_CONTROL_LOOK=mac-liquid-glass` wählt ihn beim Start, wenn er registriert ist;
   `NGUI_LOOK_PATH` nennt Verzeichnisse mit Plugins.

Bevor die Registry einen Look aktiviert, prüft sie seine Konformitätsstufe gegen das aktive Backend (Regel L9).
Der macOS-Look verlangt C2, das Skia und Blend2D erfüllen.

### 4.2 Ein Control zeichnen

1. Ein Fenster zeichnet einen Frame. Ein `BButton` holt in seinem `Draw()` den Look des Fensters
   (`BView::Look()`).
2. Er ruft `DrawButtonFrame()` und `DrawButtonBackground()` mit einem `DrawContext` auf: der `gfx::Canvas` des
   Fensters, der aktuellen Palette, dem TextSystem und der Skalierung.
3. `MacControlLook` zeichnet auf die Canvas, etwa eine gerundete Fläche (`FillRRect()`) und den Fokusring
   (`FillRing()`). Die Canvas **zeichnet nicht**, sie zeichnet **auf**: Jede Operation landet in einer
   DisplayList.
4. Am Ende des Frames rendert das Backend (`gfx::Backend`, «render») die DisplayList in Pixel: Skia als
   Standard, auf Wunsch Blend2D.

Diese Trennung ist der Grund, warum der Look kein Backend kennt und warum seine Tests zeichnen können, ohne ein
Fenster zu öffnen.

### 4.3 Die Farben der Anwendung

Folgt eine Anwendung dem System (`BColorScheme::System`, Voreinstellung), stellt `BApplication` ihre Palette
neu ein, sobald sich etwas ändert: Start, Wechsel zwischen hell und dunkel, andere Akzentfarbe, anderer Look. Dazu
fragt sie über `LookRegistry::Current()` den aktuellen Look nach seinen Farben: `Colors(dark, accent)`
(Abschnitt 18.10, Regel L15).

`MacControlLook::Colors()` gibt `MacPalette(dark, accent)` zurück («call» `MacPalette()`): die gemessenen
Systemfarben von macOS 26. Rollen, die nicht gemessen wurden, behalten Haikus Farbe. Bringt das System eine
Akzentfarbe mit, übernehmen die Akzentrollen sie (Häkchen, Fortschritt, Fokus, Auswahl). Mit
`BApplication::SetAccentColor(BAccentColor::Look)` behält die Anwendung stattdessen die gemessenen Farben des
Looks, ohne Code-Änderung mit `NGUI_ACCENT_COLOR=look`. Mit `BApplication::SetAccentColor(farbe)` oder
`NGUI_ACCENT_COLOR=#rrggbb` gibt die Anwendung eine eigene Akzentfarbe vor (`BAccentColor::Custom`), in jedem
Farbschema und zur Laufzeit änderbar; `Colors()` bekommt sie wie die des Systems.

### 4.4 Menüs über Glas

Unter macOS legt NewGUI ein natives Material (`NSGlassEffectView`) hinter offene Menüs (Abschnitt 18.20). Ob es
das tut, steht im `DrawContext` (`materials`). Der Look zeichnet dann statt einer deckenden Fläche nur eine leichte
Tönung (`MaterialTint()`). Den Schatten zeichnet er neben das Menü, nicht darunter (`DrawMenuShadow()`); sonst
schiene er durch das Glas.

## 5. Wie der Look gemessen ist

Die Werte im Code sind keine Schätzungen, sondern Messungen an macOS 26. Gemessen wurde an nativen
AppKit-Controls, die `tools/mac-reference/` auf einem Mac rendert, und an Bildschirmfotos echter Fenster.

- Jedes Maß ist eine benannte Konstante in `libmaclook/libmaclook/MacControlLook.cpp` oder `libmaclook/libmaclook/MacWindowDecorator.cpp`. Im
  Kommentar darüber stehen das Referenzbild und der Abschnitt der Maßtabelle (`docs/mac-look-masse.md`).
- Werte, die nicht gemessen werden konnten, sind im Kommentar mit „Not measured“ markiert und bleiben so auffindbar.
- Die Übereinstimmung mit macOS steht je Teil im README, im Durchschnitt 97,40 %.

## 6. Abhängigkeiten und Backends

| Ziel | braucht |
|---|---|
| `maclook::maclook`, Plugin | nur NewGUIs Core (`ngui::ngui`), ohne Fremdbibliotheken |
| Tests | zusätzlich GoogleTest, libpng, Skia und Blend2D (vcpkg-Feature `tests`) |

Weil der Look nur Operationen des Core-Profils benutzt, läuft er auf beiden Backends von NewGUI:

- **Skia** ist der Standard und das, wogegen gemessen wurde. Nur Skia kann auch auf der Grafikkarte zeichnen und
  in linearem Licht mischen.
- **Blend2D** (`NGUI_BACKEND=blend2d`) zeichnet nur auf der CPU. `libmaclook/tests/blend2d/CrossBackendTest.cpp` vergleicht jede
  Zeichenmethode in jedem Zustand und den Fensterrahmen auf beiden Backends. Sie unterscheiden sich nur in der
  Glättung runder Kanten.

## 7. Wie die Architektur abgesichert ist

| Absicherung | Was sie prüft |
|---|---|
| Referenzvergleiche (`libmaclook/tests/*/*Test.cpp`, `libmaclook/tests/support/Reference.hpp`) | die Controls gegen die macOS-Bilder in `mac-reference/`, mit Toleranz |
| Bild-Snapshots (`libmaclook/tests/snapshots/`) | ganze Szenen im Fenster gegen eingecheckte Bilder, damit sich nichts unbemerkt ändert |
| `MacLookTest` | Identität, Registrierung, Laden als Plugin, und dass jede Methode zeichnet oder an den flachen Look abgibt |
| Fuzzing (`libmaclook/libmaclook/*.fuzz.cpp`, Korpora in `libmaclook/fuzz/`) | jede Zeichenmethode und der Fensterrahmen mit beliebigen Rechtecken und Zuständen, nachts mit Sanitizern |
| `CrossBackendTest` | gleiches Aussehen auf Skia und Blend2D |
| CI (`Build`) | Linux mit GCC und Clang, Windows mit MSVC, macOS mit Apple Clang, AddressSanitizer, reproduzierbarer Build, die Regeln aus `.editorconfig`, die Einbindung neben dem NewGUI einer Anwendung (`libmaclook/tests/embedding`) |

## 8. Erweitern

- **Neue Methoden in NewGUI:** NewGUI erweitert die Schnittstelle nur am Ende der Klasse, mit einer
  Standardimplementierung (Regel L8), und erhöht dabei die Schnittstellenversion. Der Look erbt die neue Methode
  daher zunächst mit NewGUIs Verhalten. Er überschreibt sie, sobald es macOS-Messungen dazu gibt. Ein Plugin muss
  zur Version passen (Regel L12).
- **Ein weiteres Control in macOS-Gestalt:** eine Methode, die heute an `fBase` abgibt, in `MacControlLook`
  selbst zeichnen. Dazu gehören ein Referenzbild aus `tools/mac-reference/`, ein Eintrag in der Maßtabelle und ein
  Referenzvergleich als Test.
- **Ein neues Design von Apple:** ein eigener Look in einem eigenen Repository, mit eigener Id. Erst dann lohnt der
  Blick, was alter und neuer Look teilen können.
