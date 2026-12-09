// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The tab bar in the macOS style, a segmented control centered on the
// content's surface: TabBar(), DrawActiveTab(), DrawInactiveTab(),
// DrawTabFrame() and the label of the selected tab, as recorded drawing
// commands, rendered by Skia against the reference images of mac-reference/
// (docs/mac-look-measurements.md), and as BTabView draws them in a window in
// the macOS look.

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>

#include <gtest/gtest.h>
#include <libngui/ControlLook.hpp>
#include <libngui/FlatLook.hpp>
#include <libngui/InterfaceDefs.hpp>
#include <libngui/LookRegistry.hpp>
#include <libngui/Palette.hpp>
#include <libngui/TabView.hpp>
#include <libngui/TextSystem.hpp>
#include <libngui/View.hpp>
#include <libngui/Window.hpp>
#include <libngui/gfx/Backend.hpp>
#include <libngui/gfx/Canvas.hpp>
#include <libngui/gfx/Color.hpp>
#include <libngui/gfx/DisplayList.hpp>
#include <libngui/gfx/Dump.hpp>
#include <libngui/gfx/Rect.hpp>
#include <libngui/gfx/SkiaBackend.hpp>
#include <libngui/test/GTest.hpp>
#include <libngui/test/Image.hpp>
#include <libngui/test/ImageCompare.hpp>
#include <libngui/test/Render.hpp>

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
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 200, .y1 = 60});
  const gfx::Caps caps;
  const Palette palette = maclook::mac_palette(false);
  DrawContext context{.canvas = canvas,
                      .caps = caps,
                      .palette = palette,
                      .text = TextSystem::Default(),
                      .scale = 1};
  draw(context);
  return gfx::DumpText(*canvas.Finish());
}

TEST(TabTest, TheTabsAreTheSegmentsOfOneControl) {
  // What is tested: TabBar(); three tabs on the top side 50 wide, sharing
  //   a pixel as BTabView places them, the middle one selected; the strip
  //   behind them (DrawTabFrame()); the label of the selected tab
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
  const auto flat = CreateFlatLook();
  const gfx::Color base =
      maclook::mac_palette(false).Get(BColorWhich::PanelBackground);
  const auto tab = [&](std::int32_t index) {
    return recorded([&](DrawContext& context) {
      const float left = static_cast<float>(index) * 50.0F;
      gfx::Rect rect{.x0 = left, .y0 = 0, .x1 = left + 51, .y1 = 24};
      if (index == 1) {
        look->DrawActiveTab(context, rect, base, {}, kAllBorders, Border::Top,
                            index, 1, 0, 2);
      } else {
        look->DrawInactiveTab(context, rect, base, {}, kAllBorders, Border::Top,
                              index, 1, 0, 2);
      }
    });
  };
  const std::string strip = recorded([&](DrawContext& context) {
    gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 200, .y1 = 24};
    look->DrawTabFrame(context, rect, base, {}, kAllBorders,
                       BBorderStyle::Fancy, Border::Top);
  });
  const gfx::Color black{.r = 0, .g = 0, .b = 0, .a = 1};
  const gfx::Color white{.r = 1, .g = 1, .b = 1, .a = 1};
  const BAlignment center{.horizontal = BHorizontalAlignment::Center,
                          .vertical = BVerticalAlignment::Middle};
  const auto label = [&](const ControlLook& drawing, ControlStateFlags flags,
                         const gfx::Color& color) {
    return recorded([&](DrawContext& context) {
      drawing.DrawLabel(context, "Two",
                        {.x0 = 50, .y0 = 0, .x1 = 101, .y1 = 24}, base, flags,
                        center, &color);
    });
  };

  EXPECT_EQ(look->TabBar(),
            (TabBarLayout{.centered = true, .overContent = true}));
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
  EXPECT_EQ(label(*look, ControlState::Activated, black),
            label(*flat, ControlState::Activated, white));
  const ControlStateFlags checked =
      ControlState::Activated | ControlState::IsControl;
  EXPECT_EQ(label(*look, checked, black), label(*flat, checked, black));
}

