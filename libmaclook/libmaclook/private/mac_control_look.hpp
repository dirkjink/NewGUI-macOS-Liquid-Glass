// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT
#pragma once

#include <libngui/ControlLook.hpp>
#include <libngui/WindowDecorator.hpp>
#include <libngui/gfx/RRect.hpp>

#include <memory>
#include <optional>

namespace maclook::details {

// The names of NewGUI's look interface, as the sources use them
using ngui::ArrowDirection;
using ngui::BackgroundType;
using ngui::BAlignment;
using ngui::BBorderStyle;
using ngui::BControl;
using ngui::BHashMarkLocation;
using ngui::Border;
using ngui::BorderFlags;
using ngui::BOrientation;
using ngui::ColorWellStyle;
using ngui::ControlLook;
using ngui::ControlStateFlags;
using ngui::DrawContext;
using ngui::FrameType;
using ngui::Insets;
using ngui::KnobStyle;
using ngui::ListKind;
using ngui::LookInfo;
using ngui::Material;
using ngui::OutlineRowLayout;
using ngui::Palette;
using ngui::TabBarLayout;
using ngui::TextSystem;
namespace gfx = ngui::gfx;

/// The macOS look (create_mac_look()).
///
/// Every method it overrides with drawing or values of its own is in the
/// macOS style, measured as docs/mac-look-measurements.md records; the comments
/// after the groups below name the NewGUI specification section of each.
/// What it does not draw yet it hands to a base look, NewGUI's flat look
/// (base_): the methods that only call base_, and the parts DrawLabel() and
/// FrameInsets() leave to it (all but the label colors of the default button
/// and the selected tab, and the frames of buttons and boxes). The drawing in
/// the macOS style replaces them one by one. The base look is const and
/// without state after construction, as the look itself (rule L4).
class MacControlLook final : public ControlLook {
 public:
  MacControlLook();

  [[nodiscard]] LookInfo Info() const override;

  [[nodiscard]] BAlignment DefaultLabelAlignment() const override;
  [[nodiscard]] float DefaultLabelSpacing(
      const TextSystem& text) const override;
  [[nodiscard]] float DefaultItemSpacing(const TextSystem& text) const override;

  void DrawButtonFrame(DrawContext& context, gfx::Rect& rect,
                       const gfx::Color& base, const gfx::Color& background,
                       ControlStateFlags flags,
                       BorderFlags borders) const override;
  void DrawButtonFrame(DrawContext& context, gfx::Rect& rect, float radius,
                       const gfx::Color& base, const gfx::Color& background,
                       ControlStateFlags flags,
                       BorderFlags borders) const override;
  void DrawButtonFrame(DrawContext& context, gfx::Rect& rect,
                       float left_top_radius, float right_top_radius,
                       float left_bottom_radius, float right_bottom_radius,
                       const gfx::Color& base, const gfx::Color& background,
                       ControlStateFlags flags,
                       BorderFlags borders) const override;

  void DrawButtonBackground(DrawContext& context, gfx::Rect& rect,
                            const gfx::Color& base, ControlStateFlags flags,
                            BorderFlags borders,
                            BOrientation orientation) const override;
  void DrawButtonBackground(DrawContext& context, gfx::Rect& rect, float radius,
                            const gfx::Color& base, ControlStateFlags flags,
                            BorderFlags borders,
                            BOrientation orientation) const override;
  void DrawButtonBackground(DrawContext& context, gfx::Rect& rect,
                            float left_top_radius, float right_top_radius,
                            float left_bottom_radius, float right_bottom_radius,
                            const gfx::Color& base, ControlStateFlags flags,
                            BorderFlags borders,
                            BOrientation orientation) const override;

  void DrawMenuBarBackground(DrawContext& context, gfx::Rect& rect,
                             const gfx::Color& base, ControlStateFlags flags,
                             BorderFlags borders) const override;

  void DrawMenuFieldFrame(DrawContext& context, gfx::Rect& rect,
                          const gfx::Color& base, const gfx::Color& background,
                          ControlStateFlags flags,
                          BorderFlags borders) const override;
  void DrawMenuFieldFrame(DrawContext& context, gfx::Rect& rect, float radius,
                          const gfx::Color& base, const gfx::Color& background,
                          ControlStateFlags flags,
                          BorderFlags borders) const override;
  void DrawMenuFieldFrame(DrawContext& context, gfx::Rect& rect,
                          float left_top_radius, float right_top_radius,
                          float left_bottom_radius, float right_bottom_radius,
                          const gfx::Color& base, const gfx::Color& background,
                          ControlStateFlags flags,
                          BorderFlags borders) const override;

