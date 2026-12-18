// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The rows of lists, the latches of outline lists and the titles of column
// lists in the macOS style (NewGUI specification 18.17): list_rows_by_look(),
// draw_list_row(), list_row_text_color(), draw_disclosure(), the rows' height
// and text inset and the column titles' methods, as recorded drawing commands,
// rendered by Skia against the reference images and screenshots of
// mac-reference/ (docs/mac-look-measurements.md section 6), and in a window.

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>
#include <support/scheme_half.hpp>

#include <gtest/gtest.h>
#include <libngui/app_defs.hpp>
#include <libngui/error.hpp>
#include <libngui/gfx/canvas.hpp>
#include <libngui/gfx/color.hpp>
#include <libngui/gfx/display_list.hpp>
#include <libngui/gfx/dump.hpp>
#include <libngui/gfx/extension/backend.hpp>
#include <libngui/gfx/rect.hpp>
#include <libngui/gfx/skia_backend.hpp>
#include <libngui/interface_defs.hpp>
#include <libngui/look/control_look.hpp>
#include <libngui/look/look_registry.hpp>
#include <libngui/look/palette.hpp>
#include <libngui/message.hpp>
#include <libngui/test/gtest.hpp>
#include <libngui/test/image.hpp>
#include <libngui/test/image_compare.hpp>
#include <libngui/test/render.hpp>
#include <libngui/text/text_system.hpp>
#include <libngui/view.hpp>
#include <libngui/widgets/column_list_view.hpp>
#include <libngui/widgets/column_types.hpp>
#include <libngui/widgets/list_item.hpp>
#include <libngui/widgets/list_view.hpp>
#include <libngui/widgets/outline_list_view.hpp>
#include <libngui/widgets/string_item.hpp>
#include <libngui/window.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <limits>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace {

using namespace ngui;
using namespace maclook_test;

// What \a draw draws, recorded with the macOS palette (\a dark or not).
template <typename Draw>
std::string recorded(bool dark, Draw draw) {
  const auto look = maclook::create_mac_look();
  const look::Palette palette = maclook::mac_palette(dark);
  gfx::Canvas canvas({0, 0, 200, 40});
  const gfx::extension::Caps caps;
  look::DrawContext context{.canvas = canvas,
                            .caps = caps,
                            .palette = palette,
                            .text = text::TextSystem::get_default(),
                            .scale = 1};
  draw(*look, context);
  return gfx::dump_text(*canvas.finish());
}

// What \a draw draws on a canvas of \a width x \a height points, with the
// macOS palette (\a dark or not), rendered by Skia at scale 2 on
// \a background.
template <typename Draw>
std::expected<test::Image, Error> rendered(float width, float height, bool dark,
                                           const gfx::Color& background,
                                           Draw draw) {
  const auto look = maclook::create_mac_look();
  const look::Palette palette = maclook::mac_palette(dark);
  gfx::Canvas canvas({0, 0, width, height});
  const gfx::extension::Caps caps;
  look::DrawContext context{.canvas = canvas,
                            .caps = caps,
                            .palette = palette,
                            .text = text::TextSystem::get_default(),
                            .scale = 2};
  draw(*look, context);
  gfx::SkiaBackend backend;
  return test::render_to_image(backend, *canvas.finish(), 2, background);
}

// The pixels of \a image from (\a x, \a y), \a width x \a height.
test::Image cropped(const test::Image& image, std::int32_t x, std::int32_t y,
                    std::int32_t width, std::int32_t height) {
  test::Image part(width, height);
  for (std::int32_t row = 0; row < height; row++) {
    for (std::int32_t column = 0; column < width; column++) {
      part.set(column, row, image.at(x + column, y + row));
    }
  }
  return part;
}

// \a pixel of a screenshot, in Display P3, in sRGB (the screenshots' raw
// values are in the Mac's display profile: macOS's red #FF0000 shows as
// #EA3323 there).
test::Rgba8 p3_to_srgb(const test::Rgba8& pixel) {
  const auto linear = [](std::uint8_t value) {
    const double c = value / 255.0;
    return c <= 0.04045 ? c / 12.92 : std::pow((c + 0.055) / 1.055, 2.4);
  };
  const auto encoded = [](double c) {
    c = std::clamp(c, 0.0, 1.0);
    c = c <= 0.0031308 ? c * 12.92 : (1.055 * std::pow(c, 1 / 2.4)) - 0.055;
    return static_cast<std::uint8_t>(std::lround(c * 255));
  };
  const double r = linear(pixel.r);
  const double g = linear(pixel.g);
  const double b = linear(pixel.b);
  // Display P3 to XYZ (D65), XYZ to linear sRGB
  const double x = (0.4865709 * r) + (0.2656677 * g) + (0.1982173 * b);
  const double y = (0.2289746 * r) + (0.6917385 * g) + (0.0792869 * b);
  const double z = (0.0451134 * g) + (1.0439444 * b);
  return {.r = encoded((3.2404542 * x) - (1.5371385 * y) - (0.4985314 * z)),
          .g = encoded((-0.9692660 * x) + (1.8760108 * y) + (0.0415560 * z)),
          .b = encoded((0.0556434 * x) - (0.2040259 * y) + (1.0572252 * z)),
          .a = pixel.a};
}

// Whether \a a and \b b are within \a tolerance in every color component.
bool near(const test::Rgba8& a, const test::Rgba8& b, int tolerance) {
  return std::abs(a.r - b.r) <= tolerance && std::abs(a.g - b.g) <= tolerance &&
         std::abs(a.b - b.b) <= tolerance;
}

// \a color as 8-bit components.
test::Rgba8 bytes(const gfx::Color& color) {
  const auto byte = [](float value) {
    return static_cast<std::uint8_t>(
        std::lround(std::clamp(value, 0.0F, 1.0F) * 255));
  };
  return {.r = byte(color.r),
          .g = byte(color.g),
          .b = byte(color.b),
          .a = byte(color.a)};
}

// Whether \a pixel is the selection's blue (or something bluish over it).
bool is_blue(const test::Rgba8& pixel) {
  return pixel.b > 150 && pixel.b > pixel.r + 60;
}