// \a expected, with its translucent pixels (the track, which macOS leaves
// transparent in the reference) over \a background above \a surface_top and
// over \a surface below it, opaque.
test::Image opaque(const test::Image& expected, const gfx::Color& background,
                   const gfx::Color& surface, std::int32_t surface_top) {
  test::Image image = expected;
  for (std::int32_t y = 0; y < image.Height(); y++) {
    const gfx::Color& under = y < surface_top ? background : surface;
    for (std::int32_t x = 0; x < image.Width(); x++) {
      const test::Rgba8 pixel = image.At(x, y);
      const float alpha = static_cast<float>(pixel.a) / 255.0F;
      const auto over = [alpha](std::uint8_t color, float beneath) {
        return static_cast<std::uint8_t>(
            std::lround((alpha * static_cast<float>(color)) +
                        ((1 - alpha) * beneath * 255)));
      };
      image.Set(x, y,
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
  //   41, over the pages' frame (DrawTabContentFrame()) from (19, 28) to
  //   (225, 102)), compared pixel by pixel in the bar and 2 points around
  //   it, except the labels, which BTab draws, and in the pages' frame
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
    const Palette palette = maclook::mac_palette(dark);
    const std::optional<gfx::Color> group = look->GroupBackground(palette);
    ASSERT_TRUE(group.has_value());
    // NOLINTNEXTLINE(bugprone-unchecked-optional-access): asserted above
    const gfx::Color surface = *group;
    const test::Image expected =
        opaque(*read, background_of(*read), surface, 56);
    gfx::Canvas canvas({.x0 = 0,
                        .y0 = 0,
                        .x1 = to_points(expected.Width()),
                        .y1 = to_points(expected.Height())});
    const gfx::Caps caps;
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 2};
    const gfx::Color base = palette.Get(BColorWhich::PanelBackground);
    gfx::Rect content{.x0 = 19, .y0 = 28, .x1 = 225, .y1 = 102};
    look->DrawTabContentFrame(context, content, base, kAllBorders);
    // BTabView's tabs share a pixel (1 point here) with the next
    gfx::Rect one{.x0 = 42, .y0 = 17, .x1 = 93, .y1 = 41};
    gfx::Rect two{.x0 = 92, .y0 = 17, .x1 = 142.5F, .y1 = 41};
    gfx::Rect three{.x0 = 141.5F, .y0 = 17, .x1 = 202, .y1 = 41};
    look->DrawInactiveTab(context, one, base, {}, kAllBorders, Border::Top, 0,
                          1, 0, 2);
    look->DrawActiveTab(context, two, base, {}, kAllBorders, Border::Top, 1, 1,
                        0, 2);
    look->DrawInactiveTab(context, three, base, {}, kAllBorders, Border::Top, 2,
                          1, 0, 2);
    gfx::SkiaBackend backend;
    const auto image =
        test::RenderToImage(backend, *canvas.Finish(), 2, background_of(*read));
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
BTabView* add_tabs(BWindow& window, float left) {
  auto* tabs =
      dynamic_cast<BTabView*>(window.AddChild(std::make_unique<BTabView>(
          gfx::Rect{.x0 = left, .y0 = 0, .x1 = left + 220, .y1 = 110}, "tabs",
          BButtonWidth::FromWidest)));
  for (const char* label : {"One", "Two", "Three"}) {
    auto tab = std::make_unique<BTab>();
    tab->SetLabel(label);
    tabs->AddTab(std::make_unique<BView>(label, BViewFlag::WillDraw),
                 std::move(tab));
  }
  tabs->Select(1);
  return tabs;
}

// The macOS look for \a window.
void use_mac_look(BWindow& window) {
  static const bool registered =
      maclook::register_mac_look(LookRegistry::Default());
  (void)registered;
  ASSERT_TRUE(window.SetControlLook(maclook::mac_look_id).has_value());
}

TEST(TabTest, MatchesItsSnapshot) {
  // What is tested: A tab view with three tabs, the second selected, in a
  //   window in the macOS look, light and dark side by side, rendered by
  //   Skia at scale 1 and 2 against
  //   TabTest_Tabs.mac-liquid-glass.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference image shows the bar alone; the snapshot
  //   pins the tab view as BTabView lays it out in the macOS look: the
  //   segments centered on the top edge of the content's surface, which
  //   runs through their middle.
  BWindow window({.x0 = 0, .y0 = 0, .x1 = 440, .y1 = 110}, "tabs");
  use_mac_look(window);
  BTabView* light = add_tabs(window, 0);
  BTabView* dark = add_tabs(window, 220);
  const gfx::Caps caps;
  const Palette light_colors = maclook::mac_palette(false);
  const Palette dark_colors = maclook::mac_palette(true);
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 440, .y1 = 110});
  canvas.FillRect({.x0 = 0, .y0 = 0, .x1 = 220, .y1 = 110},
                  {.color = light_colors.Get(BColorWhich::PanelBackground)});
  canvas.FillRect({.x0 = 220, .y0 = 0, .x1 = 440, .y1 = 110},
                  {.color = dark_colors.Get(BColorWhich::PanelBackground)});
  canvas.DrawList(light->RecordTree({.caps = caps,
                                     .palette = light_colors,
                                     .text = TextSystem::Default(),
                                     .scale = 1}),
                  {.x = 0, .y = 0});
  canvas.DrawList(dark->RecordTree({.caps = caps,
                                    .palette = dark_colors,
                                    .text = TextSystem::Default(),
                                    .scale = 1}),
                  {.x = 220, .y = 0});
  const gfx::DisplayListRef list = canvas.Finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::RenderToImage(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    EXPECT_IMAGE_SNAPSHOT(*image, "Tabs",
                          {.look = "mac-liquid-glass",
                           .backend = "skia",
                           .scale = scale,
                           .tolerance = test::Tolerance::AntiAliased()});
  }
}

}  // namespace
