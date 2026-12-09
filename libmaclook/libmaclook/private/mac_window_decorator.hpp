// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT
#pragma once

#include <libngui/WindowDecorator.hpp>
#include <libngui/gfx/RRect.hpp>

#include <vector>

namespace maclook::details {

/// The window frame of the macOS look (NewGUI specification 18.9): a title
/// bar of 32 pt over the whole width with the close, minimize and zoom
/// buttons at its left and the title after them, a 1-pt outline around the
/// window, rounded at every corner. Measured on
/// mac-reference/window-plain-*.2x.png and the screenshots
/// (docs/mac-look-measurements.md, section 4).
///
/// Windows without a title bar (bordered, modal) get only the outline,
/// windows without border nothing. The buttons show their symbols while the
/// mouse is over one of them; in an inactive window they are gray until
/// then. A button the window's flags take away stays gray and takes no
/// click. The window resizes at every edge and corner (ResizeAreas()), at its
/// right bottom corner over the whole rounding (ResizeRect()). A window
/// narrower than its buttons keeps a title bar wide enough for them, beyond
/// its right edge, as Haiku's tab does.
class MacWindowDecorator final : public ngui::WindowDecorator {
 public:
  explicit MacWindowDecorator(const ngui::TextSystem& text);

  [[nodiscard]] ngui::gfx::Rect Bounds() const override;
  [[nodiscard]] std::vector<ngui::gfx::Rect> Footprint() const override;
  [[nodiscard]] Region RegionAt(ngui::gfx::Point where) const override;
  [[nodiscard]] ngui::gfx::Rect ButtonRect(Region button) const override;
  [[nodiscard]] ngui::gfx::Rect TitleBarRect() const override;
  [[nodiscard]] ngui::gfx::Rect ResizeRect() const override;
  [[nodiscard]] std::vector<ResizeArea> ResizeAreas() const override;
  // The other edges and corners, as macOS's
  // windows resize there (NewGUI specification
  // 18.9, interface version 16).
  [[nodiscard]] ngui::gfx::RRect ContentShape() const override;
  // The content's bottom corners, rounded inside the
  // outline (NewGUI specification 18.16).

  void Draw(ngui::DrawContext& context) override;

 protected:
  void StateChanged(Change change) override;

 private:
  [[nodiscard]] ngui::gfx::Rect frame_bounds() const;
  // The visible frame, without the shadow.
  [[nodiscard]] ngui::gfx::Rect body_frame() const;
  // The frame below the title bar: on the right no
  // wider than the content and its outline, where a
  // narrow window's title bar reaches beyond it.
  void draw_shadow(ngui::DrawContext& context) const;
  [[nodiscard]] bool has_title_bar() const;
  [[nodiscard]] bool has_border() const;
  [[nodiscard]] float bar_width() const;
  // The title bar's width inside the outline: the
  // content's, at least room for the buttons.
  [[nodiscard]] bool is_enabled(Region button) const;
  [[nodiscard]] static ngui::gfx::Rect button_circle(Region button);
  void draw_button(ngui::DrawContext& context, Region button) const;
  void draw_title(ngui::DrawContext& context) const;
};

}  // namespace maclook::details
