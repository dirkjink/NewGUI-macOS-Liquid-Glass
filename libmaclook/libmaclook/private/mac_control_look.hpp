// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT
#pragma once

#include <libngui/gfx/rrect.hpp>
#include <libngui/look/control_look.hpp>
#include <libngui/look/window_decorator.hpp>

#include <memory>
#include <optional>

namespace maclook::details {

// The names of NewGUI's look interface, as the sources use them
using ngui::BorderStyle;
using ngui::HashMarkLocation;
using ngui::layout::Alignment;
using ngui::layout::Orientation;
using ngui::look::ArrowDirection;
using ngui::look::BackgroundType;
using ngui::look::Border;
using ngui::look::BorderFlags;
using ngui::look::ColorWellStyle;
using ngui::look::ControlLook;
using ngui::look::ControlStateFlags;
using ngui::look::DrawContext;
using ngui::look::FrameType;
using ngui::look::Insets;
using ngui::look::KnobStyle;
using ngui::look::ListKind;
using ngui::look::LookInfo;
using ngui::look::Material;
using ngui::look::OutlineRowLayout;
using ngui::look::Palette;
using ngui::look::TabBarLayout;
using ngui::text::TextSystem;
using ngui::widgets::Control;
namespace gfx = ngui::gfx;

/// The macOS look (create_mac_look()).
///
/// Every method it overrides with drawing or values of its own is in the
/// macOS style, measured as docs/mac-look-measurements.md records; the comments
/// after the groups below name the NewGUI specification section of each.
/// What it does not draw yet it hands to a base look, NewGUI's flat look
/// (base_): the methods that only call base_, and the parts draw_label() and
/// frame_insets() leave to it (all but the label colors of the default button
/// and the selected tab, and the frames of buttons and boxes). The drawing in
/// the macOS style replaces them one by one. The base look is const and
/// without state after construction, as the look itself (rule L4).
class MacControlLook final : public ControlLook {
 public:
  MacControlLook();

  [[nodiscard]] LookInfo info() const override;

  [[nodiscard]] Alignment default_label_alignment() const override;
  [[nodiscard]] float default_label_spacing(
      const TextSystem& text) const override;
  [[nodiscard]] float default_item_spacing(
      const TextSystem& text) const override;

  void draw_button_frame(DrawContext& context, gfx::Rect& rect,
                         const gfx::Color& base, const gfx::Color& background,
                         ControlStateFlags flags,
                         BorderFlags borders) const override;
  void draw_button_frame(DrawContext& context, gfx::Rect& rect, float radius,
                         const gfx::Color& base, const gfx::Color& background,
                         ControlStateFlags flags,
                         BorderFlags borders) const override;
  void draw_button_frame(DrawContext& context, gfx::Rect& rect,
                         float left_top_radius, float right_top_radius,
                         float left_bottom_radius, float right_bottom_radius,
                         const gfx::Color& base, const gfx::Color& background,
                         ControlStateFlags flags,
                         BorderFlags borders) const override;

  void draw_button_background(DrawContext& context, gfx::Rect& rect,
                              const gfx::Color& base, ControlStateFlags flags,
                              BorderFlags borders,
                              Orientation orientation) const override;
  void draw_button_background(DrawContext& context, gfx::Rect& rect,
                              float radius, const gfx::Color& base,
                              ControlStateFlags flags, BorderFlags borders,
                              Orientation orientation) const override;
  void draw_button_background(DrawContext& context, gfx::Rect& rect,
                              float left_top_radius, float right_top_radius,
                              float left_bottom_radius,
                              float right_bottom_radius, const gfx::Color& base,
                              ControlStateFlags flags, BorderFlags borders,
                              Orientation orientation) const override;

  void draw_menu_bar_background(DrawContext& context, gfx::Rect& rect,
                                const gfx::Color& base, ControlStateFlags flags,
                                BorderFlags borders) const override;

