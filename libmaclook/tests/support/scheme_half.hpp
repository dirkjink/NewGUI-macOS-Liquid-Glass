// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT
#pragma once

// The galleries of the snapshot tests draw the look light and dark side by
// side, or light above dark. NewGUI's test kit keeps a snapshot of a look per
// color scheme (<look>/<scheme>/ in the reference directory): each gallery is
// checked as its light and its dark half.

#include <libngui/test/image.hpp>

#include <cstdint>

namespace maclook_test {

/// How a gallery puts its schemes next to each other.
enum class SchemeSplit {
  left_right,  ///< Light on the left half, dark on the right.
  top_bottom   ///< Light in the upper half, dark in the lower.
};

/// The light or the dark half of \a gallery.
/// \param gallery The rendering of both schemes.
/// \param split Where the dark half lies.
/// \param dark true for the dark half.
/// \return A copy of the half.
inline ngui::test::Image scheme_half(const ngui::test::Image& gallery,
                                     SchemeSplit split, bool dark) {
  const bool across = split == SchemeSplit::left_right;
  const std::int32_t width = across ? gallery.width() / 2 : gallery.width();
  const std::int32_t height = across ? gallery.height() : gallery.height() / 2;
  const std::int32_t left = across && dark ? width : 0;
  const std::int32_t top = !across && dark ? height : 0;
  ngui::test::Image half(width, height);
  for (std::int32_t y = 0; y < height; y++) {
    for (std::int32_t x = 0; x < width; x++) {
      half.set(x, y, gallery.at(left + x, top + y));
    }
  }
  return half;
}

}  // namespace maclook_test
