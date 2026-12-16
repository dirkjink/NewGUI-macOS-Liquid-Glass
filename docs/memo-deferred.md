# Memo: deferred topics

As of: 2026-12-06. Two topics are deliberately deferred. This memo records what is known about them, which paths
exist and what has to be decided before starting. Both require changes in NewGUI first; the look follows.

| Topic | Platform | Observed? | Effort (estimate) | To decide |
| --- | --- | --- | --- | --- |
| 1. Shadow clipped on Windows | Windows | no, inferred from SDL's source code | medium: Win32 in NewGUI, a test on Windows | where and how to test on Windows |
| 2. Glass sidebar | macOS | yes: macOS's sidebar is translucent, ours is opaque | large: canvas, material, look | whether the canvas gets a replacing blend mode |

## 1. Shadows of windows and menus on Windows

### Findings

NewGUI's windows with their own frame (`WindowFrames::look`) and the menu pop-ups are transparent windows: the look
draws shadows and rounded corners into them. So that clicks on the shadow go to whatever lies beneath, NewGUI tells
the platform where the window takes the mouse (`WindowFrameLayout::input`, specification 18.16). On Windows,
`apply_input_shape()` (`libngui/libngui/platform/sdl3/sdl_platform.cpp`) implements this with `SDL_SetWindowShape()`:

- **Windows:** SDL turns this into `SetWindowRgn()` (`SDL_windowsshape.c`). But a window region clips not only the
  mouse but also what is drawn. **The shadow is probably clipped.** On macOS it was the same cause (SDL's renderer
  masked the window); fixed with NewGUI #304 and the native path in `CocoaInputShape.mm` (`ignoresMouseEvents`,
  switched depending on the mouse position).
- **Linux (done, NewGUI #347):** The assumption that the shadow stays intact on X11 was wrong. SDL does set only the
  input shape there, but its renderer still masks the image with the shape when presenting it
  (`SDL_RenderApplyWindowShape()`), and likewise on Wayland. On GNOME, the frame's shadow was clipped to a rectangle
  a few pixels outside (2026-12-06, via XWayland). Since NewGUI #347, NewGUI sets the input shape natively on
  Wayland and X11 (`LinuxInputShape.cpp`), without `SDL_SetWindowShape()`.

Nothing has been observed on Windows: there is no desktop test on Windows. The look itself draws the same
everywhere (Skia). Because SDL's renderer masks on Windows as well, the shadow there is very likely clipped, even
without `SetWindowRgn()`.

### Paths

A simple correction of the note in `docs/mac-look-measurements.md`: `WM_NCHITTEST` with `HTTRANSPARENT` over the
shadow is not enough on its own. With it, Windows passes the click on only to windows of **the same thread**, not to
other programs beneath the shadow. In addition, SDL's hit test (`SDL_SetWindowHitTest`, through which NewGUI already
reports dragging and resizing) has no value for "pass-through".

| Path | How | Shadow | Click on the shadow | Remark |
| --- | --- | --- | --- | --- |
| A | No `SDL_SetWindowShape()` on Windows; subclass the window procedure (`SetWindowSubclass`), `WM_NCHITTEST` outside the click area `HTTRANSPARENT` | stays | goes to own windows beneath; over other programs the window takes it | small, a first step |
| B | as on macOS: switch the window to pass-through depending on the mouse position (`WS_EX_TRANSPARENT`, effective on Windows only together with `WS_EX_LAYERED`), track the mouse position with a timer or a mouse hook | stays, if `WS_EX_LAYERED` works together with SDL's transparency (DWM, `DwmEnableBlurBehindWindow`) | goes everywhere to whatever lies beneath | complete; whether `WS_EX_LAYERED` changes the rendering has to be tried out |
| C | change nothing, turn off shadows on Windows (`menu_shadow_insets()` and frame shadow only where the platform can do it) | none | – | fallback if A and B fail |

**Recommendation:** A first (fixes what is visible), B afterwards, once A has proven itself. Both belong in NewGUI
(`libngui/libngui/platform/sdl3/`, a `WinInputShape.cpp` next to `CocoaInputShape.mm`), with specification 18.16
and an entry in the ADR on rounded corners and shadows (ADR-114).