  void draw_menu_field_frame(DrawContext& context, gfx::Rect& rect,
                             const gfx::Color& base,
                             const gfx::Color& background,
                             ControlStateFlags flags,
                             BorderFlags borders) const override;
  void draw_menu_field_frame(DrawContext& context, gfx::Rect& rect,
                             float radius, const gfx::Color& base,
                             const gfx::Color& background,
                             ControlStateFlags flags,
                             BorderFlags borders) const override;
  void draw_menu_field_frame(DrawContext& context, gfx::Rect& rect,
                             float left_top_radius, float right_top_radius,
                             float left_bottom_radius,
                             float right_bottom_radius, const gfx::Color& base,
                             const gfx::Color& background,
                             ControlStateFlags flags,
                             BorderFlags borders) const override;

  void draw_menu_field_background(DrawContext& context, gfx::Rect& rect,
                                  const gfx::Color& base, bool popup_indicator,
                                  ControlStateFlags flags) const override;
  void draw_menu_field_background(DrawContext& context, gfx::Rect& rect,
                                  float radius, const gfx::Color& base,
                                  bool popup_indicator,
                                  ControlStateFlags flags) const override;
  void draw_menu_field_background(DrawContext& context, gfx::Rect& rect,
                                  float left_top_radius, float right_top_radius,
                                  float left_bottom_radius,
                                  float right_bottom_radius,
                                  const gfx::Color& base, bool popup_indicator,
                                  ControlStateFlags flags) const override;
  void draw_menu_field_background(DrawContext& context, gfx::Rect& rect,
                                  const gfx::Color& base,
                                  ControlStateFlags flags,
                                  BorderFlags borders) const override;

  void draw_menu_background(DrawContext& context, gfx::Rect& rect,
                            const gfx::Color& base, ControlStateFlags flags,
                            BorderFlags borders) const override;

  void draw_menu_item_background(DrawContext& context, gfx::Rect& rect,
                                 const gfx::Color& base,
                                 ControlStateFlags flags,
                                 BorderFlags borders) const override;

  void draw_status_bar(DrawContext& context, gfx::Rect& rect,
                       const gfx::Color& base, const gfx::Color& bar_color,
                       float progress_position) const override;

  void draw_check_box(DrawContext& context, gfx::Rect& rect,
                      const gfx::Color& base,
                      ControlStateFlags flags) const override;

  void draw_radio_button(DrawContext& context, gfx::Rect& rect,
                         const gfx::Color& base,
                         ControlStateFlags flags) const override;

  void draw_scroll_bar_background(DrawContext& context, gfx::Rect& rect1,
                                  gfx::Rect& rect2, const gfx::Color& base,
                                  ControlStateFlags flags,
                                  Orientation orientation) const override;
  void draw_scroll_bar_background(DrawContext& context, gfx::Rect& rect,
                                  const gfx::Color& base,
                                  ControlStateFlags flags,
                                  Orientation orientation) const override;

  void draw_scroll_view_frame(DrawContext& context, gfx::Rect& rect,
                              gfx::Rect vertical_scroll_bar_frame,
                              gfx::Rect horizontal_scroll_bar_frame,
                              const gfx::Color& base, BorderStyle border_style,
                              ControlStateFlags flags,
                              BorderFlags borders) const override;

  void draw_arrow_shape(DrawContext& context, gfx::Rect& rect,
                        const gfx::Color& base, ArrowDirection direction,
                        ControlStateFlags flags, float tint) const override;

  [[nodiscard]] gfx::Color slider_bar_color(
      const Palette& palette, const gfx::Color& base) const override;

  void draw_slider_bar(DrawContext& context, gfx::Rect rect,
                       const gfx::Color& base, gfx::Color left_fill_color,
                       gfx::Color right_fill_color, float slider_scale,
                       ControlStateFlags flags,
                       Orientation orientation) const override;
  void draw_slider_bar(DrawContext& context, gfx::Rect rect,
                       const gfx::Color& base, gfx::Color fill_color,
                       ControlStateFlags flags,
                       Orientation orientation) const override;

  void draw_slider_thumb(DrawContext& context, gfx::Rect& rect,
                         const gfx::Color& base, ControlStateFlags flags,
                         Orientation orientation) const override;