  void DrawMenuFieldBackground(DrawContext& context, gfx::Rect& rect,
                               const gfx::Color& base, bool popup_indicator,
                               ControlStateFlags flags) const override;
  void DrawMenuFieldBackground(DrawContext& context, gfx::Rect& rect,
                               float radius, const gfx::Color& base,
                               bool popup_indicator,
                               ControlStateFlags flags) const override;
  void DrawMenuFieldBackground(DrawContext& context, gfx::Rect& rect,
                               float left_top_radius, float right_top_radius,
                               float left_bottom_radius,
                               float right_bottom_radius,
                               const gfx::Color& base, bool popup_indicator,
                               ControlStateFlags flags) const override;
  void DrawMenuFieldBackground(DrawContext& context, gfx::Rect& rect,
                               const gfx::Color& base, ControlStateFlags flags,
                               BorderFlags borders) const override;

  void DrawMenuBackground(DrawContext& context, gfx::Rect& rect,
                          const gfx::Color& base, ControlStateFlags flags,
                          BorderFlags borders) const override;

  void DrawMenuItemBackground(DrawContext& context, gfx::Rect& rect,
                              const gfx::Color& base, ControlStateFlags flags,
                              BorderFlags borders) const override;

  void DrawStatusBar(DrawContext& context, gfx::Rect& rect,
                     const gfx::Color& base, const gfx::Color& bar_color,
                     float progress_position) const override;

  void DrawCheckBox(DrawContext& context, gfx::Rect& rect,
                    const gfx::Color& base,
                    ControlStateFlags flags) const override;

  void DrawRadioButton(DrawContext& context, gfx::Rect& rect,
                       const gfx::Color& base,
                       ControlStateFlags flags) const override;

  void DrawScrollBarBackground(DrawContext& context, gfx::Rect& rect1,
                               gfx::Rect& rect2, const gfx::Color& base,
                               ControlStateFlags flags,
                               BOrientation orientation) const override;
  void DrawScrollBarBackground(DrawContext& context, gfx::Rect& rect,
                               const gfx::Color& base, ControlStateFlags flags,
                               BOrientation orientation) const override;

  void DrawScrollViewFrame(DrawContext& context, gfx::Rect& rect,
                           gfx::Rect vertical_scroll_bar_frame,
                           gfx::Rect horizontal_scroll_bar_frame,
                           const gfx::Color& base, BBorderStyle border_style,
                           ControlStateFlags flags,
                           BorderFlags borders) const override;

  void DrawArrowShape(DrawContext& context, gfx::Rect& rect,
                      const gfx::Color& base, ArrowDirection direction,
                      ControlStateFlags flags, float tint) const override;

  [[nodiscard]] gfx::Color SliderBarColor(
      const Palette& palette, const gfx::Color& base) const override;

  void DrawSliderBar(DrawContext& context, gfx::Rect rect,
                     const gfx::Color& base, gfx::Color left_fill_color,
                     gfx::Color right_fill_color, float slider_scale,
                     ControlStateFlags flags,
                     BOrientation orientation) const override;
  void DrawSliderBar(DrawContext& context, gfx::Rect rect,
                     const gfx::Color& base, gfx::Color fill_color,
                     ControlStateFlags flags,
                     BOrientation orientation) const override;

  void DrawSliderThumb(DrawContext& context, gfx::Rect& rect,
                       const gfx::Color& base, ControlStateFlags flags,
                       BOrientation orientation) const override;

  void DrawSliderTriangle(DrawContext& context, gfx::Rect& rect,
                          const gfx::Color& base, ControlStateFlags flags,
                          BOrientation orientation) const override;
  void DrawSliderTriangle(DrawContext& context, gfx::Rect& rect,
                          const gfx::Color& base, const gfx::Color& fill,
                          ControlStateFlags flags,
                          BOrientation orientation) const override;

  void DrawSliderHashMarks(DrawContext& context, gfx::Rect& rect,
                           const gfx::Color& base, std::int32_t count,
                           BHashMarkLocation location, ControlStateFlags flags,
                           BOrientation orientation) const override;

