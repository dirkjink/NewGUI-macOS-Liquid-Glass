// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The tab bar in the macOS style, a segmented control centered on the
// content's surface: tab_bar(), draw_active_tab(), draw_inactive_tab(),
// draw_tab_frame() and the label of the selected tab, as recorded drawing
// commands, rendered by Skia against the reference images of mac-reference/
// (docs/mac-look-measurements.md), and as widgets::TabView draws them in a
// window in the macOS look.

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>
#include <support/scheme_half.hpp>

#include <gtest/gtest.h>
#include <libngui/gfx/canvas.hpp>
#include <libngui/gfx/color.hpp>
#include <libngui/gfx/display_list.hpp>
#include <libngui/gfx/dump.hpp>
#include <libngui/gfx/extension/backend.hpp>
#include <libngui/gfx/rect.hpp>
#include <libngui/gfx/skia_backend.hpp>
#include <libngui/interface_defs.hpp>
#include <libngui/look/control_look.hpp>
#include <libngui/look/flat_look.hpp>
#include <libngui/look/look_registry.hpp>
#include <libngui/look/palette.hpp>
#include <libngui/test/gtest.hpp>
#include <libngui/test/image.hpp>
#include <libngui/test/image_compare.hpp>
#include <libngui/test/render.hpp>
#include <libngui/text/text_system.hpp>
#include <libngui/view.hpp>
#include <libngui/widgets/tab_view.hpp>
#include <libngui/window.hpp>

#include <cmath>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <utility>