TEST(ListTest, TheRowsDependOnTheKindOfListAndTheFocus) {
  // What is tested: list_rows_by_look(); draw_list_row() of a selected row
  //   (0, 0, 200, 24) of a list, an outline list and a column list, with
  //   and without the focus, and of a row that is not selected;
  //   draw_list_row_background(); list_row_text_color() in each state.
  // Success criteria: The look draws the lists' rows. A selected row of a
  //   list is a rounded rectangle of 8.5, 10 in from the sides; of an
  //   outline or column list the whole row, square. With the focus it has
  //   the palette's selection color, without it #DCDCDC (dark #464646); a
  //   row that is not selected has nothing. draw_list_row_background() draws
  //   as a list's row. The text is white only on a selected row with the
  //   focus, else the list's text color.
  // Why it matters: macOS 26 draws a table's selection inset and rounded,
  //   an outline view's and a table with column headers' across the row,
  //   in the accent with the focus and gray without
  //   (docs/mac-look-measurements.md section 6).
  const auto look = maclook::create_mac_look();
  const look::ControlStateFlags focused =
      look::ControlState::activated | look::ControlState::focused;
  const auto row = [](look::ListKind kind, look::ControlStateFlags flags,
                      bool dark = false) {
    return recorded(dark, [kind, flags](const look::ControlLook& look,
                                        look::DrawContext& context) {
      look.draw_list_row(context, {0, 0, 200, 24}, {}, flags, kind);
    });
  };
  const std::string list = row(look::ListKind::list, focused);
  const std::string list_unfocused =
      row(look::ListKind::list, look::ControlState::activated);
  const std::string dark_unfocused =
      row(look::ListKind::list, look::ControlState::activated, true);
  const std::string outline = row(look::ListKind::outline, focused);
  const std::string columns =
      row(look::ListKind::columns, look::ControlState::activated);
  const std::string plain =
      row(look::ListKind::list, look::ControlState::focused);
  const std::string background = recorded(
      false,
      [focused](const look::ControlLook& look, look::DrawContext& context) {
        look.draw_list_row_background(context, {0, 0, 200, 24}, {}, focused);
      });
  const look::Palette light = maclook::mac_palette(false);

  EXPECT_TRUE(look->list_rows_by_look());
  EXPECT_NE(list.find("FillRRect rrect=[10 0 190 24] radii=(8.5 8.5 8.5 8.5)"),
            std::string::npos)
      << list;
  EXPECT_NE(list.find("color=(0 0.392 0.882 1)"), std::string::npos) << list;
  EXPECT_NE(list_unfocused.find("color=(0.863 0.863 0.863 1)"),
            std::string::npos)
      << list_unfocused;
  EXPECT_NE(dark_unfocused.find("color=(0.275 0.275 0.275 1)"),
            std::string::npos)
      << dark_unfocused;
  EXPECT_NE(outline.find("FillRect rect=[0 0 200 24]"), std::string::npos)
      << outline;
  EXPECT_NE(columns.find("FillRect rect=[0 0 200 24]"), std::string::npos)
      << columns;
  EXPECT_EQ(plain.find("Fill"), std::string::npos) << plain;
  EXPECT_EQ(background, list);
  EXPECT_EQ(look->list_row_text_color(light, focused),
            light.get(look::ColorRole::list_selected_item_text));
  EXPECT_EQ(look->list_row_text_color(light, look::ControlState::activated),
            light.get(look::ColorRole::list_item_text));
  EXPECT_EQ(look->list_row_text_color(light, look::ControlState::focused),
            light.get(look::ColorRole::list_item_text));
}

TEST(ListTest, TheSelectionsColorMatchesTheReferenceImages) {
  // What is tested: The selected row of an outline list with the focus
  //   (mac-reference/outline-inset.*.2x.png: the band from y = 92 to 140,
  //   x = 24 to 384, compared in its right part, which has no text) and of
  //   a table without it (table-inset-unfocused.*.2x.png: the band from
  //   y = 92 to 140 in the table from x = 24 to 344, inset and rounded,
  //   compared with 4 pixels around it but without its text), light and
  //   dark, rendered by Skia at scale 2.
  // Success criteria: At least 99 % (outline) and 97 % (table) of the
  //   compared pixels are within 2 of the reference in every component.
  //   Measured: outline 100 % light and dark; table 99.25 % light and
  //   99.2 % dark, the rest at the rounded corners.
  // Why it matters: The reference images draw the selection's color as
  //   macOS has it in sRGB (#0064E1 / #0059D1, unfocused #DCDCDC /
  //   #464646), and the unfocused table's inset and rounding; only the
  //   focused table's shape they draw wrong (ATablesSelectionHasThe
  //   ScreenshotsShape).
  struct Band {
    const char* file;
    gfx::Rect row;
    look::ControlStateFlags flags;
    look::ListKind kind;
    int percent;
  };
  const auto bands = std::to_array<Band>({
      {.file = "outline-inset",
       .row = {12, 46, 192, 70},
       .flags = look::ControlState::activated | look::ControlState::focused,
       .kind = look::ListKind::outline,
       .percent = 99},
      {.file = "table-inset-unfocused",
       .row = {12, 46, 172, 70},
       .flags = look::ControlState::activated,
       .kind = look::ListKind::list,
       .percent = 97},
  });
  for (const Band& band : bands) {
    for (const bool dark : {false, true}) {
      const std::string file =
          std::string(band.file) + (dark ? ".dark" : ".light") + ".2x.png";
      SCOPED_TRACE(file);
      const auto expected = read_reference(file);
      ASSERT_TRUE(expected.has_value()) << expected.error().message;
      const auto image = rendered(
          to_points(expected->width()), to_points(expected->height()), dark,
          background_of(*expected),
          [&band](const look::ControlLook& look, look::DrawContext& context) {
            look.draw_list_row(context, band.row, {}, band.flags, band.kind);
          });
      ASSERT_TRUE(image.has_value()) << image.error().message;
      const bool table = band.kind == look::ListKind::list;
      const Agreement agreement = compare(
          *image, *expected, 2, [table](std::int32_t x, std::int32_t y) {
            if (!table) {
              return x >= 250 && x < 380 && y >= 96 && y < 136;
            }
            // the text "Zwei" from 19 points into the table
            const bool text = x >= 56 && x < 140 && y >= 96 && y < 136;
            return x >= 20 && x < 348 && y >= 88 && y < 144 && !text;
          });
      EXPECT_TRUE(agreement.at_least(band.percent))
          << agreement.matching << " of " << agreement.compared;
    }
  }
}

