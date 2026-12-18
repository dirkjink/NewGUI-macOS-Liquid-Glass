// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The group box and the separator in the macOS style: draw_group_frame(),
// group_background(), the frame insets of look::FrameType::group and
// draw_border(), as recorded drawing commands, rendered by Skia against the
// reference images of mac-reference/ (docs/mac-look-measurements.md), and as
// widgets::GroupBox and widgets::Separator draw them in a window in the macOS
// look.

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>
#include <support/scheme_half.hpp>

#include <gtest/gtest.h>
#include <libngui/gfx/canvas.hpp>
#include <libngui/gfx/color.hpp>
#include <libngui/gfx/display_list.hpp>
#include <libngui/gfx/dump.hpp>
#include <libngui/gfx/extension/backend.hpp>
#include <libngui/gfx/point.hpp>
#include <libngui/gfx/rect.hpp>
#include <libngui/gfx/skia_backend.hpp>
#include <libngui/interface_defs.hpp>
#include <libngui/layout/group_view.hpp>
#include <libngui/look/control_look.hpp>
#include <libngui/look/look_registry.hpp>
#include <libngui/look/palette.hpp>
#include <libngui/test/gtest.hpp>
#include <libngui/test/image.hpp>
#include <libngui/test/image_compare.hpp>
#include <libngui/test/render.hpp>
#include <libngui/text/text_system.hpp>
#include <libngui/view.hpp>
#include <libngui/widgets/check_box.hpp>
#include <libngui/widgets/group_box.hpp>
#include <libngui/widgets/radio_button.hpp>
#include <libngui/widgets/separator.hpp>
#include <libngui/window.hpp>

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <utility>

