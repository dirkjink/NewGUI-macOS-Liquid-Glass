// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The drawing methods of the macOS look with what a view hands them: any
// rectangle, state, border sides, orientation and label. The input is read
// as a sequence of calls: a byte chooses the method (its high bit the dark
// palette), the bytes after it its arguments (FuzzInput), until the input is
// used up.

#include <libmaclook/mac_look.hpp>

#include <libngui/gfx/canvas.hpp>
#include <libngui/gfx/color.hpp>
#include <libngui/gfx/display_list.hpp>
#include <libngui/gfx/extension/backend.hpp>
#include <libngui/gfx/rect.hpp>
#include <libngui/gfx/size.hpp>
#include <libngui/interface_defs.hpp>
#include <libngui/look/control_look.hpp>
#include <libngui/look/material.hpp>
#include <libngui/look/palette.hpp>
#include <libngui/test/look_calls.hpp>
#include <libngui/text/text_system.hpp>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <optional>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace {

using namespace ngui;

// Reads the arguments from the input; past its end, every value is 0.
class FuzzInput {
 public:
  explicit FuzzInput(std::span<const std::uint8_t> data) : data_(data) {}

  [[nodiscard]] bool at_end() const { return data_.empty(); }

  std::uint8_t byte() {
    if (data_.empty()) {
      return 0;
    }
    const std::uint8_t byte = data_.front();
    data_ = data_.subspan(1);
    return byte;
  }

  std::uint32_t bits() {
    std::uint32_t bits = 0;
    for (int i = 0; i < 4; i++) {
      bits = (bits << 8) | byte();
    }
    return bits;
  }

  // 0 to 1, in steps of 1/255.
  float unit() { return static_cast<float>(byte()) / 255.0F; }

  // A coordinate in quarter points, -4096 to +4096: views have any size,
  // also an empty or inverted one.
  float coordinate() {
    const auto raw = static_cast<std::int16_t>((byte() << 8) | byte());
    return static_cast<float>(raw) / 8.0F;
  }

  gfx::Rect rect() {
    return {coordinate(), coordinate(), coordinate(), coordinate()};
  }

  gfx::Color color() { return {unit(), unit(), unit(), unit()}; }

  layout::Orientation orientation() {
    return byte() % 2 == 0 ? layout::Orientation::horizontal
                           : layout::Orientation::vertical;
  }

  // Up to 32 bytes as they come: labels are UTF-8 from anywhere, valid
  // or not.
  std::string_view label() {
    const std::size_t length = std::min<std::size_t>(byte() % 33, data_.size());
    // The input is unsigned bytes, a label is char.
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    const std::string_view label(reinterpret_cast<const char*>(data_.data()),
                                 length);
    data_ = data_.subspan(length);
    return label;
  }

 private:
  std::span<const std::uint8_t> data_;
};

bool is_finite(const gfx::Rect& rect) {
  return std::isfinite(rect.x0) && std::isfinite(rect.y0) &&
         std::isfinite(rect.x1) && std::isfinite(rect.y1);
}

// Ends the run when an invariant of the code under test breaks: an abort is
// a finding for libFuzzer and a failed test in the regression run.
void check(bool holds) {
  if (!holds) {
    std::abort();
  }
}