TEST(ListTest, TwoSelectedRowsMatchTheReferenceImages) {
  // What is tested: Two selected rows one below the other in a table with
  //   the focus (mac-reference/table-inset-multi.*.2x.png: "Zwei" and
  //   "Drei", y = 92 to 188), the upper with
  //   look::ControlState::selected_below, light and dark, rendered by Skia at
  //   scale 2, compared from 4 pixels above to 4 below them without their text;
  //   and the joint alone: the two lines of pixels at y = 138 and 139 between
  //   the rounded corners.
  // Success criteria: At least 97 % of the compared pixels, and 99 % of the
  //   joint's, are within 2 of the reference in every component. Measured:
  //   98.8 % light and dark, the rest at the rounded corners; the joint
  //   327 of 328 pixels light, all dark (without selected_below none: the
  //   selection's color is 26 off the lighter joint).
  // Why it matters: macOS rounds each selected row on its own and lightens
  //   the upper one's last point where they meet; without selected_below the
  //   look could not tell (NewGUI specification 18.17).
  for (const bool dark : {false, true}) {
    const std::string file = std::string("table-inset-multi") +
                             (dark ? ".dark" : ".light") + ".2x.png";
    SCOPED_TRACE(file);
    const auto expected = read_reference(file);
    ASSERT_TRUE(expected.has_value()) << expected.error().message;
    const look::ControlStateFlags selected =
        look::ControlState::activated | look::ControlState::focused;
    const auto image = rendered(
        to_points(expected->width()), to_points(expected->height()), dark,
        background_of(*expected),
        [&selected](const look::ControlLook& look, look::DrawContext& context) {
          look.draw_list_row(context, {12, 46, 172, 70}, {},
                             selected | look::ControlState::selected_below,
                             look::ListKind::list);
          look.draw_list_row(context, {12, 70, 172, 94}, {}, selected,
                             look::ListKind::list);
        });
    ASSERT_TRUE(image.has_value()) << image.error().message;
    const Agreement agreement =
        compare(*image, *expected, 2, [](std::int32_t x, std::int32_t y) {
          const bool text = x >= 56 && x < 140 && y >= 96 && y < 184;
          return x >= 20 && x < 348 && y >= 88 && y < 192 && !text;
        });
    const Agreement joint =
        compare(*image, *expected, 2, [](std::int32_t x, std::int32_t y) {
          return x >= 64 && x < 304 && (y == 138 || y == 139) &&
                 (x < 56 || x >= 140);
        });
    EXPECT_TRUE(agreement.at_least(97))
        << agreement.matching << " of " << agreement.compared;
    EXPECT_TRUE(joint.at_least(99))
        << joint.matching << " of " << joint.compared;
  }
}

TEST(ListTest, ATablesSelectionHasTheScreenshotsShape) {
  // What is tested: The selected row of a list (a table, 160 points wide)
  //   with the focus, as macOS 26 showed it in a window
  //   (mac-reference/screenshots/listen-fokus-tabelle.*.png, 2x: the table
  //   from x = 152, the row from y = 308 to 356), light and dark, rendered
  //   by Skia at scale 2; compared as a mask, the selection's blue or not,
  //   in the row and 4 pixels around it, without the text.
  // Success criteria: At least 98 % of the compared pixels agree. Measured:
  //   99.9 % light and 99.8 % dark; the rest are the rounded corners.
  // Why it matters: The screenshots are the only source of the selection's
  //   inset of 10 points and its rounding; their colors are in the
  //   display's profile, so only the shape is compared.
  for (const bool dark : {false, true}) {
    const std::string file = std::string("screenshots/listen-fokus-tabelle") +
                             (dark ? ".dark" : ".light") + ".png";
    SCOPED_TRACE(file);
    const auto screenshot = read_reference(file);
    ASSERT_TRUE(screenshot.has_value()) << screenshot.error().message;
    const test::Image expected = cropped(*screenshot, 152, 304, 320, 56);
    const auto image =
        rendered(160, 28, dark, {1, 1, 1, 1},
                 [](const look::ControlLook& look, look::DrawContext& context) {
                   look.draw_list_row(context, {0, 2, 160, 26}, {},
                                      look::ControlState::activated |
                                          look::ControlState::focused,
                                      look::ListKind::list);
                 });
    ASSERT_TRUE(image.has_value()) << image.error().message;
    int compared = 0;
    int matching = 0;
    for (std::int32_t y = 0; y < 56; y++) {
      for (std::int32_t x = 0; x < 320; x++) {
        // the text "Zwei" from 19 points on
        if (x >= 34 && x < 110 && y >= 10 && y < 46) {
          continue;
        }
        compared++;
        if (is_blue(image->at(x, y)) == is_blue(expected.at(x, y))) {
          matching++;
        }
      }
    }
    EXPECT_GE(matching * 100, compared * 98) << matching << " of " << compared;
  }
}

TEST(ListTest, TheLatchIsTheReferenceImagesChevron) {
  // What is tested: draw_disclosure() expanded and collapsed, centered where
  //   macOS draws its chevrons (mac-reference/outline-inset.*.2x.png: the
  //   open one at (30.5, 35.25), the closed one at (31, 106.75)), light
  //   and dark, rendered by Skia at scale 2, compared 9 points around each.
  // Success criteria: At least 94 % of the compared pixels are within 16 of
  //   the reference in every component. Measured: 96.7 % light and 96.6 %
  //   dark; the rest are the stroke's edges, which macOS draws as an
  //   image.
  // Why it matters: macOS's outline views show a chevron, not Haiku's
  //   triangle; NewGUI's outline lists draw their latches through the look
  //   (specification 18.17).
  struct Chevron {
    bool expanded;
    float x;
    float y;
  };
  const auto chevrons =
      std::to_array<Chevron>({{.expanded = true, .x = 30.5F, .y = 35.25F},
                              {.expanded = false, .x = 31, .y = 106.75F}});
  for (const bool dark : {false, true}) {
    const std::string file =
        std::string("outline-inset") + (dark ? ".dark" : ".light") + ".2x.png";
    SCOPED_TRACE(file);
    const auto expected = read_reference(file);
    ASSERT_TRUE(expected.has_value()) << expected.error().message;
    const auto image = rendered(
        to_points(expected->width()), to_points(expected->height()), dark,
        background_of(*expected),
        [&chevrons](const look::ControlLook& look, look::DrawContext& context) {
          for (const Chevron& chevron : chevrons) {
            look.draw_disclosure(
                context,
                {chevron.x - 6, chevron.y - 6, chevron.x + 6, chevron.y + 6},
                {}, chevron.expanded, {});
          }
        });
    ASSERT_TRUE(image.has_value()) << image.error().message;
    const Agreement agreement = compare(
        *image, *expected, 16, [&chevrons](std::int32_t x, std::int32_t y) {
          return std::ranges::any_of(chevrons, [x, y](const Chevron& chevron) {
            return to_points(x) >= chevron.x - 9 &&
                   to_points(x) < chevron.x + 9 &&
                   to_points(y) >= chevron.y - 9 &&
                   to_points(y) < chevron.y + 9;
          });
        });
    EXPECT_TRUE(agreement.at_least(94))
        << agreement.matching << " of " << agreement.compared;
  }
}