  void draw_slider_triangle(DrawContext& context, gfx::Rect& rect,
                            const gfx::Color& base, ControlStateFlags flags,
                            Orientation orientation) const override;
  void draw_slider_triangle(DrawContext& context, gfx::Rect& rect,
                            const gfx::Color& base, const gfx::Color& fill,
                            ControlStateFlags flags,
                            Orientation orientation) const override;

  void draw_slider_hash_marks(DrawContext& context, gfx::Rect& rect,
                              const gfx::Color& base, std::int32_t count,
                              HashMarkLocation location,
                              ControlStateFlags flags,
                              Orientation orientation) const override;

  void draw_active_tab(DrawContext& context, gfx::Rect& rect,
                       const gfx::Color& base, ControlStateFlags flags,
                       BorderFlags borders, Border side, std::int32_t index,
                       std::int32_t selected, std::int32_t first,
                       std::int32_t last) const override;
  void draw_inactive_tab(DrawContext& context, gfx::Rect& rect,
                         const gfx::Color& base, ControlStateFlags flags,
                         BorderFlags borders, Border side, std::int32_t index,
                         std::int32_t selected, std::int32_t first,
                         std::int32_t last) const override;

  void draw_splitter(DrawContext& context, gfx::Rect& rect,
                     const gfx::Color& base, Orientation orientation,
                     ControlStateFlags flags,
                     BorderFlags borders) const override;

  void draw_border(DrawContext& context, gfx::Rect& rect,
                   const gfx::Color& base, BorderStyle border_style,
                   ControlStateFlags flags, BorderFlags borders) const override;

  void draw_raised_border(DrawContext& context, gfx::Rect& rect,
                          const gfx::Color& base, ControlStateFlags flags,
                          BorderFlags borders) const override;

  void draw_group_frame(DrawContext& context, gfx::Rect& rect,
                        const gfx::Color& base,
                        BorderFlags borders) const override;

  void draw_text_control_border(DrawContext& context, gfx::Rect& rect,
                                const gfx::Color& base, ControlStateFlags flags,
                                BorderFlags borders) const override;

  // The non-virtual overload with an icon and without alignment
  using ControlLook::draw_label;
  void draw_label(DrawContext& context, std::string_view label, gfx::Rect rect,
                  const gfx::Color& base, ControlStateFlags flags,
                  const gfx::Color* text_color) const override;
  void draw_label(DrawContext& context, std::string_view label, gfx::Rect rect,
                  const gfx::Color& base, ControlStateFlags flags,
                  const Alignment& alignment,
                  const gfx::Color* text_color) const override;
  void draw_label(DrawContext& context, std::string_view label,
                  const gfx::Color& base, ControlStateFlags flags,
                  const gfx::Point& where,
                  const gfx::Color* text_color) const override;
  void draw_label(DrawContext& context, std::string_view label,
                  gfx::ImageHandle icon, gfx::Rect rect, const gfx::Color& base,
                  ControlStateFlags flags, const Alignment& alignment,
                  const gfx::Color* text_color) const override;

  [[nodiscard]] Insets frame_insets(const TextSystem& text,
                                    FrameType frame_type,
                                    ControlStateFlags flags) const override;
  [[nodiscard]] Insets background_insets(
      const TextSystem& text, BackgroundType background_type,
      ControlStateFlags flags) const override;

  void draw_button_with_pop_up_background(
      DrawContext& context, gfx::Rect& rect, const gfx::Color& base,
      ControlStateFlags flags, BorderFlags borders,
      Orientation orientation) const override;
  void draw_button_with_pop_up_background(
      DrawContext& context, gfx::Rect& rect, float radius,
      const gfx::Color& base, ControlStateFlags flags, BorderFlags borders,
      Orientation orientation) const override;
  void draw_button_with_pop_up_background(
      DrawContext& context, gfx::Rect& rect, float left_top_radius,
      float right_top_radius, float left_bottom_radius,
      float right_bottom_radius, const gfx::Color& base,
      ControlStateFlags flags, BorderFlags borders,
      Orientation orientation) const override;