namespace {

using namespace ngui;
using namespace maclook_test;

// How often \a what occurs in \a text.
int count(const std::string& text, const std::string& what) {
  int count = 0;
  for (std::size_t at = text.find(what); at != std::string::npos;
       at = text.find(what, at + 1)) {
    count++;
  }
  return count;
}

// \a color in eight bits, opaque.
test::Rgba8 rgb(const gfx::Color& color) {
  const auto byte = [](float value) {
    return static_cast<std::uint8_t>(std::lround(value * 255));
  };
  return {.r = byte(color.r), .g = byte(color.g), .b = byte(color.b), .a = 255};
}

TEST(BoxTest, ABoxIsASurfaceAndASeparatorALine) {
  // What is tested: group_background() light and dark; draw_group_frame() of
  //   a box (all borders), of the content of a tab view (no top border) and
  //   of a box as a horizontal separator (the top border only); draw_border()
  //   plain with the top and bottom border, and without border; the frame
  //   insets of look::FrameType::group.
  // Success criteria: The surface is #F7F7F7 light and #252525 dark. A box
  //   and a tab view's content fill one rounded rectangle, whatever their
  //   borders, and keep their rectangle (no frame); a separator box fills a
  //   line 1 high at its top, a plain border one line per side, both
  //   shrinking the rectangle by it; no border draws nothing. The group's
  //   insets are 6 on every side.
  // Why it matters: widgets::GroupBox and widgets::TabView fill their inside by
  // the surface
  //   NewGUI hands their views (specification 18.11); a box one pixel high
  //   is a separator and must stay a line, and widgets::Separator, the menu bar
  //   and a plain tab view draw their lines with draw_border().
  const auto look = maclook::create_mac_look();
  const look::Palette palette = maclook::mac_palette(false);
  const gfx::Color base = palette.get(look::ColorRole::panel_background);
  const auto recorded = [&](auto draw) {
    gfx::Canvas canvas({0, 0, 120, 60});
    const gfx::extension::Caps caps;
    look::DrawContext context{.canvas = canvas,
                              .caps = caps,
                              .palette = palette,
                              .text = text::TextSystem::get_default(),
                              .scale = 1};
    draw(context);
    return gfx::dump_text(*canvas.finish());
  };

  gfx::Rect box_rect{0, 0, 100, 50};
  const std::string box = recorded([&](look::DrawContext& context) {
    look->draw_group_frame(context, box_rect, base, look::all_borders);
  });
  const std::string tab_content = recorded([&](look::DrawContext& context) {
    gfx::Rect rect{0, 0, 100, 50};
    look->draw_group_frame(
        context, rect, base,
        look::all_borders & ~look::BorderFlags(look::Border::top));
  });
  gfx::Rect separator_rect{0, 10, 100, 12};
  const std::string separator = recorded([&](look::DrawContext& context) {
    look->draw_group_frame(context, separator_rect, base, look::Border::top);
  });
  gfx::Rect border_rect{0, 0, 100, 20};
  const std::string border = recorded([&](look::DrawContext& context) {
    look->draw_border(
        context, border_rect, base, BorderStyle::plain, {},
        look::BorderFlags(look::Border::top) | look::Border::bottom);
  });
  const std::string none = recorded([&](look::DrawContext& context) {
    gfx::Rect rect{0, 0, 100, 20};
    look->draw_border(context, rect, base, BorderStyle::none, {},
                      look::all_borders);
  });

  EXPECT_EQ(look->group_background(palette),
            gfx::Color::from_rgba8(0xF7, 0xF7, 0xF7, 255));
  EXPECT_EQ(look->group_background(maclook::mac_palette(true)),
            gfx::Color::from_rgba8(0x25, 0x25, 0x25, 255));
  EXPECT_EQ(count(box, "FillRRect"), 1) << box;
  EXPECT_EQ(box_rect, (gfx::Rect{0, 0, 100, 50}));
  EXPECT_EQ(count(tab_content, "FillRRect"), 1) << tab_content;
  EXPECT_EQ(count(separator, "FillRect rect=[0 10 100 11]"), 1) << separator;
  EXPECT_EQ(separator_rect, (gfx::Rect{0, 11, 100, 12}));
  EXPECT_EQ(count(border, "FillRect"), 2) << border;
  EXPECT_EQ(border_rect, (gfx::Rect{0, 1, 100, 19}));
  EXPECT_EQ(count(none, "Fill"), 0) << none;
  EXPECT_EQ(look->frame_insets(text::TextSystem::get_default(),
                               look::FrameType::group, {}),
            (look::Insets{6, 6, 6, 6}));
}

TEST(BoxTest, MatchesTheReferenceImages) {
  // What is tested: The box's surface and the separator, light and dark,
  //   rendered by Skia at scale 2 in the size and place of the reference
  //   images of macOS 26 (mac-reference/box.*.2x.png: the frame 160 x 80
  //   at (12, 12), the surface below the title from y = 24;
  //   mac-reference/separator.*.2x.png: a line 120 long at y = 12),
  //   compared pixel by pixel around them except the box's title, which
  //   widgets::GroupBox draws.
  // Success criteria: At least 97 % of the compared pixels are within 6 of
  //   the reference in every component. Measured: box 99.9 % light and
  //   dark (all but 6 and 8 pixels), separator 100 %. The rest lie at the
  //   box's corners, which macOS rounds as a continuous curve and the look
  //   as a circle.
  // Why it matters: The reference images are what the look imitates; this
  //   ties the surface's color and radius and the line's color and width
  //   to them.
  const auto look = maclook::create_mac_look();
  for (const bool dark : {false, true}) {
    const look::Palette palette = maclook::mac_palette(dark);
    const std::string scheme = dark ? ".dark" : ".light";
    const auto render = [&](const test::Image& expected, auto draw) {
      gfx::Canvas canvas(
          {0, 0, to_points(expected.width()), to_points(expected.height())});
      const gfx::extension::Caps caps;
      look::DrawContext context{.canvas = canvas,
                                .caps = caps,
                                .palette = palette,
                                .text = text::TextSystem::get_default(),
                                .scale = 2};
      draw(context);
      gfx::SkiaBackend backend;
      return test::render_to_image(backend, *canvas.finish(), 2,
                                   background_of(expected));
    };
    {
      SCOPED_TRACE("box" + scheme);
      const auto expected = read_reference("box" + scheme + ".2x.png");
      ASSERT_TRUE(expected.has_value()) << expected.error().message;
      const auto image = render(*expected, [&](look::DrawContext& context) {
        gfx::Rect rect{12, 24, 172, 92};
        look->draw_group_frame(context, rect,
                               palette.get(look::ColorRole::panel_background),
                               look::all_borders);
      });
      ASSERT_TRUE(image.has_value()) << image.error().message;
      // the surface and 2 points around it, without the title
      const Agreement agreement =
          compare(*image, *expected, 6, [](std::int32_t x, std::int32_t y) {
            const bool title = y < 48 && x >= 44 && x < 112;
            return x >= 20 && x < 348 && y >= 44 && y < 188 && !title;
          });
      EXPECT_TRUE(agreement.at_least(97))
          << agreement.matching << " of " << agreement.compared;
    }
    {
      SCOPED_TRACE("separator" + scheme);
      const auto expected = read_reference("separator" + scheme + ".2x.png");
      ASSERT_TRUE(expected.has_value()) << expected.error().message;
      const auto image = render(*expected, [&](look::DrawContext& context) {
        gfx::Rect rect{12, 11.5F, 132, 12.5F};
        look->draw_border(context, rect,
                          palette.get(look::ColorRole::panel_background),
                          BorderStyle::plain, {}, look::Border::top);
      });
      ASSERT_TRUE(image.has_value()) << image.error().message;
      // the line and 2 points around it
      const Agreement agreement =
          compare(*image, *expected, 6, [](std::int32_t x, std::int32_t y) {
            return x >= 20 && x < 268 && y >= 19 && y < 29;
          });
      EXPECT_TRUE(agreement.at_least(97))
          << agreement.matching << " of " << agreement.compared;
    }
  }
}

// A panel of 220 x 150 in the window's panel background: a box "Options"
// around a check box and a radio button, below it a separator.
struct Panel {
  explicit Panel(Window& window, float left) {
    view = window.add_child(
        std::make_unique<View>(gfx::Rect{left, 0, left + 220, 150}, "panel",
                               follow_left_top, ViewFlag::will_draw));
    view->set_view_color(look::ColorRole::panel_background);
    box = dynamic_cast<widgets::GroupBox*>(
        view->add_child(std::make_unique<widgets::GroupBox>("box")));
    box->set_label("Options");
    auto group =
        std::make_unique<layout::GroupView>(layout::Orientation::vertical);
    check = group->add_child(
        std::make_unique<widgets::CheckBox>("check", "Check", nullptr));
    (void)group->add_child(
        std::make_unique<widgets::RadioButton>("radio", "Radio", nullptr));
    (void)box->add_child(std::move(group));
    box->move_to({12, 10});
    box->resize_to(196, 100);
    box->layout(true);
    View* separator = view->add_child(
        std::make_unique<widgets::Separator>(layout::Orientation::horizontal));
    separator->move_to({12, 124});
    separator->resize_to(196, 10);
  }