TEST(ListTest, TheSourceListHasTheReferenceImagesBackgroundAndLatches) {
  // What is tested: A source list (an outline list marked as a sidebar,
  //   look::ListKind::sidebar_outline) as
  //   mac-reference/outline-sourcelist.*.2x.png shows it: its background
  //   (list_background()) over the list's area (12, 12, 192, 142) and its
  //   latches (draw_list_latch()) expanded at (30.5, 35.25) and collapsed at
  //   (31, 106.75), light and dark, rendered by Skia at scale 2; compared in
  //   the background right of the text, above and below the selected row (which
  //   cacheDisplay draws black), and 9 points around each latch.
  // Success criteria: At least 99 % of the background within 2 of the
  //   reference in every component, at least 94 % around the latches within
  //   16. Measured: background 100 % light and dark; latches 96.7 % light,
  //   96.5 % dark.
  // Why it matters: macOS tints a source list's background (#E4E4E4 /
  //   #3A3A3A) and draws its latches darker than an outline view's
  //   (#656565 / #C6C6C6) at the same place (docs/mac-look-measurements.md
  //   section 6).
  struct Chevron {
    bool expanded;
    float x;
    float y;
  };
  const auto chevrons =
      std::to_array<Chevron>({{.expanded = true, .x = 30.5F, .y = 35.25F},
                              {.expanded = false, .x = 31, .y = 106.75F}});
  for (const bool dark : {false, true}) {
    const std::string file = std::string("outline-sourcelist") +
                             (dark ? ".dark" : ".light") + ".2x.png";
    SCOPED_TRACE(file);
    const auto expected = read_reference(file);
    ASSERT_TRUE(expected.has_value()) << expected.error().message;
    const auto image = rendered(
        to_points(expected->width()), to_points(expected->height()), dark,
        background_of(*expected),
        [&chevrons](const look::ControlLook& look, look::DrawContext& context) {
          const auto background = look.list_background(
              context.palette, look::ListKind::sidebar_outline);
          ASSERT_TRUE(background.has_value());
          context.canvas.fill_rect({12, 12, 192, 142}, {.color = *background});
          for (const Chevron& chevron : chevrons) {
            look.draw_list_latch(
                context,
                {chevron.x - 6, chevron.y - 6, chevron.x + 6, chevron.y + 6},
                *background, chevron.expanded, {},
                look::ListKind::sidebar_outline);
          }
        });
    ASSERT_TRUE(image.has_value()) << image.error().message;
    const Agreement background =
        compare(*image, *expected, 2, [](std::int32_t x, std::int32_t y) {
          return x >= 290 && x < 380 && y >= 28 && y < 280 &&
                 (y < 86 || y >= 146);
        });
    const Agreement latches = compare(
        *image, *expected, 16, [&chevrons](std::int32_t x, std::int32_t y) {
          return std::ranges::any_of(chevrons, [x, y](const Chevron& chevron) {
            return to_points(x) >= chevron.x - 9 &&
                   to_points(x) < chevron.x + 9 &&
                   to_points(y) >= chevron.y - 9 &&
                   to_points(y) < chevron.y + 9;
          });
        });
    EXPECT_TRUE(background.at_least(99))
        << background.matching << " of " << background.compared;
    EXPECT_TRUE(latches.at_least(94))
        << latches.matching << " of " << latches.compared;
  }
}

