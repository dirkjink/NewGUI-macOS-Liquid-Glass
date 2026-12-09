// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The drawing methods of the macOS look with what a view hands them: any
// rectangle, state, border sides, orientation and label. The input is read
// as a sequence of calls: a byte chooses the method (its high bit the dark
// palette), the bytes after it its arguments (FuzzInput), until the input is
// used up.

#include <libmaclook/mac_look.hpp>

#include <libngui/ControlLook.hpp>
#include <libngui/InterfaceDefs.hpp>
#include <libngui/Material.hpp>
#include <libngui/Palette.hpp>
#include <libngui/TextSystem.hpp>
#include <libngui/gfx/Backend.hpp>
#include <libngui/gfx/Canvas.hpp>
#include <libngui/gfx/Color.hpp>
#include <libngui/gfx/DisplayList.hpp>
#include <libngui/gfx/Rect.hpp>
#include <libngui/gfx/Size.hpp>
#include <libngui/test/LookCalls.hpp>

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
    return {.x0 = coordinate(),
            .y0 = coordinate(),
            .x1 = coordinate(),
            .y1 = coordinate()};
  }

  gfx::Color color() {
    return {.r = unit(), .g = unit(), .b = unit(), .a = unit()};
  }

  BOrientation orientation() {
    return byte() % 2 == 0 ? BOrientation::Horizontal : BOrientation::Vertical;
  }

  // Up to 32 bytes as they come: labels are UTF-8 from anywhere, valid
  // or not.
  std::string_view label() {
    const std::size_t length = std::min<std::size_t>(byte() % 33, data_.size());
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
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 256, .y1 = 256});
  const gfx::Caps caps;
  static const Palette light = maclook::mac_palette(false);
  static const Palette dark = maclook::mac_palette(true);
  DrawContext light_context{.canvas = canvas,
                            .caps = caps,
                            .palette = light,
                            .text = TextSystem::Default(),
                            .scale = 1};
  DrawContext dark_context{.canvas = canvas,
                           .caps = caps,
                           .palette = dark,
                           .text = TextSystem::Default(),
                           .scale = 1};

  while (!input.at_end()) {
    const std::uint8_t method = input.byte();
    DrawContext& context = (method & 0x80) != 0 ? dark_context : light_context;
    gfx::Rect rect = input.rect();
    const gfx::Color base = input.color();
    const auto flags = ControlStateFlags::FromRaw(input.bits());
    const auto borders =
        BorderFlags::FromRaw(static_cast<std::uint8_t>(input.byte() & 0x0f));
    const BOrientation orientation = input.orientation();
    switch ((method & 0x7f) % 49) {
      case 0:
        look->DrawButtonFrame(context, rect, base, base, flags, borders);
        check(is_finite(rect));
        break;
      case 1:
        look->DrawButtonBackground(context, rect, input.coordinate(), base,
                                   flags, borders, orientation);
        break;
      case 2:
        look->DrawMenuFieldFrame(context, rect, base, base, flags, borders);
        check(is_finite(rect));
        break;
      case 3:
        look->DrawMenuFieldBackground(context, rect, base,
                                      input.byte() % 2 == 0, flags);
        break;
      case 4:
        look->DrawCheckBox(context, rect, base, flags);
        break;
      case 5:
        look->DrawRadioButton(context, rect, base, flags);
        break;
      case 6:
        look->DrawScrollBarThumb(context, rect, base, flags, orientation,
                                 static_cast<KnobStyle>(input.byte() % 3));
        break;
      case 7:
        look->DrawSliderBar(context, rect, base, input.color(), input.color(),
                            input.unit(), flags, orientation);
        break;
      case 8:
        look->DrawSliderThumb(context, rect, base, flags, orientation);
        break;
      case 9:
        look->DrawActiveTab(context, rect, base, flags, borders,
                            static_cast<Border>(1U << (input.byte() % 4)));
        break;
      case 10:
        look->DrawTextControlBorder(context, rect, base, flags, borders);
        check(is_finite(rect));
        break;
      case 11:
        look->DrawStatusBar(context, rect, base, input.color(),
                            input.coordinate());
        break;
      case 12:
        look->DrawLabel(context, input.label(), rect, base, flags);
        break;
      case 13:
        look->DrawSwitch(context, rect, base, flags);
        break;
      case 14:
        look->DrawStepperButton(context, rect, base, flags,
                                static_cast<ArrowDirection>(input.byte() % 8));
        break;
      case 15:
        // opacities from -0.5 to 1.5: NewGUI gives 0 to 1
        look->DrawOverlayScrollBar(
            context, rect, input.rect(), base, flags, orientation,
            (static_cast<float>(input.byte()) / 127.5F) - 0.5F);
        break;
      case 16:
        look->DrawMenuBackground(context, rect, base, flags, borders);
        check(is_finite(rect));
        break;
      case 17:
        look->DrawMenuItemBackground(context, rect, base, flags, borders);
        break;
      case 18:
        look->DrawMenuShadow(context, rect);
        break;
      case 19:
        look->DrawMenuBarBackground(context, rect, base, flags, borders);
        check(is_finite(rect));
        break;
      case 20:
        look->DrawTabContentFrame(context, rect, base, borders);
        check(is_finite(rect));
        break;
      case 21:
        look->DrawGroupFrame(context, rect, base, borders);
        check(is_finite(rect));
        break;
      case 22:
        look->DrawButtonWithPopUpBackground(context, rect, base, flags,
                                            borders);
        break;
      case 23: {
        gfx::Rect second = input.rect();
        look->DrawScrollBarBackground(context, rect, second, base, flags,
                                      orientation);
        look->DrawScrollBarBorder(context, rect, base, flags, orientation);
        break;
      }
      case 24:
        look->DrawRaisedBorder(context, rect, base, flags, borders);
        check(is_finite(rect));
        break;
      case 25:
        look->DrawSliderTriangle(context, rect, base, input.color(), flags,
                                 orientation);
        break;
      case 26: {
        const Insets shadow = look->MenuShadowInsets();
        check(std::isfinite(shadow.left) && shadow.left >= 0 &&
              std::isfinite(shadow.top) && shadow.top >= 0 &&
              std::isfinite(shadow.right) && shadow.right >= 0 &&
              std::isfinite(shadow.bottom) && shadow.bottom >= 0);
        (void)look->ControlHeight(static_cast<ControlKind>(input.byte() % 6),
                                  context.text);
        (void)look->SliderThumbSize(context.text, orientation);
        (void)look->SwitchSize(context.text);
        (void)look->TextControlInsets(context.text);
        (void)look->GroupBackground(context.palette);
        (void)look->TabBar();
        (void)look->MenuCornerRadius();
        break;
      }
      case 27:
        look->DrawListRow(context, rect, base, flags,
                          static_cast<ListKind>(input.byte() % 5));
        break;
      case 28:
        look->DrawDisclosure(context, rect, base, input.byte() % 2 == 0, flags);
        break;
      case 29:
        look->DrawListRowBackground(context, rect, base, flags);
        (void)look->ListRowTextColor(context.palette, flags);
        (void)look->ListRowsByLook();
        break;
      case 30:
        look->DrawColumnTitleBackground(context, rect, base, flags);
        check(std::isfinite(look->ColumnTitleHeight(input.coordinate())));
        break;
      case 31:
        look->DrawColumnTitleSeparator(context, rect, base, base, orientation);
        break;
      case 32: {
        const gfx::Rect indicator = look->SortIndicatorFrame(rect);
        check(indicator.IsEmpty() || is_finite(indicator));
        look->DrawSortIndicator(context, indicator, base, input.byte() % 2 == 0,
                                input.byte() % 2 == 0);
        look->DrawSortIndicator(context, rect, base, true, true);
        break;
      }
      case 33:
        check(std::isfinite(look->ListRowHeight(input.coordinate())));
        check(std::isfinite(look->ListRowTextInset(
            context.text, static_cast<ListKind>(input.byte() % 5))));
        (void)look->BoldSortedColumnTitle();
        (void)look->ColumnRowDividers();
        {
          const OutlineRowLayout row = look->OutlineRow(
              context.text, rect, static_cast<std::int32_t>(input.byte()) - 8,
              static_cast<ListKind>(input.byte() % 5));
          check(!is_finite(rect) ||
                (is_finite(row.latch) && std::isfinite(row.contentLeft)));
        }
        break;
      case 35: {
        const Insets margins = look->MenuItemMargins(context.text);
        for (const float margin :
             {margins.left, margins.top, margins.right, margins.bottom}) {
          check(std::isfinite(margin) && margin >= 0);
        }
        look->DrawMenuItemMark(context, rect, base, flags);
        if (const std::optional<gfx::Color> selection =
                look->TextSelectionBackground(context.palette, flags)) {
          check(std::isfinite(selection->r) && std::isfinite(selection->g) &&
                std::isfinite(selection->b) && std::isfinite(selection->a));
        }
        (void)look->HighlightsMenuFieldLabel();
        break;
      }
      case 36: {
        const auto kind = static_cast<ListKind>(input.byte() % 5);
        if (const std::optional<gfx::Color> background =
                look->ListBackground(context.palette, kind)) {
          check(std::isfinite(background->r) && std::isfinite(background->g) &&
                std::isfinite(background->b) && std::isfinite(background->a));
        }
        const gfx::Color text =
            look->ListItemTextColor(context.palette, flags, kind);
        check(std::isfinite(text.r) && std::isfinite(text.g) &&
              std::isfinite(text.b) && std::isfinite(text.a));
        look->DrawListLatch(context, rect, base, input.byte() % 2 == 0, flags,
                            kind);
        break;
      }
      case 37: {
        const auto style = static_cast<ColorWellStyle>(input.byte() % 3);
        const gfx::Size size = look->ColorWellSize(context.text, style);
        check(std::isfinite(size.w) && std::isfinite(size.h) && size.w > 0 &&
              size.h > 0);
        look->DrawColorWell(context, rect, base, input.color(), style, flags);
        break;
      }
      case 38: {
        // a menu over a material (NewGUI specification 18.20)
        const std::optional<gfx::Color> tint =
            look->MaterialTint(Material::Menu, context.palette);
        check(!tint.has_value() || tint->IsValid());
        DrawContext glass{.canvas = context.canvas,
                          .caps = context.caps,
                          .palette = context.palette,
                          .text = context.text,
                          .scale = context.scale,
                          .font = nullptr,
                          .materials = true};
        look->DrawMenuShadow(glass, rect);
        look->DrawMenuBackground(glass, rect, base, flags, borders);
        check(is_finite(rect));
        break;
      }
      case 39: {
        // any count the application may set (BSlider::SetHashMarkCount()):
        // at most as many dots as fit a dot's width apart along the bar,
        // on each side (docs/assessment, finding 1)
        gfx::Canvas marks({.x0 = -1024, .y0 = -1024, .x1 = 1024, .y1 = 1024});
        DrawContext mark_context{.canvas = marks,
                                 .caps = context.caps,
                                 .palette = context.palette,
                                 .text = context.text,
                                 .scale = 1};
        const auto count = static_cast<std::int32_t>(input.bits());
        look->DrawSliderHashMarks(
            mark_context, rect, base, count,
            static_cast<BHashMarkLocation>(input.byte() % 4), flags,
            orientation);
        const float length = orientation == BOrientation::Horizontal
                                 ? rect.x1 - rect.x0
                                 : rect.y1 - rect.y0;
        const gfx::DisplayListRef list = marks.Finish();
        check(list != nullptr);
        check(static_cast<float>(list->OpCount()) <=
              2 * (std::max(length, 0.0F) / 2 + 2));
        break;
      }
      case 40:
        look->DrawSplitter(context, rect, base, orientation, flags, borders);
        break;
      case 41:
        look->DrawBorder(context, rect, base,
                         static_cast<BBorderStyle>(input.byte() % 3), flags,
                         borders);
        check(is_finite(rect));
        break;
      case 42:
        look->DrawScrollViewFrame(
            context, rect, input.rect(), input.rect(), base,
            static_cast<BBorderStyle>(input.byte() % 3), flags, borders);
        check(is_finite(rect));
        break;
      case 43: {
        const auto side = static_cast<Border>(1U << (input.byte() % 4));
        const auto index = static_cast<std::int32_t>(input.byte() % 4);
        look->DrawInactiveTab(context, rect, base, flags, borders, side, index,
                              -1, 0,
                              static_cast<std::int32_t>(input.byte() % 4));
        break;
      }
      case 44:
        look->DrawTabFrame(context, rect, base, flags, borders,
                           static_cast<BBorderStyle>(input.byte() % 3),
                           static_cast<Border>(1U << (input.byte() % 4)));
        break;
      case 45:
        look->DrawArrowShape(context, rect, base,
                             static_cast<ArrowDirection>(input.byte() % 8),
                             flags, static_cast<float>(input.byte()) / 127.5F);
        break;
      case 46: {
        const Insets room = look->MarkFocusInsets(context.text);
        check(std::isfinite(room.left) && std::isfinite(room.top) &&
              std::isfinite(room.right) && std::isfinite(room.bottom) &&
              room.left >= 0 && room.top >= 0 && room.right >= 0 &&
              room.bottom >= 0);
        break;
      }
      case 47: {
        // every drawing method NewGUI's test kit lists, so that a
        // method NewGUI adds is fuzzed without a case of its own
        static const std::vector<test::LookCall> calls = [] {
          std::vector<test::LookCall> all = test::EveryLookCall(*look);
          for (test::LookCall& call : test::EveryAddedLookCall(*look)) {
            all.push_back(std::move(call));
          }
          return all;
        }();
        calls[input.byte() % calls.size()].draw(context, rect, flags);
        break;
      }
      default:
        (void)look->FrameInsets(
            context.text, static_cast<FrameType>(input.byte() % 5), flags);
        (void)look->BackgroundInsets(
            context.text, static_cast<BackgroundType>(input.byte() % 8), flags);
        (void)look->ScrollBarWidth(context.text, orientation);
        break;
    }
  }

  check(canvas.Finish() != nullptr);
  return 0;
}
