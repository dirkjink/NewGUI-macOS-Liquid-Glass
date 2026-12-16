// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The window frame of the macOS look with the state a window hands it: any
// window look, flags, content size, focus, title, pressed button and part
// under the mouse. The input is read as one state, then as points the frame
// is asked about.

#include <libmaclook/mac_look.hpp>

#include <libngui/gfx/canvas.hpp>
#include <libngui/gfx/extension/backend.hpp>
#include <libngui/gfx/point.hpp>
#include <libngui/gfx/rect.hpp>
#include <libngui/gfx/size.hpp>
#include <libngui/look/control_look.hpp>
#include <libngui/look/palette.hpp>
#include <libngui/look/window_decorator.hpp>
#include <libngui/text/text_system.hpp>
#include <libngui/window.hpp>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <span>
#include <string>

namespace {

using namespace ngui;
using Region = look::WindowDecorator::Region;

// Reads the input; past its end, every value is 0.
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

  // A length or coordinate in quarter points, -8192 to +8192
  float value() {
    const auto raw = static_cast<std::int16_t>((byte() << 8) | byte());
    return static_cast<float>(raw) / 4.0F;
  }

  Region any_region() { return static_cast<Region>(byte() % 13); }

  // Up to 64 bytes as they come: a title from anywhere, valid UTF-8 or not
  std::string title() {
    const std::size_t length = std::min<std::size_t>(byte() % 65, data_.size());
    // The input is unsigned bytes, a title is char.
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
    std::string title(reinterpret_cast<const char*>(data_.data()), length);
    data_ = data_.subspan(length);
    return title;
  }

 private:
  std::span<const std::uint8_t> data_;
};

bool inside(const gfx::Rect& inner, const gfx::Rect& outer) {
  return inner.x0 >= outer.x0 && inner.y0 >= outer.y0 && inner.x1 <= outer.x1 &&
         inner.y1 <= outer.y1;
}

bool is_empty(const gfx::Rect& rect) {
  return rect.x0 >= rect.x1 || rect.y0 >= rect.y1;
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
  // What is tested: The macOS look's window frame with an arbitrary
  //   window look, flags, content size (also negative or huge), focus,
  //   title bytes, pressed button and part under the mouse: its geometry,
  //   its drawing, and the parts at arbitrary points.
  // Success criteria: Nothing crashes or runs into undefined behavior
  //   (ASan, UBSan); the bounds hold the content; every button, the title
  //   bar and the areas that resize lie in the bounds; a point in the middle of
  //   a non-empty content is no part of the frame; a point the frame calls a
  //   button lies in that button.
  // Why it matters: The window hands the frame its size and title as they
  //   are - a window can be resized to nothing, a title comes from a file
  //   name or a document; a frame that drew outside its bounds or claimed
  //   the content would take the views' clicks.
  const std::span<const std::uint8_t> data(bytes, byte_count);
  static const auto look = maclook::create_mac_look();
  FuzzInput input(data);
  std::unique_ptr<look::WindowDecorator> frame =
      look->create_window_decorator(text::TextSystem::get_default());
  check(frame != nullptr);

  frame->set_window_look(static_cast<WindowLook>(input.byte() % 6));
  frame->set_flags(WindowFlags::from_raw(input.byte() & 0x3f));
  frame->set_content_size({input.value(), input.value()});
  frame->set_focus(input.byte() % 2 == 0);
  frame->set_title(input.title());
  frame->set_pressed(input.any_region(), input.byte() % 2 == 0);
  frame->set_hover(input.any_region());

  const gfx::Rect bounds = frame->bounds();
  const gfx::Size size = frame->content_size();
  check(inside({0, 0, size.w, size.h}, bounds));
  for (const Region button :
       {Region::close_button, Region::minimize_button, Region::zoom_button}) {
    const gfx::Rect rect = frame->button_rect(button);
    check(is_empty(rect) || inside(rect, bounds));
  }
  const gfx::Rect bar = frame->title_bar_rect();
  check(is_empty(bar) || inside(bar, bounds));
  for (const look::WindowDecorator::ResizeArea& area : frame->resize_areas()) {
    check(is_empty(area.rect) || inside(area.rect, bounds));
  }
  if (size.w > 8 && size.h > 8) {
    check(frame->region_at({size.w / 2, size.h / 2}) == Region::none);
  }

  gfx::Canvas canvas(bounds);
  const gfx::extension::Caps caps;
  look::DrawContext context{.canvas = canvas,
                            .caps = caps,
                            .palette = look::Palette::get_default(),
                            .text = text::TextSystem::get_default(),
                            .scale = 1};
  frame->draw(context);
  check(canvas.finish() != nullptr);

  while (!input.at_end()) {
    const gfx::Point where{input.value(), input.value()};
    const Region region = frame->region_at(where);
    if (region == Region::close_button || region == Region::minimize_button ||
        region == Region::zoom_button) {
      check(frame->button_rect(region).contains(where));
    }
  }
  return 0;
}