  void DrawActiveTab(DrawContext& context, gfx::Rect& rect,
                     const gfx::Color& base, ControlStateFlags flags,
                     BorderFlags borders, Border side, std::int32_t index,
                     std::int32_t selected, std::int32_t first,
                     std::int32_t last) const override;
  void DrawInactiveTab(DrawContext& context, gfx::Rect& rect,
                       const gfx::Color& base, ControlStateFlags flags,
                       BorderFlags borders, Border side, std::int32_t index,
                       std::int32_t selected, std::int32_t first,
                       std::int32_t last) const override;

  void DrawSplitter(DrawContext& context, gfx::Rect& rect,
                    const gfx::Color& base, BOrientation orientation,
                    ControlStateFlags flags,
                    BorderFlags borders) const override;

  void DrawBorder(DrawContext& context, gfx::Rect& rect, const gfx::Color& base,
                  BBorderStyle border_style, ControlStateFlags flags,
                  BorderFlags borders) const override;

  void DrawRaisedBorder(DrawContext& context, gfx::Rect& rect,
                        const gfx::Color& base, ControlStateFlags flags,
                        BorderFlags borders) const override;

  void DrawGroupFrame(DrawContext& context, gfx::Rect& rect,
                      const gfx::Color& base,
                      BorderFlags borders) const override;

  void DrawTextControlBorder(DrawContext& context, gfx::Rect& rect,
                             const gfx::Color& base, ControlStateFlags flags,
                             BorderFlags borders) const override;

  // The non-virtual overload with an icon and without alignment
  using ControlLook::DrawLabel;
  void DrawLabel(DrawContext& context, std::string_view label, gfx::Rect rect,
                 const gfx::Color& base, ControlStateFlags flags,
                 const gfx::Color* text_color) const override;
  void DrawLabel(DrawContext& context, std::string_view label, gfx::Rect rect,
                 const gfx::Color& base, ControlStateFlags flags,
                 const BAlignment& alignment,
                 const gfx::Color* text_color) const override;
  void DrawLabel(DrawContext& context, std::string_view label,
                 const gfx::Color& base, ControlStateFlags flags,
                 const gfx::Point& where,
                 const gfx::Color* text_color) const override;
  void DrawLabel(DrawContext& context, std::string_view label,
                 gfx::ImageHandle icon, gfx::Rect rect, const gfx::Color& base,
                 ControlStateFlags flags, const BAlignment& alignment,
                 const gfx::Color* text_color) const override;

  [[nodiscard]] Insets FrameInsets(const TextSystem& text, FrameType frame_type,
                                   ControlStateFlags flags) const override;
  [[nodiscard]] Insets BackgroundInsets(const TextSystem& text,
                                        BackgroundType background_type,
                                        ControlStateFlags flags) const override;

  void DrawButtonWithPopUpBackground(DrawContext& context, gfx::Rect& rect,
                                     const gfx::Color& base,
                                     ControlStateFlags flags,
                                     BorderFlags borders,
                                     BOrientation orientation) const override;
  void DrawButtonWithPopUpBackground(DrawContext& context, gfx::Rect& rect,
                                     float radius, const gfx::Color& base,
                                     ControlStateFlags flags,
                                     BorderFlags borders,
                                     BOrientation orientation) const override;
  void DrawButtonWithPopUpBackground(
      DrawContext& context, gfx::Rect& rect, float left_top_radius,
      float right_top_radius, float left_bottom_radius,
      float right_bottom_radius, const gfx::Color& base,
      ControlStateFlags flags, BorderFlags borders,
      BOrientation orientation) const override;

  void DrawTabFrame(DrawContext& context, gfx::Rect& rect,
                    const gfx::Color& base, ControlStateFlags flags,
                    BorderFlags borders, BBorderStyle border_style,
                    Border side) const override;

  void DrawScrollBarButton(DrawContext& context, gfx::Rect rect,
                           const gfx::Color& base, const gfx::Color& text,
                           ControlStateFlags flags, ArrowDirection direction,
                           BOrientation orientation, bool down) const override;
  void DrawScrollBarThumb(DrawContext& context, gfx::Rect& rect,
                          const gfx::Color& base, ControlStateFlags flags,
                          BOrientation orientation,
                          KnobStyle knob_style) const override;
  void DrawScrollBarBorder(DrawContext& context, gfx::Rect rect,
                           const gfx::Color& base, ControlStateFlags flags,
                           BOrientation orientation) const override;
  [[nodiscard]] float ScrollBarWidth(const TextSystem& text,
                                     BOrientation orientation) const override;