### Testing

- The CI already builds Windows (MSVC 2022); unit tests cannot check the rendering.
- What is needed is a pass on a real Windows desktop: window and menu with shadow, click on the shadow over the own
  window and over another program, resizing at the edges. **Open: where?** So far there is only a Mac (Copilot).
  Possible options would be a Windows computer with Copilot as on the Mac (a separate prompt following the pattern
  of `.github/prompts/desktop-test-macos.prompt.md`) or a VM.
- Check X11 (Linux desktop) at the same time.

## 2. Glass sidebar

### Findings

macOS 26 draws the sidebar (Source List, `NSOutlineView` in style `.sourceList`) in glass: whatever lies behind the
window shines through, blurred. The look draws a list that the application marks as a sidebar
(`widgets::ListView::set_sidebar(true)`) opaque in the measured color (#E4E4E4 / #3A3A3A, `docs/mac-look-measurements.md`,
Source List). In macOS 26 the sidebar also floats as a rounded glass surface set slightly off the window edge;
shape and spacing are not measured.

### What already exists

The menus already have the material (ADR-128, specification 18.20):

- `PlatformWindow::set_materials(areas)` places macOS's `NSGlassEffectView` behind arbitrary areas of a transparent
  window. Main windows with NewGUI's frame are already transparent (`spec.transparent = fDecorator != nullptr`).
- `look::ControlLook::material_tint(material, palette)` and `look::DrawContext::materials` tell the look to tint instead of
  filling opaquely.

### What is missing

1. **Holes in the window:** A menu is a window of its own that fills nothing opaquely. A sidebar, by contrast, lies
   **inside** a window whose parent views have already painted their background opaquely. For the glass to shine
   through, the pixels under the sidebar must become transparent again. The canvas core profile knows exactly one
   blend mode, SrcOver (specification 4.3); `Caps::blend_modes` is planned but not implemented (Blend2D does not
   report it). What is needed is a replacing fill (Skia: `SkBlendMode::kSrc` or `kClear`), for example
   `Canvas::clear_rect()`/`clear_rrect()` or a blend mode on the `Paint`.
2. **Sidebar material:** `look::Material::sidebar` next to `look::Material::menu`; choose macOS's view for it (glass or
   `NSVisualEffectMaterialSidebar`) in the desktop comparison, as for the menus.
3. **Tracking areas:** The window collects the areas of its sidebars (in window coordinates, with radius) and
   reports them anew on every change of position and size (`set_materials()`), also when showing and hiding them.
4. **Look:** the sidebar's `list_background()` tints with `materials` instead of filling opaquely; the selection
   stays opaque. Measure the shape of the floating sidebar.

### Risks

- The canvas blend mode touches the core profile and all backends (Skia, Blend2D, SVG export, dump), as well as the
  rules for partial updates (only changed areas are rasterized again) and snapshots.
- Text over transparent pixels: Skia anti-aliases it there only in grayscale, not per subpixel; it may look a bit
  softer.
- Only macOS has materials; elsewhere the sidebar stays opaque (as before).

### To decide

- Should the canvas get a replacing blend mode (an ADR: as part of the core profile or as a capability through
  `Caps::blend_modes`)? Everything else depends on this.
- Does this apply only to sidebars or generally to areas that a view marks as material (later toolbars,
  inspectors)? General would be cleaner, but is more work.

### Order, once it starts

1. ADR and specification for the blend mode, implementation in the backends (NewGUI).
2. `look::Material::sidebar`, collecting areas in the window, `set_materials()` for main windows (NewGUI, raise the
   interface version).
3. Look: tint of the sidebar.
4. Desktop comparison on the Mac (views as for the menus), then measure the tint.

## References

- `docs/mac-look-measurements.md`: "Still open, other platforms" (Windows) and "Source List" (sidebar).
- NewGUI: ADR-114 (rounded corners and shadows), ADR-128 (materials behind menus), specification 18.16, 18.17,
  18.20, 4.3 (color and blending).
- NewGUI #304 (click area on macOS native), #319/#320 (`CocoaInputShape`), #323 to #325 (menu material).