TEST(ListTest, TheSourceListsSelectionMatchesTheScreenshots) {
  // What is tested: The selected row (0, 4, 180, 28) of a source list 180
  //   points wide, on its background, as macOS 26 showed it in a window
  //   (mac-reference/screenshots/listen-fokus-sourcelist.*.png, 2x: the
  //   source list from x = 552, the row from y = 568 to 616), light and
  //   dark, with the focus, rendered by Skia at scale 2; the same without
  //   the focus, light (listen-fokus-tabelle.light.png, where the table
  //   has the focus); the text color of such a row.
  // Success criteria: With the focus, as a mask (the selection's blue or
  //   not) at least 98 % of the row and 4 pixels around it agree, without
  //   the text; the selection's color is the screenshot's, converted from
  //   Display P3 to sRGB, within 2 in every component. Without the focus
  //   the selection and the background beside it are the screenshot's
  //   within 2, the text is in the accent, which is the screenshot's
  //   #3478F6 in sRGB within 2. Measured: mask 99.8 % light and dark.
  // Why it matters: The screenshots are the only source of the source
  //   list's selection (cacheDisplay draws it black): inset 10 points,
  //   rounded, in another blue than a table's; without the focus gray with
  //   blue text. Their dark background is tinted as the window's and is
  //   not compared.
  const auto look = maclook::create_mac_look();
  const auto row = [](look::ControlStateFlags flags) {
    return [flags](const look::ControlLook& look, look::DrawContext& context) {
      const auto background =
          look.list_background(context.palette, look::ListKind::sidebar_list);
      ASSERT_TRUE(background.has_value());
      context.canvas.fill_rect({0, 0, 180, 32}, {.color = *background});
      look.draw_list_row(context, {0, 4, 180, 28}, *background, flags,
                         look::ListKind::sidebar_list);
    };
  };
  for (const bool dark : {false, true}) {
    const std::string file =
        std::string("screenshots/listen-fokus-sourcelist") +
        (dark ? ".dark" : ".light") + ".png";
    SCOPED_TRACE(file);
    const auto screenshot = read_reference(file);
    ASSERT_TRUE(screenshot.has_value()) << screenshot.error().message;
    const test::Image expected = cropped(*screenshot, 552, 560, 360, 64);
    const auto image = rendered(
        180, 32, dark, {1, 1, 1, 1},
        row(look::ControlState::activated | look::ControlState::focused));
    ASSERT_TRUE(image.has_value()) << image.error().message;
    int compared = 0;
    int matching = 0;
    for (std::int32_t y = 0; y < 64; y++) {
      for (std::int32_t x = 0; x < 360; x++) {
        // the text "Eins A" from 39 points on
        if (x >= 70 && x < 160 && y >= 16 && y < 48) {
          continue;
        }
        compared++;
        if (is_blue(image->at(x, y)) == is_blue(expected.at(x, y))) {
          matching++;
        }
      }
    }
    EXPECT_GE(matching * 100, compared * 98) << matching << " of " << compared;
    EXPECT_TRUE(near(image->at(300, 32), p3_to_srgb(expected.at(300, 32)), 2));
  }

  const auto screenshot =
      read_reference("screenshots/listen-fokus-tabelle.light.png");
  ASSERT_TRUE(screenshot.has_value()) << screenshot.error().message;
  const test::Image expected = cropped(*screenshot, 552, 560, 360, 64);
  const auto unfocused = rendered(180, 32, false, {1, 1, 1, 1},
                                  row(look::ControlState::activated));
  ASSERT_TRUE(unfocused.has_value()) << unfocused.error().message;
  EXPECT_TRUE(
      near(unfocused->at(300, 32), p3_to_srgb(expected.at(300, 32)), 2));
  EXPECT_TRUE(near(unfocused->at(6, 32), p3_to_srgb(expected.at(6, 32)), 2));
  const look::Palette light = maclook::mac_palette(false);
  const gfx::Color text = look->list_item_text_color(
      light, look::ControlState::activated, look::ListKind::sidebar_outline);
  EXPECT_EQ(text, light.get(look::ColorRole::control_highlight));
  EXPECT_TRUE(near(bytes(text), p3_to_srgb({0x34, 0x78, 0xF6, 255}), 2));
}

TEST(ListTest, TheSourceListTakesTheAccentAndLeavesTheOtherListsAlone) {
  // What is tested: The sidebar hooks with the system accent red
  //   (mac_palette(false, red)): draw_list_row() of a selected row with the
  //   focus and list_item_text_color() without it, of a sidebar_list; for a
  //   list, an outline list and a column list list_background(),
  //   list_item_text_color() and draw_list_latch(); list_row_text_inset() of
  //   both sidebar kinds.
  // Success criteria: The source list's selection and its unfocused text
  //   are red. The other kinds have no background of their own, the text
  //   color of list_row_text_color() and the latch of draw_disclosure(). A flat
  //   sidebar's text begins 19 points in, as a table's; a sidebar outline's
  //   where outline_row() begins its item, without an inset.
  // Why it matters: macOS's source list follows the system accent; a list
  //   not marked as a sidebar must look as before.
  const auto look = maclook::create_mac_look();
  const gfx::Color red{1, 0, 0, 1};
  const look::Palette palette = maclook::mac_palette(false, red);
  const gfx::extension::Caps caps;
  const auto dump = [&](auto draw) {
    gfx::Canvas canvas({0, 0, 200, 40});
    look::DrawContext context{.canvas = canvas,
                              .caps = caps,
                              .palette = palette,
                              .text = text::TextSystem::get_default(),
                              .scale = 1};
    draw(context);
    return gfx::dump_text(*canvas.finish());
  };

  // When
  const std::string selection = dump([&](look::DrawContext& context) {
    look->draw_list_row(
        context, {0, 0, 200, 24}, {},
        look::ControlState::activated | look::ControlState::focused,
        look::ListKind::sidebar_list);
  });
  const gfx::Color unfocused_text = look->list_item_text_color(
      palette, look::ControlState::activated, look::ListKind::sidebar_list);
  std::vector<std::string> differences;
  for (const look::ListKind kind :
       {look::ListKind::list, look::ListKind::outline,
        look::ListKind::columns}) {
    for (const look::ControlStateFlags flags :
         {look::ControlStateFlags{},
          look::ControlStateFlags(look::ControlState::activated),
          look::ControlState::activated | look::ControlState::focused}) {
      if (look->list_item_text_color(palette, flags, kind) !=
          look->list_row_text_color(palette, flags)) {
        differences.emplace_back("text");
      }
    }
    if (look->list_background(palette, kind).has_value()) {
      differences.emplace_back("background");
    }
    const auto latch = [&](bool sidebar) {
      return dump([&](look::DrawContext& context) {
        if (sidebar) {
          look->draw_list_latch(context, {10, 10, 22, 22}, {}, true, {}, kind);
        } else {
          look->draw_disclosure(context, {10, 10, 22, 22}, {}, true, {});
        }
      });
    };
    if (latch(true) != latch(false)) {
      differences.emplace_back("latch");
    }
  }

  // Then
  EXPECT_NE(selection.find("FillRRect"), std::string::npos) << selection;
  EXPECT_NE(selection.find("color=(1 0 0 1)"), std::string::npos) << selection;
  EXPECT_EQ(unfocused_text, red);
  EXPECT_TRUE(differences.empty()) << differences.front();
  EXPECT_EQ(look->list_row_text_inset(text::TextSystem::get_default(),
                                      look::ListKind::sidebar_list),
            19);
  EXPECT_EQ(look->list_row_text_inset(text::TextSystem::get_default(),
                                      look::ListKind::sidebar_outline),
            0);
}