  [[nodiscard]] ControlStateFlags Flags(const BControl& control) const override;

  [[nodiscard]] std::unique_ptr<ngui::WindowDecorator> CreateWindowDecorator(
      const TextSystem& text) const override;
  // MacWindowDecorator: the title bar with the
  // three buttons (NewGUI specification 18.9).
  [[nodiscard]] std::optional<Palette> Colors(
      bool dark, const std::optional<gfx::Color>& accent) const override;
  // mac_palette(): macOS's system colors (NewGUI
  // specification 18.10).
  [[nodiscard]] std::optional<gfx::Color> GroupBackground(
      const Palette& palette) const override;
  // The surface of boxes and tab views (NewGUI
  // specification 18.11).
  [[nodiscard]] TabBarLayout TabBar() const override;
  // The tabs centered on the content's surface
  // (NewGUI specification 18.12).
  [[nodiscard]] std::optional<float> ControlHeight(
      ngui::ControlKind kind, const TextSystem& text) const override;
  [[nodiscard]] Insets TextControlInsets(const TextSystem& text) const override;
  [[nodiscard]] bool HasScrollBarArrows() const override;
  void DrawTabContentFrame(DrawContext& context, gfx::Rect& rect,
                           const gfx::Color& base,
                           BorderFlags borders) const override;
  // macOS's heights, the text field's room, the
  // scroll bar without arrows and the tab view's
  // pages (NewGUI specification 18.13).
  [[nodiscard]] std::optional<gfx::Size> SliderThumbSize(
      const TextSystem& text, BOrientation orientation) const override;
  [[nodiscard]] gfx::Size SwitchSize(const TextSystem& text) const override;
  void DrawSwitch(DrawContext& context, gfx::Rect& rect, const gfx::Color& base,
                  ControlStateFlags flags) const override;
  [[nodiscard]] bool HasStepper() const override;
  void DrawStepperButton(DrawContext& context, gfx::Rect& rect,
                         const gfx::Color& base, ControlStateFlags flags,
                         ArrowDirection direction) const override;
  // The switch, the stepper and macOS's sizes of
  // boxes and the slider's thumb (NewGUI
  // specification 18.14).
  [[nodiscard]] bool ScrollBarsOverlay() const override;
  void DrawOverlayScrollBar(DrawContext& context, gfx::Rect bar,
                            gfx::Rect thumb, const gfx::Color& base,
                            ControlStateFlags flags, BOrientation orientation,
                            float opacity) const override;
  // Scroll bars over the content (NewGUI
  // specification 18.15).
  [[nodiscard]] float MenuCornerRadius() const override;
  // Rounded menus (NewGUI specification 18.16).
  [[nodiscard]] bool ListRowsByLook() const override;
  void DrawListRow(DrawContext& context, gfx::Rect row, const gfx::Color& base,
                   ControlStateFlags flags, ListKind kind) const override;
  void DrawListRowBackground(DrawContext& context, gfx::Rect row,
                             const gfx::Color& base,
                             ControlStateFlags flags) const override;
  [[nodiscard]] gfx::Color ListRowTextColor(
      const Palette& palette, ControlStateFlags flags) const override;
  void DrawDisclosure(DrawContext& context, gfx::Rect rect,
                      const gfx::Color& base, bool expanded,
                      ControlStateFlags flags) const override;
  // The rows of lists and the latches of outline
  // lists (NewGUI specification 18.17).
  [[nodiscard]] float ListRowHeight(float height) const override;
  [[nodiscard]] float ListRowTextInset(const TextSystem& text,
                                       ListKind kind) const override;
  [[nodiscard]] float ColumnTitleHeight(float height) const override;
  void DrawColumnTitleBackground(DrawContext& context, gfx::Rect rect,
                                 const gfx::Color& base,
                                 ControlStateFlags flags) const override;
  void DrawColumnTitleSeparator(DrawContext& context, gfx::Rect rect,
                                const gfx::Color& line, const gfx::Color& light,
                                BOrientation orientation) const override;
  [[nodiscard]] gfx::Rect SortIndicatorFrame(gfx::Rect title) const override;
  void DrawSortIndicator(DrawContext& context, gfx::Rect rect,
                         const gfx::Color& base, bool ascending,
                         bool primary) const override;
  [[nodiscard]] bool BoldSortedColumnTitle() const override;
  // The rows' height and text, the titles of
  // column lists (NewGUI specification 18.17,
  // interface version 14).
  [[nodiscard]] bool ColumnRowDividers() const override;
  // No lines between the rows of a column list, as
  // macOS's tables (interface version 17).
  [[nodiscard]] std::optional<gfx::Color> TextSelectionBackground(
      const Palette& palette, ControlStateFlags flags) const override;
  [[nodiscard]] bool HighlightsMenuFieldLabel() const override;
  // macOS's light blue under selected text, and a
  // popup button's label as it is while the menu is
  // open (NewGUI specification 18.18, interface
  // version 18).
  [[nodiscard]] std::optional<gfx::Color> ListBackground(
      const Palette& palette, ListKind kind) const override;
  [[nodiscard]] gfx::Color ListItemTextColor(const Palette& palette,
                                             ControlStateFlags flags,
                                             ListKind kind) const override;
  void DrawListLatch(DrawContext& context, gfx::Rect rect,
                     const gfx::Color& base, bool expanded,
                     ControlStateFlags flags, ListKind kind) const override;
  // A list marked as a sidebar as macOS's source
  // list (NewGUI specification 18.17, interface
  // version 19).
  [[nodiscard]] OutlineRowLayout OutlineRow(const TextSystem& text,
                                            gfx::Rect row, std::int32_t level,
                                            ListKind kind) const override;
  // The chevron and the levels of an outline list
  // where macOS has them (NewGUI specification
  // 18.17, interface version 20).
  [[nodiscard]] gfx::Size ColorWellSize(const TextSystem& text,
                                        ColorWellStyle style) const override;
  void DrawColorWell(DrawContext& context, gfx::Rect rect,
                     const gfx::Color& base, const gfx::Color& color,
                     ColorWellStyle style,
                     ControlStateFlags flags) const override;
  // macOS's color well in its three styles (NewGUI
  // specification 18.19, interface version 21).
  [[nodiscard]] std::optional<gfx::Color> MaterialTint(
      Material material, const Palette& palette) const override;
  // macOS's material behind menus and its tint
  // (NewGUI specification 18.20, interface
  // version 22).
  [[nodiscard]] Insets MarkFocusInsets(const TextSystem& text) const override;
  // Room around the box of a check box or radio
  // button for the focus ring outside it (NewGUI
  // specification 18.14, interface version 23).
  [[nodiscard]] Insets MenuShadowInsets() const override;
  void DrawMenuShadow(DrawContext& context, gfx::Rect menu) const override;
  // The shadow around an open menu (NewGUI
  // specification 18.16).
  [[nodiscard]] Insets MenuItemMargins(const TextSystem& text) const override;
  void DrawMenuItemMark(DrawContext& context, const gfx::Rect& margin,
                        const gfx::Color& color,
                        ControlStateFlags flags) const override;
  // The items' margins and check mark (NewGUI
  // specification 18.16, interface version 15).

 private:
  static void draw_button_frame(DrawContext& context, gfx::Rect& rect,
                                const gfx::Radii& radii,
                                ControlStateFlags flags, BorderFlags borders);
  void draw_button_background(DrawContext& context, gfx::Rect& rect,
                              const gfx::Radii& radii, ControlStateFlags flags,
                              BorderFlags borders) const;
  static void draw_menu_field_background(DrawContext& context, gfx::Rect& rect,
                                         const gfx::Radii& radii,
                                         bool popup_indicator,
                                         ControlStateFlags flags);
  static void draw_lines(DrawContext& context, gfx::Rect& rect,
                         BorderFlags borders);
  void draw_pull_down_background(DrawContext& context, gfx::Rect& rect,
                                 const gfx::Radii& radii,
                                 ControlStateFlags flags,
                                 BorderFlags borders) const;
  [[nodiscard]] static float button_frame_inset(const TextSystem& text);
  static gfx::Rect draw_mark_box(DrawContext& context, const gfx::Rect& rect,
                                 float radius_per16, ControlStateFlags flags);

  std::shared_ptr<const ControlLook> base_;
  // The flat look, which draws what is not yet
  // drawn in the macOS style.
};

}  // namespace maclook::details