// Calls the look's method number \a method with arguments from \a input and
// checks what it leaves.
void call_method(const look::ControlLook& look, std::uint8_t method,
                 FuzzInput& input, look::DrawContext& context) {
  gfx::Rect rect = input.rect();
  const gfx::Color base = input.color();
  const auto flags = look::ControlStateFlags::from_raw(input.bits());
  const auto borders = look::BorderFlags::from_raw(
      static_cast<std::uint8_t>(input.byte() & 0x0f));
  const layout::Orientation orientation = input.orientation();
  switch (method % 49) {
    case 0:
      look.draw_button_frame(context, rect, base, base, flags, borders);
      check(is_finite(rect));
      break;
    case 1:
      look.draw_button_background(context, rect, input.coordinate(), base,
                                  flags, borders, orientation);
      break;
    case 2:
      look.draw_menu_field_frame(context, rect, base, base, flags, borders);
      check(is_finite(rect));
      break;
    case 3:
      look.draw_menu_field_background(context, rect, base,
                                      input.byte() % 2 == 0, flags);
      break;
    case 4:
      look.draw_check_box(context, rect, base, flags);
      break;
    case 5:
      look.draw_radio_button(context, rect, base, flags);
      break;
    case 6:
      look.draw_scroll_bar_thumb(
          context, rect, base, flags, orientation,
          static_cast<look::KnobStyle>(input.byte() % 3));
      break;
    case 7:
      look.draw_slider_bar(context, rect, base, input.color(), input.color(),
                           input.unit(), flags, orientation);
      break;
    case 8:
      look.draw_slider_thumb(context, rect, base, flags, orientation);
      break;
    case 9:
      look.draw_active_tab(context, rect, base, flags, borders,
                           static_cast<look::Border>(1U << (input.byte() % 4)));
      break;
    case 10:
      look.draw_text_control_border(context, rect, base, flags, borders);
      check(is_finite(rect));
      break;
    case 11:
      look.draw_status_bar(context, rect, base, input.color(),
                           input.coordinate());
      break;
    case 12:
      look.draw_label(context, input.label(), rect, base, flags);
      break;
    case 13:
      look.draw_switch(context, rect, base, flags);
      break;
    case 14:
      look.draw_stepper_button(
          context, rect, base, flags,
          static_cast<look::ArrowDirection>(input.byte() % 8));
      break;
    case 15:
      // opacities from -0.5 to 1.5: NewGUI gives 0 to 1
      look.draw_overlay_scroll_bar(
          context, rect, input.rect(), base, flags, orientation,
          (static_cast<float>(input.byte()) / 127.5F) - 0.5F);
      break;
    case 16:
      look.draw_menu_background(context, rect, base, flags, borders);
      check(is_finite(rect));
      break;
    case 17:
      look.draw_menu_item_background(context, rect, base, flags, borders);
      break;
    case 18:
      look.draw_menu_shadow(context, rect);
      break;
    case 19:
      look.draw_menu_bar_background(context, rect, base, flags, borders);
      check(is_finite(rect));
      break;
    case 20:
      look.draw_tab_content_frame(context, rect, base, borders);
      check(is_finite(rect));
      break;
    case 21:
      look.draw_group_frame(context, rect, base, borders);
      check(is_finite(rect));
      break;
    case 22:
      look.draw_button_with_pop_up_background(context, rect, base, flags,
                                              borders);
      break;
    case 23: {
      gfx::Rect second = input.rect();
      look.draw_scroll_bar_background(context, rect, second, base, flags,
                                      orientation);
      look.draw_scroll_bar_border(context, rect, base, flags, orientation);
      break;
    }
    case 24:
      look.draw_raised_border(context, rect, base, flags, borders);
      check(is_finite(rect));
      break;
    case 25:
      look.draw_slider_triangle(context, rect, base, input.color(), flags,
                                orientation);
      break;
    case 26: {
      const look::Insets shadow = look.menu_shadow_insets();
      check(std::isfinite(shadow.left) && shadow.left >= 0 &&
            std::isfinite(shadow.top) && shadow.top >= 0 &&
            std::isfinite(shadow.right) && shadow.right >= 0 &&
            std::isfinite(shadow.bottom) && shadow.bottom >= 0);
      (void)look.control_height(
          static_cast<look::ControlKind>(input.byte() % 6), context.text);
      (void)look.slider_thumb_size(context.text, orientation);
      (void)look.switch_size(context.text);
      (void)look.text_control_insets(context.text);
      (void)look.group_background(context.palette);
      (void)look.tab_bar();
      (void)look.menu_corner_radius();
      break;
    }
    case 27:
      look.draw_list_row(context, rect, base, flags,
                         static_cast<look::ListKind>(input.byte() % 5));
      break;
    case 28:
      look.draw_disclosure(context, rect, base, input.byte() % 2 == 0, flags);
      break;
    case 29:
      look.draw_list_row_background(context, rect, base, flags);
      (void)look.list_row_text_color(context.palette, flags);
      (void)look.list_rows_by_look();
      break;
    case 30:
      look.draw_column_title_background(context, rect, base, flags);
      check(std::isfinite(look.column_title_height(input.coordinate())));
      break;
    case 31:
      look.draw_column_title_separator(context, rect, base, base, orientation);
      break;
    case 32: {
      const gfx::Rect indicator = look.sort_indicator_frame(rect);
      check(indicator.is_empty() || is_finite(indicator));
      look.draw_sort_indicator(context, indicator, base, input.byte() % 2 == 0,
                               input.byte() % 2 == 0);
      look.draw_sort_indicator(context, rect, base, true, true);
      break;
    }
    case 33:
      check(std::isfinite(look.list_row_height(input.coordinate())));
      check(std::isfinite(look.list_row_text_inset(
          context.text, static_cast<look::ListKind>(input.byte() % 5))));
      (void)look.bold_sorted_column_title();
      (void)look.column_row_dividers();
      {
        const look::OutlineRowLayout row = look.outline_row(
            context.text, rect, static_cast<std::int32_t>(input.byte()) - 8,
            static_cast<look::ListKind>(input.byte() % 5));
        check(!is_finite(rect) ||
              (is_finite(row.latch) && std::isfinite(row.content_left)));
      }
      break;
    case 35: {
      const look::Insets margins = look.menu_item_margins(context.text);
      for (const float margin :
           {margins.left, margins.top, margins.right, margins.bottom}) {
        check(std::isfinite(margin) && margin >= 0);
      }
      look.draw_menu_item_mark(context, rect, base, flags);
      if (const std::optional<gfx::Color> selection =
              look.text_selection_background(context.palette, flags)) {
        check(std::isfinite(selection->r) && std::isfinite(selection->g) &&
              std::isfinite(selection->b) && std::isfinite(selection->a));
      }
      (void)look.highlights_menu_field_label();
      break;
    }
    case 36: {
      const auto kind = static_cast<look::ListKind>(input.byte() % 5);
      if (const std::optional<gfx::Color> background =
              look.list_background(context.palette, kind)) {
        check(std::isfinite(background->r) && std::isfinite(background->g) &&
              std::isfinite(background->b) && std::isfinite(background->a));
      }
      const gfx::Color text =
          look.list_item_text_color(context.palette, flags, kind);
      check(std::isfinite(text.r) && std::isfinite(text.g) &&
            std::isfinite(text.b) && std::isfinite(text.a));
      look.draw_list_latch(context, rect, base, input.byte() % 2 == 0, flags,
                           kind);
      break;
    }
    case 37: {
      const auto style = static_cast<look::ColorWellStyle>(input.byte() % 3);
      const gfx::Size size = look.color_well_size(context.text, style);
      check(std::isfinite(size.w) && std::isfinite(size.h) && size.w > 0 &&
            size.h > 0);
      look.draw_color_well(context, rect, base, input.color(), style, flags);
      break;
    }
    case 38: {
      // a menu over a material (NewGUI specification 18.20)
      const std::optional<gfx::Color> tint =
          look.material_tint(look::Material::menu, context.palette);
      check(!tint.has_value() || tint->is_valid());
      look::DrawContext glass{.canvas = context.canvas,
                              .caps = context.caps,
                              .palette = context.palette,
                              .text = context.text,
                              .scale = context.scale,
                              .font = nullptr,
                              .materials = true};
      look.draw_menu_shadow(glass, rect);
      look.draw_menu_background(glass, rect, base, flags, borders);
      check(is_finite(rect));
      break;
    }
    case 39: {
      // any count the application may set
      // (widgets::Slider::set_hash_mark_count()): at most as many dots as fit a
      // dot's width apart along the bar, on each side (docs/assessment, finding
      // 1)
      gfx::Canvas marks({-1024, -1024, 1024, 1024});
      look::DrawContext mark_context{.canvas = marks,
                                     .caps = context.caps,
                                     .palette = context.palette,
                                     .text = context.text,
                                     .scale = 1};
      const auto count = static_cast<std::int32_t>(input.bits());
      look.draw_slider_hash_marks(
          mark_context, rect, base, count,
          static_cast<HashMarkLocation>(input.byte() % 4), flags, orientation);
      const float length = orientation == layout::Orientation::horizontal
                               ? rect.x1 - rect.x0
                               : rect.y1 - rect.y0;
      const gfx::DisplayListRef list = marks.finish();
      check(list != nullptr);
      check(static_cast<float>(list->op_count()) <=
            2 * (std::max(length, 0.0F) / 2 + 2));
      break;
    }
    case 40:
      look.draw_splitter(context, rect, base, orientation, flags, borders);
      break;
    case 41:
      look.draw_border(context, rect, base,
                       static_cast<BorderStyle>(input.byte() % 3), flags,
                       borders);
      check(is_finite(rect));
      break;
    case 42:
      look.draw_scroll_view_frame(
          context, rect, input.rect(), input.rect(), base,
          static_cast<BorderStyle>(input.byte() % 3), flags, borders);
      check(is_finite(rect));
      break;
    case 43: {
      const auto side = static_cast<look::Border>(1U << (input.byte() % 4));
      const auto index = static_cast<std::int32_t>(input.byte() % 4);
      look.draw_inactive_tab(context, rect, base, flags, borders, side, index,
                             -1, 0,
                             static_cast<std::int32_t>(input.byte() % 4));
      break;
    }
    case 44:
      look.draw_tab_frame(context, rect, base, flags, borders,
                          static_cast<BorderStyle>(input.byte() % 3),
                          static_cast<look::Border>(1U << (input.byte() % 4)));
      break;
    case 45:
      look.draw_arrow_shape(context, rect, base,
                            static_cast<look::ArrowDirection>(input.byte() % 8),
                            flags, static_cast<float>(input.byte()) / 127.5F);
      break;
    case 46: {
      const look::Insets room = look.mark_focus_insets(context.text);
      check(std::isfinite(room.left) && std::isfinite(room.top) &&
            std::isfinite(room.right) && std::isfinite(room.bottom) &&
            room.left >= 0 && room.top >= 0 && room.right >= 0 &&
            room.bottom >= 0);
      break;
    }
    case 47: {
      // every drawing method NewGUI's test kit lists, so that a
      // method NewGUI adds is fuzzed without a case of its own
      static const std::vector<test::LookCall> calls = [&look] {
        std::vector<test::LookCall> all = test::every_look_call(look);
        for (test::LookCall& call : test::every_added_look_call(look)) {
          all.push_back(std::move(call));
        }
        return all;
      }();
      calls[input.byte() % calls.size()].draw(context, rect, flags);
      break;
    }
    default:
      (void)look.frame_insets(
          context.text, static_cast<look::FrameType>(input.byte() % 5), flags);
      (void)look.background_insets(
          context.text, static_cast<look::BackgroundType>(input.byte() % 8),
          flags);
      (void)look.scroll_bar_width(context.text, orientation);
      break;
  }
}

}  // namespace