TEST(ListTest, TheRowsAreMacOSsHeightAndTheTitlesItsBar) {
  // What is tested: list_row_height() of 16, 30 and NaN; list_row_text_inset()
  //   in a list and an outline list; column_title_height() of 19;
  //   bold_sorted_column_title(); sort_indicator_frame() of a title
  //   (0, 12, 147, 40) and of one 30 wide; the line before a title
  //   (22, 12, 147, 40) and the one below it; draw_sort_indicator() of a
  //   column not sorted by first;
  //   draw_column_title_background() plain and pressed.
  // Success criteria: Rows are at least 24 high (24 for NaN), titles 28;
  //   a list's text begins 19 in, an outline list's where its item does
  //   (0, outline_row() places the item);
  //   the sorted title is bold, a column list has no lines between its
  //   rows. The indicator is 7 x 4.5, its right 8 left
  //   of the title's, 0.75 below the middle of the bar above the line, and
  //   missing in the narrow title. The line before the title is 1 x 16
  //   left of it, 6 below its top, #E5E5E5 (macOS's before the first
  //   column and between them, none after the last); the one below is its
  //   last pixel row,
  //   #E5E5E5. A second sort column has no indicator. The background is
  //   the base; pressed, a 6 % black over it.
  // Why it matters: macOS's rows are 24 points high and its table header
  //   a bar of 28 points (docs/mac-look-measurements.md section 6).
  const auto look = maclook::create_mac_look();
  const gfx::Rect title{0, 12, 147, 40};
  const std::string before = recorded(
      false, [](const look::ControlLook& look, look::DrawContext& context) {
        look.draw_column_title_separator(context, {22, 12, 147, 40}, {}, {},
                                         layout::Orientation::vertical);
      });
  const std::string below = recorded(
      false,
      [title](const look::ControlLook& look, look::DrawContext& context) {
        look.draw_column_title_separator(context, title, {}, {},
                                         layout::Orientation::horizontal);
      });
  const std::string secondary = recorded(
      false, [](const look::ControlLook& look, look::DrawContext& context) {
        look.draw_sort_indicator(context, {132, 24, 139, 28.5F}, {}, true,
                                 false);
      });
  const auto background = [](look::ControlStateFlags flags) {
    return recorded(false, [flags](const look::ControlLook& look,
                                   look::DrawContext& context) {
      look.draw_column_title_background(context, {0, 0, 100, 28}, {1, 1, 1, 1},
                                        flags);
    });
  };
  const std::string plain = background({});
  const std::string pressed = background(look::ControlState::clicked);

  EXPECT_EQ(look->list_row_height(16), 24.0F);
  EXPECT_EQ(look->list_row_height(30), 30.0F);
  EXPECT_EQ(look->list_row_height(std::numeric_limits<float>::quiet_NaN()),
            24.0F);
  EXPECT_EQ(look->list_row_text_inset(text::TextSystem::get_default(),
                                      look::ListKind::list),
            19.0F);
  EXPECT_EQ(look->list_row_text_inset(text::TextSystem::get_default(),
                                      look::ListKind::outline),
            0);
  EXPECT_EQ(look->column_title_height(19), 28.0F);
  EXPECT_TRUE(look->bold_sorted_column_title());
  EXPECT_FALSE(look->column_row_dividers());
  EXPECT_EQ(look->sort_indicator_frame(title),
            (gfx::Rect{132, 24, 139, 28.5F}));
  EXPECT_TRUE(look->sort_indicator_frame({0, 12, 30, 40}).is_empty());
  EXPECT_NE(
      before.find("FillRect rect=[21 18 22 34] color=(0.898 0.898 0.898 1)"),
      std::string::npos)
      << before;
  EXPECT_NE(
      below.find("FillRect rect=[0 39 147 40] color=(0.898 0.898 0.898 1)"),
      std::string::npos)
      << below;
  EXPECT_EQ(secondary.find("Stroke"), std::string::npos) << secondary;
  EXPECT_NE(plain.find("FillRect rect=[0 0 100 28] color=(1 1 1 1)"),
            std::string::npos)
      << plain;
  EXPECT_EQ(plain.find("color=(0 0 0 0.06)"), std::string::npos) << plain;
  EXPECT_NE(pressed.find("color=(0 0 0 0.06)"), std::string::npos) << pressed;
}

TEST(ListTest, TheColumnTitlesMatchTheReferenceImage) {
  // What is tested: The titles of a column list where macOS draws them in
  //   mac-reference/table-columns.*.2x.png: the bar (12, 12, 232, 40), the
  //   titles "Name" (22 to 147) with the indicator of an ascending first
  //   sort column and "Size" (147 to 232), the line before each, and the
  //   line below the bar; light and dark, rendered by Skia at scale 2,
  //   compared without the texts: the line before "Name" (16 to 28 across
  //   the bar), the one before "Size" (140 to 152), the chevron (129 to
  //   142, 20 to 32) and the line below (y 36 to 40).
  // Success criteria: At least 99 % of the compared pixels are within 16
  //   of the reference in every component, and 95 % of the chevron's
  //   alone. Measured: 99.6 % and 96.5 %, light and dark; the rest are the
  //   chevron's edges.
  // Why it matters: macOS's table header is a plain bar with short lines
  //   before the columns and a chevron; Haiku's are buttons with arrows and
  //   lines after the columns.
  const gfx::Rect bar{12, 12, 232, 40};
  const gfx::Rect name{22, 12, 147, 40};
  const gfx::Rect size{147, 12, 232, 40};
  for (const bool dark : {false, true}) {
    const std::string file =
        std::string("table-columns") + (dark ? ".dark" : ".light") + ".2x.png";
    SCOPED_TRACE(file);
    const auto expected = read_reference(file);
    ASSERT_TRUE(expected.has_value()) << expected.error().message;
    const auto image = rendered(
        to_points(expected->width()), to_points(expected->height()), dark,
        background_of(*expected),
        [&](const look::ControlLook& look, look::DrawContext& context) {
          const gfx::Color base =
              context.palette.get(look::ColorRole::panel_background);
          look.draw_column_title_background(context, bar, base, {});
          look.draw_sort_indicator(context, look.sort_indicator_frame(name),
                                   base, true, true);
          look.draw_column_title_separator(context, name, {}, {},
                                           layout::Orientation::vertical);
          look.draw_column_title_separator(context, size, {}, {},
                                           layout::Orientation::vertical);
          look.draw_column_title_separator(context, bar, {}, {},
                                           layout::Orientation::horizontal);
        });
    ASSERT_TRUE(image.has_value()) << image.error().message;
    const Agreement agreement =
        compare(*image, *expected, 16, [](std::int32_t x, std::int32_t y) {
          const auto in = [x, y](float x0, float y0, float x1, float y1) {
            return to_points(x) >= x0 && to_points(x) < x1 &&
                   to_points(y) >= y0 && to_points(y) < y1;
          };
          return in(16, 12, 28, 40) || in(140, 12, 152, 40) ||
                 in(129, 20, 142, 32) || in(12, 36, 232, 40);
        });
    const Agreement chevron =
        compare(*image, *expected, 16, [](std::int32_t x, std::int32_t y) {
          return x >= 129 * 2 && x < 142 * 2 && y >= 20 * 2 && y < 32 * 2;
        });
    EXPECT_TRUE(agreement.at_least(99))
        << agreement.matching << " of " << agreement.compared;
    EXPECT_TRUE(chevron.at_least(95))
        << chevron.matching << " of " << chevron.compared;
  }
}