  View* view = nullptr;
  widgets::GroupBox* box = nullptr;
  View* check = nullptr;
};

// The macOS look for \a window.
void use_mac_look(Window& window) {
  static const bool registered =
      maclook::register_mac_look(look::LookRegistry::get_default()).has_value();
  (void)registered;
  ASSERT_TRUE(window.set_control_look(maclook::mac_look_id).has_value());
}

TEST(BoxTest, TheControlsInABoxLieOnItsSurface) {
  // What is tested: A window in the macOS look with a box "Options" around
  //   a check box and a radio button in a group view, recorded with the
  //   light macOS palette and rendered by Skia at scale 1.
  // Success criteria: Inside the check box, at its top left beside the
  //   mark, the picture is the surface (#F7F7F7), not the window's white; left
  //   of the box it is white; the title lies above the surface (the surface
  //   begins below it).
  // Why it matters: The controls fill their background in the panel color;
  //   NewGUI gives the views in a group of the look the surface as that
  //   color (specification 18.11). Without it every control would be a
  //   white rectangle on the gray box.
  Window window({0, 0, 240, 160}, "box");
  use_mac_look(window);
  const Panel panel(window, 0);
  const look::Palette palette = maclook::mac_palette(false);
  const gfx::extension::Caps caps;
  const DrawEnvironment environment{.caps = caps,
                                    .palette = palette,
                                    .text = text::TextSystem::get_default(),
                                    .scale = 1};
  gfx::SkiaBackend backend;
  const auto image =
      test::render_to_image(backend, *panel.view->record_tree(environment), 1);
  ASSERT_TRUE(image.has_value()) << image.error().message;

  // the check box's top left pixel, outside its rounded mark; the panel is
  // at the window's origin
  const gfx::Point in_check = panel.check->convert_to_window(
      gfx::Point{panel.check->bounds().x0, panel.check->bounds().y0});
  const float top = panel.box->frame().y0 + panel.box->top_border_offset();

  EXPECT_EQ(image->at(static_cast<std::int32_t>(in_check.x),
                      static_cast<std::int32_t>(in_check.y)),
            rgb(gfx::Color::from_rgba8(0xF7, 0xF7, 0xF7, 255)));
  EXPECT_EQ(image->at(4, 60),
            rgb(palette.get(look::ColorRole::panel_background)));
  EXPECT_EQ(image->at(110, static_cast<std::int32_t>(top) - 1),
            rgb(palette.get(look::ColorRole::panel_background)));
  EXPECT_EQ(image->at(110, static_cast<std::int32_t>(top) + 1),
            rgb(gfx::Color::from_rgba8(0xF7, 0xF7, 0xF7, 255)));
}

TEST(BoxTest, TheSplitterIsAThinLine) {
  // What is tested: draw_splitter() of a split view side by side (a
  //   splitter 6 x 40 at x = 10) and one above the other (40 x 6 at
  //   y = 10), light and dark, on the surface's color (#F7F7F7 / #252525),
  //   rendered by Skia at scale 1.
  // Success criteria: In the middle of the splitter lies a line of 1 in
  //   the color of the look's lines (look::ColorRole::control_border, #E6E6E6 /
  //   #343434), across the split view's orientation; the rest of the
  //   splitter is the background.
  // Why it matters: macOS's split view has a thin divider. The flat look's
  //   splitter, which the look used before, drew light edges that became a
  //   white bar on a dark page (docs/desktop-test-macos.md, section 7).
  const auto look = maclook::create_mac_look();
  for (const bool dark : {false, true}) {
    SCOPED_TRACE(dark ? "dark" : "light");
    const look::Palette palette = maclook::mac_palette(dark);
    const gfx::Color base = dark
                                ? gfx::Color::from_rgba8(0x25, 0x25, 0x25, 255)
                                : gfx::Color::from_rgba8(0xF7, 0xF7, 0xF7, 255);
    gfx::Canvas canvas({0, 0, 40, 40});
    const gfx::extension::Caps caps;
    look::DrawContext context{.canvas = canvas,
                              .caps = caps,
                              .palette = palette,
                              .text = text::TextSystem::get_default(),
                              .scale = 1};
    canvas.fill_rect({0, 0, 40, 40},
                     {.color = gfx::Color::from_rgba8(255, 0, 0, 255)});
    gfx::Rect across{10, 0, 16, 40};
    look->draw_splitter(context, across, base, layout::Orientation::horizontal,
                        {}, {});
    gfx::Rect down{20, 10, 40, 16};
    look->draw_splitter(context, down, base, layout::Orientation::vertical, {},
                        {});
    gfx::SkiaBackend backend;
    const auto image = test::render_to_image(backend, *canvas.finish(), 1);
    ASSERT_TRUE(image.has_value()) << image.error().message;

    const test::Rgba8 line = rgb(palette.get(look::ColorRole::control_border));
    const test::Rgba8 background = rgb(base);
    for (std::int32_t x = 10; x < 16; x++) {
      EXPECT_EQ(image->at(x, 5), x == 12 ? line : background) << x;
    }
    for (std::int32_t y = 10; y < 16; y++) {
      EXPECT_EQ(image->at(30, y), y == 12 ? line : background) << y;
    }
  }
}

TEST(BoxTest, MatchesItsSnapshot) {
  // What is tested: The panel of the test above, light and dark side by
  //   side, rendered by Skia at scale 1 and 2 against
  //   BoxTest_Boxes.mac-liquid-glass.{light,dark}.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference images show the surface and the line
  //   alone; the snapshot pins the box as widgets::GroupBox lays it out in the
  //   macOS look (title above, the controls on the surface) and the separator
  //   as widgets::Separator draws it.
  Window window({0, 0, 440, 160}, "boxes");
  use_mac_look(window);
  const Panel light(window, 0);
  const Panel dark(window, 220);
  const gfx::extension::Caps caps;
  const look::Palette light_colors = maclook::mac_palette(false);
  const look::Palette dark_colors = maclook::mac_palette(true);
  gfx::Canvas canvas({0, 0, 440, 150});
  canvas.draw_list(
      light.view->record_tree({.caps = caps,
                               .palette = light_colors,
                               .text = text::TextSystem::get_default(),
                               .scale = 1}),
      {0, 0});
  canvas.draw_list(
      dark.view->record_tree({.caps = caps,
                              .palette = dark_colors,
                              .text = text::TextSystem::get_default(),
                              .scale = 1}),
      {220, 0});
  const gfx::DisplayListRef list = canvas.finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::render_to_image(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    for (const bool dark_half : {false, true}) {
      LIBNGUI_EXPECT_IMAGE_SNAPSHOT(
          maclook_test::scheme_half(
              *image, maclook_test::SchemeSplit::left_right, dark_half),
          "Boxes",
          {.look = "mac-liquid-glass",
           .scheme = dark_half ? "dark" : "light",
           .backend = "skia",
           .scale = scale,
           .tolerance = test::Tolerance::anti_aliased()});
    }
  }
}

}  // namespace