// libFuzzer's entry point; the name is fixed by libFuzzer.
// NOLINTNEXTLINE(readability-identifier-naming)
extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t* bytes,
                                      std::size_t byte_count) {
  // What is tested: The drawing methods of the macOS look (frames,
  //   backgrounds, check boxes, radio buttons, scroll bars beside and over
  //   the content, sliders, tabs and their content, switches, steppers,
  //   menus with their rows, check marks and shadow, the rows of lists and
  //   the latches of outline lists and the layout of their rows, of every
  //   kind of list including the sidebars with their background, color
  //   wells in their three styles, the group's and menu bar's
  //   backgrounds, labels) and its metrics and sizes, in any order, light
  //   and dark, with arbitrary rectangles, states, border sides, colors,
  //   orientations, opacities and labels.
  // Success criteria: No call crashes or runs into undefined behavior
  //   (ASan, UBSan); every rectangle a frame or background method leaves is
  //   finite, as is an outline row's layout of a finite row, the menu's
  //   shadow insets and item margins are finite and not
  //   negative, and the canvas finishes into a display list.
  // Why it matters: Views hand the look their bounds and state as they are,
  //   also empty, inverted or huge ones, and labels in any bytes; the look
  //   draws in every window of an application, so one bad rectangle must
  //   not take the application down.
  const std::span<const std::uint8_t> data(bytes, byte_count);
  static const auto look = maclook::create_mac_look();

  FuzzInput input(data);
  gfx::Canvas canvas({0, 0, 256, 256});
  const gfx::extension::Caps caps;
  static const look::Palette light = maclook::mac_palette(false);
  static const look::Palette dark = maclook::mac_palette(true);
  look::DrawContext light_context{.canvas = canvas,
                                  .caps = caps,
                                  .palette = light,
                                  .text = text::TextSystem::get_default(),
                                  .scale = 1};
  look::DrawContext dark_context{.canvas = canvas,
                                 .caps = caps,
                                 .palette = dark,
                                 .text = text::TextSystem::get_default(),
                                 .scale = 1};

  while (!input.at_end()) {
    const std::uint8_t method = input.byte();
    look::DrawContext& context =
        (method & 0x80) != 0 ? dark_context : light_context;
    call_method(*look, static_cast<std::uint8_t>(method & 0x7f), input,
                context);
  }

  check(canvas.finish() != nullptr);
  return 0;
}