// A string item that records the left edge of the frame it is drawn in.
class EdgeItem : public widgets::StringItem {
 public:
  using widgets::StringItem::StringItem;

  void draw_item(View* owner, look::DrawContext& context, gfx::Rect frame,
                 const gfx::Color& text_color, bool complete) override {
    left = frame.x0;
    widgets::StringItem::draw_item(owner, context, frame, text_color, complete);
  }

  float left = -1;
};

// \a window in the macOS look.
// The chevrons of "Eins" and "Zwei" in the outline lists of
// screenshots/listen-fokus-tabelle.light.png (2x), up to 12 points from the
// list's left edge, in their rows: of the pixels where either image has ink
// (60 darker than the screenshot's background), how many have it in both.
struct InkAgreement {
  int either = 0;
  int both = 0;
};
InkAgreement chevron_ink(const test::Image& drawn, const test::Image& shot) {
  const test::Rgba8 background = shot.at(80, 4);
  const auto ink = [&background](const test::Rgba8& pixel) {
    return background.r + background.g + background.b -
               (pixel.r + pixel.g + pixel.b) >
           60;
  };
  InkAgreement agreement;
  for (const std::int32_t top : {0, 144}) {
    for (std::int32_t y = top; y < top + 48; y++) {
      for (std::int32_t x = 0; x < 48; x++) {
        const bool in_drawn = ink(drawn.at(x, y));
        const bool in_shot = ink(shot.at(x, y));
        agreement.either += in_drawn || in_shot ? 1 : 0;
        agreement.both += in_drawn && in_shot ? 1 : 0;
      }
    }
  }
  return agreement;
}

// Where the ink of the text begins in \a row (48 pixels high) of the same
// outline list, in points: right of the chevrons; -1 if the row has none.
float ink_from(const test::Image& picture, std::int32_t row) {
  const test::Rgba8 background = picture.at(350, (row * 48) + 4);
  for (std::int32_t x = 46; x < 300; x++) {
    for (std::int32_t y = (row * 48) + 8; y < row * 48 + 40; y++) {
      const test::Rgba8 pixel = picture.at(x, y);
      if (std::abs(pixel.r - background.r) + std::abs(pixel.g - background.g) +
              std::abs(pixel.b - background.b) >
          200) {
        return static_cast<float>(x) / 2.0F;
      }
    }
  }
  return -1.0F;
}

void use_mac_look(Window& window) {
  static const bool registered =
      maclook::register_mac_look(look::LookRegistry::get_default()).has_value();
  (void)registered;
  ASSERT_TRUE(window.set_control_look(maclook::mac_look_id).has_value());
}

TEST(ListTest, AnOutlineListHasTheScreenshotsLayout) {
  // What is tested: A widgets::OutlineListView of 180 x 120 in the macOS look
  // with
  //   "Eins" (expanded, its children "Eins A" and "Eins B"), "Zwei"
  //   (collapsed, with a child) and "Drei", light, rendered by Skia at
  //   scale 2; once as it is, once marked as a sidebar (a source list).
  //   Compared with the outline view and the source list of
  //   mac-reference/screenshots/listen-fokus-tabelle.light.png (2x, the
  //   rows from y = 520, the lists from x = 152 and 552): the chevrons of
  //   "Eins" and "Zwei" as ink (60 darker than the background) in the
  //   first 24 points of their rows; where each item begins, against
  //   where the ink of its text begins in the screenshot (the tests have
  //   no real fonts).
  // Success criteria: Of the pixels where either image has ink, at least
  //   50 % have it in both. Each item begins 1 point left of the
  //   screenshot's ink (SF's capitals begin about 1 point right of their
  //   origin), within 0.5: the screenshot's ink at 28 points for the top
  //   level, 41 for a child, 40 in the source list. Measured: chevrons
  //   59.4 % (outline) and 60.2 % (source list); 1 point further left or
  //   right 35 to 45 %, at Haiku's place 0 % (macOS draws the chevron as an
  //   image, its strokes differ at the edges).
  // Why it matters: macOS puts the chevron 18 to 19 points in and indents
  //   each level by 13 (12 in a source list); NewGUI's outline list asks
  //   the look where (outline_row(), interface version 20).
  struct Case {
    bool sidebar;
    std::int32_t x;
  };
  for (const Case& example :
       {Case{.sidebar = false, .x = 152}, Case{.sidebar = true, .x = 552}}) {
    SCOPED_TRACE(example.sidebar ? "source list" : "outline");
    const auto screenshot =
        read_reference("screenshots/listen-fokus-tabelle.light.png");
    ASSERT_TRUE(screenshot.has_value()) << screenshot.error().message;
    const test::Image expected = cropped(*screenshot, example.x, 520, 360, 240);

    Window window({0, 0, 300, 200}, "outline");
    use_mac_look(window);
    auto* outline = dynamic_cast<widgets::OutlineListView*>(
        window.add_child(std::make_unique<widgets::OutlineListView>(
            gfx::Rect{0, 0, 180, 120}, "outline")));
    outline->set_sidebar(example.sidebar);
    std::vector<EdgeItem*> items;
    const auto item = [&items](const char* text, std::uint32_t level) {
      auto made = std::make_unique<EdgeItem>(text, level);
      items.push_back(made.get());
      return made;
    };
    auto one = item("Eins", 0);
    widgets::ListItem* one_item = one.get();
    (void)outline->add_item(std::move(one));
    (void)outline->add_under(item("Eins A", 1), one_item);
    (void)outline->add_under(item("Eins B", 1), one_item);
    auto two = item("Zwei", 0);
    widgets::ListItem* two_item = two.get();
    (void)outline->add_item(std::move(two));
    (void)outline->add_under(item("Zwei A", 1), two_item);
    outline->collapse(two_item);
    (void)outline->add_item(item("Drei", 0));
    const look::Palette palette = maclook::mac_palette(false);
    const gfx::extension::Caps caps;
    const DrawEnvironment environment{.caps = caps,
                                      .palette = palette,
                                      .text = text::TextSystem::get_default(),
                                      .scale = 2};
    gfx::Canvas canvas({0, 0, 180, 120});
    canvas.draw_list(outline->record_tree(environment), {0, 0});
    gfx::SkiaBackend backend;
    const auto image = test::render_to_image(backend, *canvas.finish(), 2,
                                             background_of(expected));
    ASSERT_TRUE(image.has_value()) << image.error().message;

    const auto [either, both] = chevron_ink(*image, expected);
    EXPECT_GE(both * 100, either * 50) << both << " of " << either;

    // where the ink of the text begins in rows 0 ("Eins"), 2 ("Eins B"),
    // 3 ("Zwei") and 4 ("Drei"), right of the chevrons
    const std::array<const EdgeItem*, 5> shown{items[0], items[1], items[2],
                                               items[3], items[5]};
    for (const std::int32_t row : {0, 2, 3, 4}) {
      SCOPED_TRACE(row);
      EXPECT_NEAR(shown.at(static_cast<std::size_t>(row))->left,
                  ink_from(expected, row) - 1, 0.5F);
    }
  }
}

