// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT
#pragma once

// The reference images of macOS (mac-reference/, docs/mac-look-measurements.md)
// for the tests of the controls: reading one, finding the control in it, and
// comparing a rendering with it.

#include <libngui/error.hpp>
#include <libngui/gfx/color.hpp>
#include <libngui/test/image.hpp>

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <expected>
#include <functional>
#include <string>

namespace maclook_test {

/// The reference image \a name (as "button.light.2x.png") of mac-reference/.
inline std::expected<ngui::test::Image, ngui::Error> read_reference(
    const std::string& name) {
  return ngui::test::read_png(std::string(MACLOOK_REFERENCE_DIR) + "/" + name);
}

/// The length in points of \a pixels of a reference image: macOS captures
/// them with scale 2. Exact in float for every size of an image.
inline float to_points(std::int32_t pixels) {
  return static_cast<float>(pixels) / 2.0F;
}

/// A rectangle of pixels, half-open.
struct PixelBox {
  std::int32_t x0 = 0;
  std::int32_t y0 = 0;
  std::int32_t x1 = 0;
  std::int32_t y1 = 0;

  [[nodiscard]] bool is_empty() const { return x0 >= x1 || y0 >= y1; }
};

/// The pixels of \a image that differ from its left top pixel (the window
/// background the control is drawn on), bounded. With \a until_gap, only up
/// to the first column without such a pixel after the first with one: the
/// box of a check box or radio button, without its label.
inline PixelBox control_box(const ngui::test::Image& image,
                            bool until_gap = false) {
  const ngui::test::Rgba8 background = image.at(0, 0);
  const auto column_has_pixel = [&](std::int32_t x) {
    for (std::int32_t y = 0; y < image.height(); y++) {
      if (image.at(x, y) != background) {
        return true;
      }
    }
    return false;
  };
  PixelBox box{image.width(), image.height(), 0, 0};
  bool started = false;
  for (std::int32_t x = 0; x < image.width(); x++) {
    if (!column_has_pixel(x)) {
      if (started && until_gap) {
        break;
      }
      continue;
    }
    started = true;
    for (std::int32_t y = 0; y < image.height(); y++) {
      if (image.at(x, y) != background) {
        box.x0 = std::min(box.x0, x);
        box.y0 = std::min(box.y0, y);
        box.x1 = std::max(box.x1, x + 1);
        box.y1 = std::max(box.y1, y + 1);
      }
    }
  }
  return box;
}

/// The left top pixel of \a image as an opaque color: the background to
/// render on.
inline ngui::gfx::Color background_of(const ngui::test::Image& image) {
  const ngui::test::Rgba8 pixel = image.at(0, 0);
  return ngui::gfx::Color::from_rgba8(pixel.r, pixel.g, pixel.b, 255);
}

/// How many pixels of \a actual and \a expected (of the same size) are within
/// \a tolerance in every color component, of those \a compare accepts.
struct Agreement {
  int compared = 0;
  int matching = 0;

  /// Whether at least \a percent of the compared pixels match.
  [[nodiscard]] bool at_least(int percent) const {
    return matching * 100 >= compared * percent;
  }
};

inline Agreement compare(
    const ngui::test::Image& actual, const ngui::test::Image& expected,
    int tolerance,
    const std::function<bool(std::int32_t, std::int32_t)>& compare) {
  Agreement agreement;
  for (std::int32_t y = 0; y < expected.height(); y++) {
    for (std::int32_t x = 0; x < expected.width(); x++) {
      if (!compare(x, y)) {
        continue;
      }
      agreement.compared++;
      const ngui::test::Rgba8 a = actual.at(x, y);
      const ngui::test::Rgba8 b = expected.at(x, y);
      if (std::abs(a.r - b.r) <= tolerance &&
          std::abs(a.g - b.g) <= tolerance &&
          std::abs(a.b - b.b) <= tolerance) {
        agreement.matching++;
      }
    }
  }
  return agreement;
}

}  // namespace maclook_test