namespace {

using namespace ngui;
using namespace maclook_test;

// What \a draw records on a canvas of 200 x 60 with the light macOS palette.
template <typename Draw>
std::string recorded(Draw draw) {
  gfx::Canvas canvas({0, 0, 200, 60});
  const gfx::extension::Caps caps;
  const look::Palette palette = maclook::mac_palette(false);
  look::DrawContext context{.canvas = canvas,
                            .caps = caps,
                            .palette = palette,
                            .text = text::TextSystem::get_default(),
                            .scale = 1};
  draw(context);
  return gfx::dump_text(*canvas.finish());
}

TEST(TabTest, TheTabsAreTheSegmentsOfOneControl) {
  // What is tested: tab_bar(); three tabs on the top side 50 wide, sharing
  //   a pixel as widgets::TabView places them, the middle one selected; the
  //   strip behind them (draw_tab_frame()); the label of the selected tab
  //   (activated, not a control) and of a checked check box (activated, a
  //   control), with the label color black, against the flat look's in
  //   white and black.
  // Success criteria: The look centers the tabs and runs the content's
  //   border through them. Each tab fills its segment of the track, the
  //   shared pixel left to the next: the first rounded on the left, the
  //   last on the right, the middle one square; the selected tab fills the
  //   accent over it, rounded all round. The strip draws nothing. The
  //   selected tab's label is white, the check box's stays black.
  // Why it matters: macOS draws the tabs as one segmented control; a
  //   track drawn twice where tabs meet would show as a darker line, as it
  //   is translucent. The label is white on the accent only for the tab.
  const auto look = maclook::create_mac_look();
  const auto flat = look::create_flat_look();
  const gfx::Color base =
      maclook::mac_palette(false).get(look::ColorRole::panel_background);
  const auto tab = [&](std::int32_t index) {
    return recorded([&](look::DrawContext& context) {
      const float left = static_cast<float>(index) * 50.0F;
      gfx::Rect rect{left, 0, left + 51, 24};
      if (index == 1) {
        look->draw_active_tab(context, rect, base, {}, look::all_borders,
                              look::Border::top, index, 1, 0, 2);
      } else {
        look->draw_inactive_tab(context, rect, base, {}, look::all_borders,
                                look::Border::top, index, 1, 0, 2);
      }
    });
  };
  const std::string strip = recorded([&](look::DrawContext& context) {
    gfx::Rect rect{0, 0, 200, 24};
    look->draw_tab_frame(context, rect, base, {}, look::all_borders,
                         BorderStyle::fancy, look::Border::top);
  });
  const gfx::Color black{0, 0, 0, 1};
  const gfx::Color white{1, 1, 1, 1};
  const layout::Alignment center{
      .horizontal = layout::HorizontalAlignment::center,
      .vertical = layout::VerticalAlignment::middle};
  const auto label = [&](const look::ControlLook& drawing,
                         look::ControlStateFlags flags,
                         const gfx::Color& color) {
    return recorded([&](look::DrawContext& context) {
      drawing.draw_label(context, "Two", {50, 0, 101, 24}, base, flags, center,
                         &color);
    });
  };

  EXPECT_EQ(look->tab_bar(),
            (look::TabBarLayout{.centered = true, .over_content = true}));
  EXPECT_NE(tab(0).find("FillRRect rrect=[0 0 50 24] radii=(6 0 0 6)"),
            std::string::npos)
      << tab(0);
  EXPECT_NE(tab(1).find("FillRRect rrect=[50 0 100 24] radii=(0 0 0 0)"),
            std::string::npos)
      << tab(1);
  EXPECT_NE(tab(1).find("FillRRect rrect=[50 0 100 24] radii=(6 6 6 6)"),
            std::string::npos)
      << tab(1);
  EXPECT_NE(tab(2).find("FillRRect rrect=[100 0 151 24] radii=(0 6 6 0)"),
            std::string::npos)
      << tab(2);
  EXPECT_EQ(strip.find("Fill"), std::string::npos) << strip;
  EXPECT_EQ(label(*look, look::ControlState::activated, black),
            label(*flat, look::ControlState::activated, white));
  const look::ControlStateFlags checked =
      look::ControlState::activated | look::ControlState::is_control;
  EXPECT_EQ(label(*look, checked, black), label(*flat, checked, black));
}

// \a expected, with its translucent pixels (the track, which macOS leaves
// transparent in the reference) over \a background above \a surface_top and
// over \a surface below it, opaque.
test::Image opaque(const test::Image& expected, const gfx::Color& background,
                   const gfx::Color& surface, std::int32_t surface_top) {
  test::Image image = expected;
  for (std::int32_t y = 0; y < image.height(); y++) {
    const gfx::Color& under = y < surface_top ? background : surface;
    for (std::int32_t x = 0; x < image.width(); x++) {
      const test::Rgba8 pixel = image.at(x, y);
      const float alpha = static_cast<float>(pixel.a) / 255.0F;
      const auto over = [alpha](std::uint8_t color, float beneath) {
        return static_cast<std::uint8_t>(
            std::lround((alpha * static_cast<float>(color)) +
                        ((1 - alpha) * beneath * 255)));
      };
      image.set(x, y,
                {.r = over(pixel.r, under.r),
                 .g = over(pixel.g, under.g),
                 .b = over(pixel.b, under.b),
                 .a = 255});
    }
  }
  return image;
}

TEST(TabTest, MatchesTheReferenceImages) {
  // What is tested: The tab bar of macOS 26's tab view, light and dark,
  //   rendered by Skia at scale 2 in the size and place of the reference
  //   images (mac-reference/tabs.*.2x.png: the segments "One", "Two"
  //   (selected) and "Three" from x = 42, 92, 141.5 to 202, from y = 17 to
  //   41, over the pages' frame (draw_tab_content_frame()) from (19, 28) to
  //   (225, 102)), compared pixel by pixel in the bar and 2 points around
  //   it, except the labels, which widgets::Tab draws, and in the pages' frame
  //   below the bar. The translucent track of the reference is put over the
  //   window and the surface first.
  // Success criteria: At least 97 % of the compared pixels are within 6 of
  //   the reference in every component, in each part. Measured: bar 98.85 %
  //   light and 98.17 % dark, the rest the ends of the bar and of the selected
  //   segment, which macOS rounds as continuous curves; pages 99.9 % (all
  //   but 2 and 11 pixels at the corners).
  // Why it matters: The reference images are what the look imitates; this
  //   ties the track's translucency, the accent, the radii and the pages'
  //   edge to them.
  const auto look = maclook::create_mac_look();
  for (const bool dark : {false, true}) {
    const std::string file =
        std::string("tabs") + (dark ? ".dark" : ".light") + ".2x.png";
    SCOPED_TRACE(file);
    const auto read = read_reference(file);
    ASSERT_TRUE(read.has_value()) << read.error().message;
    const look::Palette palette = maclook::mac_palette(dark);
    const std::optional<gfx::Color> group = look->group_background(palette);
    ASSERT_TRUE(group.has_value());
    // NOLINTNEXTLINE(bugprone-unchecked-optional-access): asserted above
    const gfx::Color surface = *group;
    const test::Image expected =
        opaque(*read, background_of(*read), surface, 56);
    gfx::Canvas canvas(
        {0, 0, to_points(expected.width()), to_points(expected.height())});
    const gfx::extension::Caps caps;
    look::DrawContext context{.canvas = canvas,
                              .caps = caps,
                              .palette = palette,
                              .text = text::TextSystem::get_default(),
                              .scale = 2};
    const gfx::Color base = palette.get(look::ColorRole::panel_background);
    gfx::Rect content{19, 28, 225, 102};
    look->draw_tab_content_frame(context, content, base, look::all_borders);
    // widgets::TabView's tabs share a pixel (1 point here) with the next
    gfx::Rect one{42, 17, 93, 41};
    gfx::Rect two{92, 17, 142.5F, 41};
    gfx::Rect three{141.5F, 17, 202, 41};
    look->draw_inactive_tab(context, one, base, {}, look::all_borders,
                            look::Border::top, 0, 1, 0, 2);
    look->draw_active_tab(context, two, base, {}, look::all_borders,
                          look::Border::top, 1, 1, 0, 2);
    look->draw_inactive_tab(context, three, base, {}, look::all_borders,
                            look::Border::top, 2, 1, 0, 2);
    gfx::SkiaBackend backend;
    const auto image = test::render_to_image(backend, *canvas.finish(), 2,
                                             background_of(*read));
    ASSERT_TRUE(image.has_value()) << image.error().message;

    // the bar and 2 points around it, without the labels
    const Agreement agreement =
        compare(*image, expected, 6, [](std::int32_t x, std::int32_t y) {
          const bool labels = y >= 44 && y < 72 &&
                              ((x >= 106 && x < 160) || (x >= 207 && x < 260) ||
                               (x >= 306 && x < 382));
          return x >= 80 && x < 408 && y >= 30 && y < 86 && !labels;
        });
    EXPECT_TRUE(agreement.at_least(97))
        << agreement.matching << " of " << agreement.compared;

    // the pages' frame below the bar and 2 points around it
    const Agreement pages =
        compare(*image, expected, 6, [](std::int32_t x, std::int32_t y) {
          return x >= 34 && x < 453 && y >= 86 && y < 207;
        });
    EXPECT_TRUE(pages.at_least(97))
        << pages.matching << " of " << pages.compared;
  }
}

// A tab view of 220 x 110 with the tabs "One", "Two" and "Three", each as
// wide as the widest (as a tab view for a layout has them), the second
// selected, at \a left in \a window.
widgets::TabView* add_tabs(Window& window, float left) {
  auto* tabs = dynamic_cast<widgets::TabView*>(window.add_child(
      std::make_unique<widgets::TabView>(gfx::Rect{left, 0, left + 220, 110},
                                         "tabs", ButtonWidth::from_widest)));
  for (const char* label : {"One", "Two", "Three"}) {
    auto tab = std::make_unique<widgets::Tab>();
    tab->set_label(label);
    tabs->add_tab(std::make_unique<View>(label, ViewFlag::will_draw),
                  std::move(tab));
  }
  tabs->select(1);
  return tabs;
}

// The macOS look for \a window.
void use_mac_look(Window& window) {
  static const bool registered =
      maclook::register_mac_look(look::LookRegistry::get_default()).has_value();
  (void)registered;
  ASSERT_TRUE(window.set_control_look(maclook::mac_look_id).has_value());
}

TEST(TabTest, MatchesItsSnapshot) {
  // What is tested: A tab view with three tabs, the second selected, in a
  //   window in the macOS look, light and dark side by side, rendered by
  //   Skia at scale 1 and 2 against
  //   TabTest_Tabs.mac-liquid-glass.{light,dark}.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference image shows the bar alone; the snapshot
  //   pins the tab view as widgets::TabView lays it out in the macOS look: the
  //   segments centered on the top edge of the content's surface, which
  //   runs through their middle.
  Window window({0, 0, 440, 110}, "tabs");
  use_mac_look(window);
  widgets::TabView* light = add_tabs(window, 0);
  widgets::TabView* dark = add_tabs(window, 220);
  const gfx::extension::Caps caps;
  const look::Palette light_colors = maclook::mac_palette(false);
  const look::Palette dark_colors = maclook::mac_palette(true);
  gfx::Canvas canvas({0, 0, 440, 110});
  canvas.fill_rect(
      {0, 0, 220, 110},
      {.color = light_colors.get(look::ColorRole::panel_background)});
  canvas.fill_rect(
      {220, 0, 440, 110},
      {.color = dark_colors.get(look::ColorRole::panel_background)});
  canvas.draw_list(light->record_tree({.caps = caps,
                                       .palette = light_colors,
                                       .text = text::TextSystem::get_default(),
                                       .scale = 1}),
                   {0, 0});
  canvas.draw_list(dark->record_tree({.caps = caps,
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
          "Tabs",
          {.look = "mac-liquid-glass",
           .scheme = dark_half ? "dark" : "light",
           .backend = "skia",
           .scale = scale,
           .tolerance = test::Tolerance::anti_aliased()});
    }
  }
}

}  // namespace