TEST(ListTest, MatchesItsSnapshot) {
  // What is tested: In a window in the macOS look, light and dark side by
  //   side: a list with "Eins" to "Vier", "Zwei" selected, without and with
  //   the focus; an outline list with "Eins" (expanded, its child "Kind"
  //   selected) and "Zwei" (collapsed); a column list with the columns
  //   "Name" (sorted by, ascending) and "Size" and the rows "a" (with a
  //   child, collapsed) and "b", "b" selected; rendered by Skia at scale 1
  //   and 2 against
  //   ListTest_Lists.mac-liquid-glass.{light,dark}.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The snapshot pins the lists as the macOS look draws
  //   them through NewGUI's views.
  Window window({0, 0, 640, 200}, "lists");
  use_mac_look(window);
  Message activated(msg_window_activated);
  EXPECT_TRUE(activated.add_bool("active", true));
  window.dispatch_message(&activated, &window);
  const gfx::extension::Caps caps;
  gfx::Canvas canvas({0, 0, 640, 200});
  for (int scheme = 0; scheme < 2; scheme++) {
    const look::Palette palette = maclook::mac_palette(scheme != 0);
    const float left = static_cast<float>(scheme) * 320.0F;
    canvas.fill_rect({left, 0, left + 320, 200},
                     {.color = palette.get(look::ColorRole::panel_background)});
    const DrawEnvironment environment{.caps = caps,
                                      .palette = palette,
                                      .text = text::TextSystem::get_default(),
                                      .scale = 1};
    const auto record = [&](View* view) {
      canvas.draw_list(view->record_tree(environment),
                       {view->frame().x0, view->frame().y0});
    };
    for (const bool focus : {false, true}) {
      const float x = left + (focus ? 110.0F : 10.0F);
      auto* list = dynamic_cast<widgets::ListView*>(
          window.add_child(std::make_unique<widgets::ListView>(
              gfx::Rect{x, 10, x + 100, 90}, "list")));
      for (const char* name : {"Eins", "Zwei", "Drei", "Vier"}) {
        (void)list->add_item(std::make_unique<widgets::StringItem>(name));
      }
      list->select(1);
      if (focus) {
        list->make_focus(true);
      }
      record(list);
      if (focus) {
        list->make_focus(false);
      }
    }
    auto* outline = dynamic_cast<widgets::OutlineListView*>(
        window.add_child(std::make_unique<widgets::OutlineListView>(
            gfx::Rect{left + 210, 10, left + 310, 90}, "outline")));
    auto one = std::make_unique<widgets::StringItem>("Eins");
    widgets::ListItem* one_item = one.get();
    (void)outline->add_item(std::move(one));
    (void)outline->add_under(std::make_unique<widgets::StringItem>("Kind", 1),
                             one_item);
    auto two = std::make_unique<widgets::StringItem>("Zwei");
    widgets::ListItem* two_item = two.get();
    (void)outline->add_item(std::move(two));
    (void)outline->add_under(std::make_unique<widgets::StringItem>("Kind", 1),
                             two_item);
    outline->collapse(two_item);
    outline->select(1);
    outline->make_focus(true);
    record(outline);
    outline->make_focus(false);
    auto* columns = dynamic_cast<widgets::ColumnListView*>(
        window.add_child(std::make_unique<widgets::ColumnListView>(
            gfx::Rect{left + 10, 100, left + 310, 190}, "columns",
            follow_left_top, ViewFlag::navigable)));
    auto name_column =
        std::make_unique<widgets::StringColumn>("Name", 120.0F, 20.0F, 400.0F);
    widgets::Column* name = name_column.get();
    columns->add_column(std::move(name_column), 0);
    columns->add_column(
        std::make_unique<widgets::StringColumn>("Size", 80.0F, 20.0F, 400.0F),
        1);
    columns->set_sort_column(name, false, true);
    const auto row = [](const char* name) {
      auto made = std::make_unique<widgets::Row>();
      (void)made->set_field(std::make_unique<widgets::StringField>(name), 0);
      return made;
    };
    auto a = row("a");
    widgets::Row* a_row = a.get();
    (void)columns->add_row(std::move(a));
    (void)columns->add_row(row("a1"), a_row);
    auto b = row("b");
    widgets::Row* b_row = b.get();
    (void)columns->add_row(std::move(b));
    columns->add_to_selection(b_row);
    columns->make_focus(true);
    record(columns);
    columns->make_focus(false);
  }
  const gfx::DisplayListRef list = canvas.finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::render_to_image(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    for (const bool dark_half : {false, true}) {
      LIBNGUI_EXPECT_IMAGE_SNAPSHOT(
          maclook_test::scheme_half(
              *image, maclook_test::SchemeSplit::left_right, dark_half),
          "Lists",
          {.look = "mac-liquid-glass",
           .scheme = dark_half ? "dark" : "light",
           .backend = "skia",
           .scale = scale,
           .tolerance = test::Tolerance::anti_aliased()});
    }
  }
}

}  // namespace