  void draw_tab_frame(DrawContext& context, gfx::Rect& rect,
                      const gfx::Color& base, ControlStateFlags flags,
                      BorderFlags borders, BorderStyle border_style,
                      Border side) const override;

  void draw_scroll_bar_button(DrawContext& context, gfx::Rect rect,
                              const gfx::Color& base, const gfx::Color& text,
                              ControlStateFlags flags, ArrowDirection direction,
                              Orientation orientation,
                              bool down) const override;
  void draw_scroll_bar_thumb(DrawContext& context, gfx::Rect& rect,
                             const gfx::Color& base, ControlStateFlags flags,
                             Orientation orientation,
                             KnobStyle knob_style) const override;
  void draw_scroll_bar_border(DrawContext& context, gfx::Rect rect,
                              const gfx::Color& base, ControlStateFlags flags,
                              Orientation orientation) const override;
  [[nodiscard]] float scroll_bar_width(const TextSystem& text,
                                       Orientation orientation) const override;

  [[nodiscard]] ControlStateFlags flags(const Control& control) const override;

  [[nodiscard]] std::unique_ptr<ngui::look::WindowDecorator>
  create_window_decorator(const TextSystem& text) const override;
  // MacWindowDecorator: the title bar with the
  // three buttons (NewGUI specification 18.9).
  [[nodiscard]] std::optional<Palette> colors(
      bool dark, const std::optional<gfx::Color>& accent) const override;
  // mac_palette(): macOS's system colors (NewGUI
  // specification 18.10).
  [[nodiscard]] std::optional<gfx::Color> group_background(
      const Palette& palette) const override;
  // The surface of boxes and tab views (NewGUI
  // specification 18.11).
  [[nodiscard]] TabBarLayout tab_bar() const override;
  // The tabs centered on the content's surface
  // (NewGUI specification 18.12).
  [[nodiscard]] std::optional<float> control_height(
      ngui::look::ControlKind kind, const TextSystem& text) const override;
  [[nodiscard]] Insets text_control_insets(
      const TextSystem& text) const override;
  [[nodiscard]] bool has_scroll_bar_arrows() const override;
  void draw_tab_content_frame(DrawContext& context, gfx::Rect& rect,
                              const gfx::Color& base,
                              BorderFlags borders) const override;
  // macOS's heights, the text field's room, the
  // scroll bar without arrows and the tab view's
  // pages (NewGUI specification 18.13).
  [[nodiscard]] std::optional<gfx::Size> slider_thumb_size(
      const TextSystem& text, Orientation orientation) const override;
  [[nodiscard]] gfx::Size switch_size(const TextSystem& text) const override;
  void draw_switch(DrawContext& context, gfx::Rect& rect,
                   const gfx::Color& base,
                   ControlStateFlags flags) const override;
  [[nodiscard]] bool has_stepper() const override;
  void draw_stepper_button(DrawContext& context, gfx::Rect& rect,
                           const gfx::Color& base, ControlStateFlags flags,
                           ArrowDirection direction) const override;
  // The switch, the stepper and macOS's sizes of
  // boxes and the slider's thumb (NewGUI
  // specification 18.14).
  [[nodiscard]] bool scroll_bars_overlay() const override;
  void draw_overlay_scroll_bar(DrawContext& context, gfx::Rect bar,
                               gfx::Rect thumb, const gfx::Color& base,
                               ControlStateFlags flags, Orientation orientation,
                               float opacity) const override;
  // Scroll bars over the content (NewGUI
  // specification 18.15).
  [[nodiscard]] float menu_corner_radius() const override;
  // Rounded menus (NewGUI specification 18.16).
  [[nodiscard]] bool list_rows_by_look() const override;
  void draw_list_row(DrawContext& context, gfx::Rect row,
                     const gfx::Color& base, ControlStateFlags flags,
                     ListKind kind) const override;
  void draw_list_row_background(DrawContext& context, gfx::Rect row,
                                const gfx::Color& base,
                                ControlStateFlags flags) const override;
  [[nodiscard]] gfx::Color list_row_text_color(
      const Palette& palette, ControlStateFlags flags) const override;
  void draw_disclosure(DrawContext& context, gfx::Rect rect,
                       const gfx::Color& base, bool expanded,
                       ControlStateFlags flags) const override;
  // The rows of lists and the latches of outline
  // lists (NewGUI specification 18.17).
  [[nodiscard]] float list_row_height(float height) const override;
  [[nodiscard]] float list_row_text_inset(const TextSystem& text,
                                          ListKind kind) const override;
  [[nodiscard]] float column_title_height(float height) const override;
  void draw_column_title_background(DrawContext& context, gfx::Rect rect,
                                    const gfx::Color& base,
                                    ControlStateFlags flags) const override;
  void draw_column_title_separator(DrawContext& context, gfx::Rect rect,
                                   const gfx::Color& line,
                                   const gfx::Color& light,
                                   Orientation orientation) const override;
  [[nodiscard]] gfx::Rect sort_indicator_frame(gfx::Rect title) const override;
  void draw_sort_indicator(DrawContext& context, gfx::Rect rect,
                           const gfx::Color& base, bool ascending,
                           bool primary) const override;
  [[nodiscard]] bool bold_sorted_column_title() const override;
  // The rows' height and text, the titles of
  // column lists (NewGUI specification 18.17,
  // interface version 14).
  [[nodiscard]] bool column_row_dividers() const override;
  // No lines between the rows of a column list, as
  // macOS's tables (interface version 17).
  [[nodiscard]] std::optional<gfx::Color> text_selection_background(
      const Palette& palette, ControlStateFlags flags) const override;
  [[nodiscard]] bool highlights_menu_field_label() const override;
  // macOS's light blue under selected text, and a
  // popup button's label as it is while the menu is
  // open (NewGUI specification 18.18, interface
  // version 18).
  [[nodiscard]] std::optional<gfx::Color> list_background(
      const Palette& palette, ListKind kind) const override;
  [[nodiscard]] gfx::Color list_item_text_color(const Palette& palette,
                                                ControlStateFlags flags,
                                                ListKind kind) const override;
  void draw_list_latch(DrawContext& context, gfx::Rect rect,
                       const gfx::Color& base, bool expanded,
                       ControlStateFlags flags, ListKind kind) const override;
  // A list marked as a sidebar as macOS's source
  // list (NewGUI specification 18.17, interface
  // version 19).
  [[nodiscard]] OutlineRowLayout outline_row(const TextSystem& text,
                                             gfx::Rect row, std::int32_t level,
                                             ListKind kind) const override;
  // The chevron and the levels of an outline list
  // where macOS has them (NewGUI specification
  // 18.17, interface version 20).
  [[nodiscard]] gfx::Size color_well_size(const TextSystem& text,
                                          ColorWellStyle style) const override;
  void draw_color_well(DrawContext& context, gfx::Rect rect,
                       const gfx::Color& base, const gfx::Color& color,
                       ColorWellStyle style,
                       ControlStateFlags flags) const override;
  // macOS's color well in its three styles (NewGUI
  // specification 18.19, interface version 21).
  [[nodiscard]] std::optional<gfx::Color> material_tint(
      Material material, const Palette& palette) const override;
  // macOS's material behind menus and its tint
  // (NewGUI specification 18.20, interface
  // version 22).
  [[nodiscard]] Insets mark_focus_insets(const TextSystem& text) const override;
  // Room around the box of a check box or radio
  // button for the focus ring outside it (NewGUI
  // specification 18.14, interface version 23).
  [[nodiscard]] Insets menu_shadow_insets() const override;
  void draw_menu_shadow(DrawContext& context, gfx::Rect menu) const override;
  // The shadow around an open menu (NewGUI
  // specification 18.16).
  [[nodiscard]] Insets menu_item_margins(const TextSystem& text) const override;
  void draw_menu_item_mark(DrawContext& context, const gfx::Rect& margin,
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
