// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The open menu in the macOS style: MenuCornerRadius(), DrawMenuBackground()
// and DrawMenuItemBackground(), as recorded drawing commands and rendered by
// Skia against the reference images of mac-reference/
// (docs/mac-look-measurements.md).

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>

#include <gtest/gtest.h>
#include <libngui/ControlLook.hpp>
#include <libngui/Material.hpp>
#include <libngui/Palette.hpp>
#include <libngui/TextSystem.hpp>
#include <libngui/gfx/Backend.hpp>
#include <libngui/gfx/Canvas.hpp>
#include <libngui/gfx/Color.hpp>
#include <libngui/gfx/DisplayList.hpp>
#include <libngui/gfx/Dump.hpp>
#include <libngui/gfx/Point.hpp>
#include <libngui/gfx/Rect.hpp>
#include <libngui/gfx/SkiaBackend.hpp>
#include <libngui/test/GTest.hpp>
#include <libngui/test/Image.hpp>
#include <libngui/test/ImageCompare.hpp>
#include <libngui/test/Render.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>

namespace {

using namespace ngui;
using namespace maclook_test;

TEST(MenuTest, TheMenuIsRoundedAndItsSelectionToo) {
  // What is tested: MenuCornerRadius(); DrawMenuBackground() of a menu of
  //   135 x 117, light and dark; DrawMenuItemBackground() of a row of 24
  //   activated (the selected item) and not.
  // Success criteria: The menu's corners are rounded 13; its background is
  //   the menu color in a rounded rectangle inside a line of 0.5, and the
  //   rectangle shrinks by 1. The edge is that line (black at 20 % light,
  //   #060706 dark) and a highlight inside it, light white 0.5 wide, dark
  //   white at 28 % 1 wide (mac-reference/screenshots/menu.light.png,
  //   menu-dark.png): two rings each. The selected row is a
  //   rounded rectangle of 7, 5 in from the menu's sides, in the selection
  //   color; a row that is not selected draws nothing.
  // Why it matters: macOS rounds its menus and their selected row; NewGUI
  //   rounds the menu's popup by MenuCornerRadius() (specification 18.16).
  const auto look = maclook::create_mac_look();
  const Palette palette = maclook::mac_palette(false);
  const Palette dark_palette = maclook::mac_palette(true);
  const auto recorded = [&](auto draw, const Palette& in) {
    gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 140, .y1 = 120});
    const gfx::Caps caps;
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = in,
                        .text = TextSystem::Default(),
                        .scale = 1};
    draw(context);
    return gfx::DumpText(*canvas.Finish());
  };
  gfx::Rect menu{.x0 = 0, .y0 = 0, .x1 = 135, .y1 = 117};
  const std::string background = recorded(
      [&](DrawContext& context) {
        look->DrawMenuBackground(context, menu, {}, {}, kAllBorders);
      },
      palette);
  gfx::Rect dark_menu{.x0 = 0, .y0 = 0, .x1 = 135, .y1 = 117};
  const std::string dark_background = recorded(
      [&](DrawContext& context) {
        look->DrawMenuBackground(context, dark_menu, {}, {}, kAllBorders);
      },
      dark_palette);
  const auto count = [](const std::string& dump, const std::string& what) {
    int found = 0;
    for (std::size_t at = dump.find(what); at != std::string::npos;
         at = dump.find(what, at + 1)) {
      found++;
    }
    return found;
  };
  const std::string selected = recorded(
      [&](DrawContext& context) {
        gfx::Rect row{.x0 = 0, .y0 = 29, .x1 = 135, .y1 = 53};
        look->DrawMenuItemBackground(context, row, {}, ControlState::Activated,
                                     kAllBorders);
      },
      palette);
  const std::string plain = recorded(
      [&](DrawContext& context) {
        gfx::Rect row{.x0 = 0, .y0 = 29, .x1 = 135, .y1 = 53};
        look->DrawMenuItemBackground(context, row, {}, {}, kAllBorders);
      },
      palette);

  EXPECT_EQ(look->MenuCornerRadius(), 13);
  EXPECT_NE(
      background.find(
          "FillRRect rrect=[0.5 0.5 134.5 116.5] radii=(12.5 12.5 12.5 12.5)"),
      std::string::npos)
      << background;
  EXPECT_EQ(count(background, "FillRing"), 2) << background;
  EXPECT_NE(background.find("[1 1 134 116] radii=(12 12 12 12)"),
            std::string::npos)
      << background;
  EXPECT_EQ(count(dark_background, "FillRing"), 2) << dark_background;
  EXPECT_NE(
      dark_background.find("[1.5 1.5 133.5 115.5] radii=(11.5 11.5 11.5 11.5)"),
      std::string::npos)
      << dark_background;
  EXPECT_EQ(menu, (gfx::Rect{1, 1, 134, 116}));
  EXPECT_EQ(dark_menu, menu);
  EXPECT_NE(selected.find("FillRRect rrect=[5 29 130 53] radii=(7 7 7 7)"),
            std::string::npos)
      << selected;
  EXPECT_EQ(plain.find("Fill"), std::string::npos) << plain;
}

TEST(MenuTest, OverAMaterialTheTintAndTheEdgeAreDrawn) {
  // What is tested: MaterialTint() for a menu (the only material), light
  //   and dark; DrawMenuBackground() of a menu of 135 x 117, light and
  //   dark, with DrawContext::materials (the window system draws macOS's
  //   material behind the menu, NewGUI specification 18.20).
  // Success criteria: A menu wants a material, tinted black at 3 % light
  //   and white at 4 % dark (desktop-glas2-nativ.*.png against
  //   desktop-glas2-glass.*.png). Over it the background is that tint
  //   inside the line, not the menu color, and the edge as without a
  //   material (two rings); the rectangle still shrinks by 1.
  // Why it matters: macOS's menus are its material, which blurs what lies
  //   behind them; an opaque fill of the look would hide it, and without
  //   the tint the glass is lighter (light) or darker (dark) than macOS's
  //   menus.
  const auto look = maclook::create_mac_look();
  const auto recorded = [&](gfx::Rect& menu, bool dark) {
    const Palette palette = maclook::mac_palette(dark);
    gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 140, .y1 = 120});
    const gfx::Caps caps;
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 1,
                        .font = nullptr,
                        .materials = true};
    look->DrawMenuBackground(context, menu, {}, {}, kAllBorders);
    return gfx::DumpText(*canvas.Finish());
  };
  const auto count = [](const std::string& dump, const std::string& what) {
    int found = 0;
    for (std::size_t at = dump.find(what); at != std::string::npos;
         at = dump.find(what, at + 1)) {
      found++;
    }
    return found;
  };
  gfx::Rect menu{.x0 = 0, .y0 = 0, .x1 = 135, .y1 = 117};
  const std::string light = recorded(menu, false);
  gfx::Rect dark_menu{.x0 = 0, .y0 = 0, .x1 = 135, .y1 = 117};
  const std::string dark = recorded(dark_menu, true);

  const std::optional<gfx::Color> tint =
      look->MaterialTint(Material::Menu, maclook::mac_palette(false));
  const std::optional<gfx::Color> dark_tint =
      look->MaterialTint(Material::Menu, maclook::mac_palette(true));
  ASSERT_TRUE(tint.has_value());
  ASSERT_TRUE(dark_tint.has_value());
  // NOLINTNEXTLINE(bugprone-unchecked-optional-access): asserted above
  EXPECT_EQ(*tint, (gfx::Color{0, 0, 0, 0.03F}));
  // NOLINTNEXTLINE(bugprone-unchecked-optional-access): asserted above
  EXPECT_EQ(*dark_tint, (gfx::Color{1, 1, 1, 0.04F}));
  EXPECT_NE(
      light.find(
          "FillRRect rrect=[0.5 0.5 134.5 116.5] radii=(12.5 12.5 12.5 12.5) "
          "color=(0 0 0 0.03)"),
      std::string::npos)
      << light;
  EXPECT_EQ(count(light, "FillRing"), 2) << light;
  EXPECT_NE(
      dark.find(
          "FillRRect rrect=[0.5 0.5 134.5 116.5] radii=(12.5 12.5 12.5 12.5) "
          "color=(1 1 1 0.04)"),
      std::string::npos)
      << dark;
  EXPECT_EQ(count(dark, "FillRing"), 2) << dark;
  EXPECT_EQ(count(light, "FillRRect"), 1) << light;
  EXPECT_EQ(count(dark, "FillRRect"), 1) << dark;
  EXPECT_EQ(menu, (gfx::Rect{1, 1, 134, 116}));
  EXPECT_EQ(dark_menu, menu);
}

TEST(MenuTest, OverAMaterialItsShadowStaysBesideIt) {
  // What is tested: DrawMenuShadow() of a menu of 140 x 94 at (20, 16),
  //   light and dark, with and without DrawContext::materials, rendered by
  //   Skia at scale 2 on transparent.
  // Success criteria: With materials nothing is drawn on the menu (every
  //   pixel inside its rounded rectangle, 1 in from its edge, stays
  //   transparent); beside it, 2 and 8 out from the middle of each side,
  //   the shadow is as without materials (alpha within 2 of 255).
  // Why it matters: The menu is macOS's glass then (NewGUI specification
  //   18.20); the shadow under it would show through, but beside it, it
  //   is macOS's menu shadow as measured.
  const auto look = maclook::create_mac_look();
  const gfx::Rect menu{.x0 = 20, .y0 = 16, .x1 = 160, .y1 = 110};
  for (const bool dark : {false, true}) {
    SCOPED_TRACE(dark ? "dark" : "light");
    const Palette palette = maclook::mac_palette(dark);
    const auto rendered = [&](bool materials) {
      gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 180, .y1 = 140});
      const gfx::Caps caps;
      DrawContext context{.canvas = canvas,
                          .caps = caps,
                          .palette = palette,
                          .text = TextSystem::Default(),
                          .scale = 2,
                          .font = nullptr,
                          .materials = materials};
      look->DrawMenuShadow(context, menu);
      gfx::SkiaBackend backend;
      return test::RenderToImage(backend, *canvas.Finish(), 2,
                                 gfx::Color{.r = 0, .g = 0, .b = 0, .a = 0});
    };
    const auto beside = rendered(true);
    const auto under = rendered(false);
    ASSERT_TRUE(beside.has_value()) << beside.error().message;
    ASSERT_TRUE(under.has_value()) << under.error().message;

    // inside the menu's rounded rectangle of 13, 1 in
    int drawn_on = 0;
    for (std::int32_t y = 0; y < beside->Height(); y++) {
      for (std::int32_t x = 0; x < beside->Width(); x++) {
        const float px = (static_cast<float>(x) + 0.5F) / 2;
        const float py = (static_cast<float>(y) + 0.5F) / 2;
        const float r = 12;
        const float cx = std::clamp(px, menu.x0 + 1 + r, menu.x1 - 1 - r);
        const float cy = std::clamp(py, menu.y0 + 1 + r, menu.y1 - 1 - r);
        const float dx = px - cx;
        const float dy = py - cy;
        const bool inside = px > menu.x0 + 1 && px < menu.x1 - 1 &&
                            py > menu.y0 + 1 && py < menu.y1 - 1 &&
                            dx * dx + dy * dy <= r * r;
        if (inside && beside->At(x, y).a != 0) {
          drawn_on++;
        }
      }
    }
    EXPECT_EQ(drawn_on, 0);
    const float mid_x = (menu.x0 + menu.x1) / 2;
    const float mid_y = (menu.y0 + menu.y1) / 2;
    for (const float out : {2.0F, 8.0F}) {
      const auto points =
          std::to_array<gfx::Point>({{.x = mid_x, .y = menu.y0 - out},
                                     {.x = mid_x, .y = menu.y1 + out},
                                     {.x = menu.x0 - out, .y = mid_y},
                                     {.x = menu.x1 + out, .y = mid_y}});
      for (const gfx::Point& point : points) {
        const auto x = static_cast<std::int32_t>(point.x * 2);
        const auto y = static_cast<std::int32_t>(point.y * 2);
        EXPECT_NEAR(beside->At(x, y).a, under->At(x, y).a, 2)
            << "at (" << point.x << ", " << point.y << ")";
      }
    }
  }
}

TEST(MenuTest, TheSelectedRowMatchesTheReferenceImages) {
  // What is tested: The selected row "Second" of macOS 26's menu
  //   (mac-reference/menu.*.2x.png: a menu of 135 x 117, the row from
  //   y = 29 to 53), light and dark, rendered by Skia at scale 2, compared
  //   in the row and 2 points around it except its label and shortcut,
  //   which the menu item draws; the reference, transparent beside the
  //   row, put over white first.
  // Success criteria: At least 97 % of the compared pixels are within 6 of
  //   the reference in every component. Measured: 98.6 % light and dark;
  //   the rest are the row's rounded ends, which macOS rounds as a
  //   continuous curve.
  // Why it matters: The reference images are what the look imitates; this
  //   ties the selection's place, radius and color to them.
  const auto look = maclook::create_mac_look();
  for (const bool dark : {false, true}) {
    const std::string file =
        std::string("menu") + (dark ? ".dark" : ".light") + ".2x.png";
    SCOPED_TRACE(file);
    const auto expected = read_reference(file);
    ASSERT_TRUE(expected.has_value()) << expected.error().message;
    const Palette palette = maclook::mac_palette(dark);
    gfx::Canvas canvas({.x0 = 0,
                        .y0 = 0,
                        .x1 = to_points(expected->Width()),
                        .y1 = to_points(expected->Height())});
    const gfx::Caps caps;
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 2};
    gfx::Rect row{.x0 = 0, .y0 = 29, .x1 = 135, .y1 = 53};
    look->DrawMenuItemBackground(context, row, {}, ControlState::Activated,
                                 kAllBorders);
    gfx::SkiaBackend backend;
    // the reference is transparent beside the row: both over white
    const auto image = test::RenderToImage(backend, *canvas.Finish(), 2,
                                           {.r = 1, .g = 1, .b = 1, .a = 1});
    ASSERT_TRUE(image.has_value()) << image.error().message;
    test::Image over_white = *expected;
    for (std::int32_t y = 0; y < over_white.Height(); y++) {
      for (std::int32_t x = 0; x < over_white.Width(); x++) {
        const test::Rgba8 pixel = over_white.At(x, y);
        const auto over = [&pixel](std::uint8_t color) {
          return static_cast<std::uint8_t>(
              (color * pixel.a + 255 * (255 - pixel.a)) / 255);
        };
        over_white.Set(x, y,
                       {.r = over(pixel.r),
                        .g = over(pixel.g),
                        .b = over(pixel.b),
                        .a = 255});
      }
    }

    const Agreement agreement =
        compare(*image, over_white, 6, [](std::int32_t x, std::int32_t y) {
          const bool label = x >= 30 && x < 250 && y >= 60 && y < 104;
          return y >= 54 && y < 110 && !label;
        });
    EXPECT_TRUE(agreement.at_least(97))
        << agreement.matching << " of " << agreement.compared;
  }
}

TEST(MenuTest, ItsShadowMatchesTheScreenshots) {
  // What is tested: MenuShadowInsets(); DrawMenuShadow() and
  //   DrawMenuBackground() of a menu as macOS 26 showed it over a window
  //   (mac-reference/screenshots/menu.light.png, menu-dark.png, 2x: the
  //   menu from (311, 483) to (593, 671)), light and dark, rendered by Skia
  //   at scale 2 on the window's color, compared where the window below is
  //   plain: 15 points below the menu and 23 right of it.
  // Success criteria: The shadow reaches 14 above, 17 beside and 20 below
  //   the menu. At least 93 % of the compared pixels are within 6 of the
  //   screenshot in every component. Measured: 96.1 % light and 96.6 %
  //   dark; the rest is the shadow's tail, which macOS blurs and the look
  //   draws in 16 rings.
  // Why it matters: macOS's menus cast a soft shadow, stronger below them;
  //   NewGUI makes the menu's popup larger for it (specification 18.16).
  const auto look = maclook::create_mac_look();
  EXPECT_EQ(look->MenuShadowInsets(), (Insets{17, 14, 17, 20}));
  for (const bool dark : {false, true}) {
    const std::string file = dark ? "menu-dark.png" : "menu.light.png";
    SCOPED_TRACE(file);
    const auto screenshot = read_reference("screenshots/" + file);
    ASSERT_TRUE(screenshot.has_value()) << screenshot.error().message;
    // the part from (300, 470), 350 x 230 pixels
    test::Image expected(350, 230);
    for (std::int32_t y = 0; y < 230; y++) {
      for (std::int32_t x = 0; x < 350; x++) {
        expected.Set(x, y, screenshot->At(300 + x, 470 + y));
      }
    }
    const Palette palette = maclook::mac_palette(dark);
    gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 175, .y1 = 115});
    const gfx::Caps caps;
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 2};
    gfx::Rect menu{.x0 = 5.5F, .y0 = 6.5F, .x1 = 146.5F, .y1 = 100.5F};
    look->DrawMenuShadow(context, menu);
    look->DrawMenuBackground(context, menu, {}, {}, kAllBorders);
    gfx::SkiaBackend backend;
    // on the window's color, taken right of the menu
    const test::Rgba8 window = expected.At(340, 90);
    const auto image = test::RenderToImage(
        backend, *canvas.Finish(), 2,
        gfx::Color::FromRgba8(window.r, window.g, window.b, 255));
    ASSERT_TRUE(image.has_value()) << image.error().message;

    const Agreement agreement =
        compare(*image, expected, 6, [](std::int32_t x, std::int32_t y) {
          const bool below = x >= 11 && x < 293 && y >= 201 && y < 230;
          const bool right = x >= 293 && x < 340 && y >= 75 && y < 120;
          return below || right;
        });
    EXPECT_TRUE(agreement.at_least(93))
        << agreement.matching << " of " << agreement.compared;
  }
}

TEST(MenuTest, ItsEdgeMatchesTheScreenshots) {
  // What is tested: DrawMenuShadow() and DrawMenuBackground() of the menu
  //   of mac-reference/screenshots/menu.light.png and menu-dark.png as in
  //   ItsShadowMatchesTheScreenshots (2x, the menu from (311, 483) to
  //   (593, 671)), light and dark; compared on the menu's left and right
  //   edge, the three pixels inside it (x 311 to 313 and 590 to 592), from
  //   y 545 to 595, where nothing lies on it.
  // Success criteria: At least 75 % of the compared pixels are within 8 of
  //   the screenshot in every component. Measured: 82.4 % light and 78.1 %
  //   dark; the rest is mostly the left highlight, where macOS's glass
  //   refracts the green behind it (#F1FFF1 light, #658166 dark).
  // Why it matters: macOS 26 edges its menus with a line of 0.5 pt over
  //   what lies behind them and a highlight inside it, 1 pt wide in dark
  //   mode; a dark menu without it looks flat.
  const auto look = maclook::create_mac_look();
  for (const bool dark : {false, true}) {
    const std::string file = dark ? "menu-dark.png" : "menu.light.png";
    SCOPED_TRACE(file);
    const auto screenshot = read_reference("screenshots/" + file);
    ASSERT_TRUE(screenshot.has_value()) << screenshot.error().message;
    // the part from (300, 470), 350 x 230 pixels
    test::Image expected(350, 230);
    for (std::int32_t y = 0; y < 230; y++) {
      for (std::int32_t x = 0; x < 350; x++) {
        expected.Set(x, y, screenshot->At(300 + x, 470 + y));
      }
    }
    const Palette palette = maclook::mac_palette(dark);
    gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 175, .y1 = 115});
    const gfx::Caps caps;
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 2};
    gfx::Rect menu{.x0 = 5.5F, .y0 = 6.5F, .x1 = 146.5F, .y1 = 100.5F};
    look->DrawMenuShadow(context, menu);
    look->DrawMenuBackground(context, menu, {}, {}, kAllBorders);
    gfx::SkiaBackend backend;
    // on the window's color, taken right of the menu
    const test::Rgba8 window = expected.At(340, 90);
    const auto image = test::RenderToImage(
        backend, *canvas.Finish(), 2,
        gfx::Color::FromRgba8(window.r, window.g, window.b, 255));
    ASSERT_TRUE(image.has_value()) << image.error().message;

    const Agreement agreement =
        compare(*image, expected, 8, [](std::int32_t x, std::int32_t y) {
          const bool edge = (x >= 11 && x < 14) || (x >= 290 && x < 293);
          return edge && y >= 75 && y < 126;
        });
    EXPECT_TRUE(agreement.at_least(75))
        << agreement.matching << " of " << agreement.compared;
  }
}

TEST(MenuTest, TheItemsHaveMacOSsRowsAndCheckMark) {
  // What is tested: MenuItemMargins() with NewGUI's placeholder font (a
  //   line of 12); DrawMenuItemMark() of the item "Erster" as macOS 26
  //   showed it (mac-reference/screenshots/menu.light.png, 2x: the menu's
  //   outer edge at x = 311, the row's middle at y = 517.5), rendered by
  //   Skia at scale 2 on the menu's color in the label's (#232323),
  //   compared in the 40 x 40 pixels around the mark.
  // Success criteria: The label 25.5 in, the row 24 high (a line of 12, 5
  //   above and 6 below, a point between the rows), the right margin
  //   Haiku's. Where either image has ink (60 darker than the menu), at
  //   least 78 % of the pixels within 24 of the screenshot in every
  //   component. Measured: 80.3 %; the rest is the edge of macOS's glyph,
  //   which the look draws as a polyline.
  // Why it matters: macOS's menus have a column for the check mark inside
  //   the menu; with Haiku's margin the mark lay on the menu's rounded edge
  //   (docs/desktop-test-macos.md).
  const auto look = maclook::create_mac_look();
  const Insets margins = look->MenuItemMargins(TextSystem::Default());
  EXPECT_EQ(margins.left, 25.5F);
  EXPECT_EQ(margins.top + margins.bottom, 11);
  EXPECT_EQ(margins.top, 5);
  const auto screenshot = read_reference("screenshots/menu.light.png");
  ASSERT_TRUE(screenshot.has_value()) << screenshot.error().message;
  // the part from (320, 498), 40 x 40 pixels
  test::Image expected(40, 40);
  for (std::int32_t y = 0; y < 40; y++) {
    for (std::int32_t x = 0; x < 40; x++) {
      expected.Set(x, y, screenshot->At(320 + x, 498 + y));
    }
  }
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 20, .y1 = 20});
  const gfx::Caps caps;
  DrawContext context{.canvas = canvas,
                      .caps = caps,
                      .palette = maclook::mac_palette(false),
                      .text = TextSystem::Default(),
                      .scale = 2};
  // the menu's edge 4.5 left of the part, the row's middle 9.75 below its top
  look->DrawMenuItemMark(
      context, {.x0 = -4.5F, .y0 = 9.75F - 12, .x1 = 21, .y1 = 9.75F + 12},
      gfx::Color::FromRgba8(0x23, 0x23, 0x23, 255), {});
  gfx::SkiaBackend backend;
  const test::Rgba8 menu = expected.At(0, 0);
  const auto image =
      test::RenderToImage(backend, *canvas.Finish(), 2,
                          gfx::Color::FromRgba8(menu.r, menu.g, menu.b, 255));
  ASSERT_TRUE(image.has_value()) << image.error().message;

  // where the mark is, in either: darker than the menu by more than 60
  const auto ink = [&menu](test::Rgba8 pixel) {
    return menu.r + menu.g + menu.b - pixel.r - pixel.g - pixel.b > 3 * 60;
  };
  const Agreement agreement =
      compare(*image, expected, 24, [&](std::int32_t x, std::int32_t y) {
        return ink(image->At(x, y)) || ink(expected.At(x, y));
      });
  EXPECT_TRUE(agreement.at_least(78))
      << agreement.matching << " of " << agreement.compared;
}

TEST(MenuTest, MatchesItsSnapshot) {
  // What is tested: A menu of 135 x 117 with its shadow and its second
  //   row selected, light and dark, rendered by Skia at scale 1 and 2
  //   against MenuTest_Menus.mac-liquid-glass.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference images show the selection without the
  //   menu's material, edge and shadow; the snapshot pins them together.
  const auto look = maclook::create_mac_look();
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 2 * 175, .y1 = 157});
  const gfx::Caps caps;
  for (int scheme = 0; scheme < 2; scheme++) {
    const Palette palette = maclook::mac_palette(scheme != 0);
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 1};
    const float left = static_cast<float>(scheme) * 175.0F;
    canvas.FillRect({.x0 = left, .y0 = 0, .x1 = left + 175, .y1 = 157},
                    {.color = palette.Get(BColorWhich::PanelBackground)});
    gfx::Rect menu{.x0 = left + 20, .y0 = 16, .x1 = left + 155, .y1 = 133};
    look->DrawMenuShadow(context, menu);
    look->DrawMenuBackground(context, menu, {}, {}, kAllBorders);
    gfx::Rect row{.x0 = left + 20, .y0 = 45, .x1 = left + 155, .y1 = 69};
    look->DrawMenuItemBackground(context, row, {}, ControlState::Activated,
                                 kAllBorders);
  }
  const gfx::DisplayListRef list = canvas.Finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::RenderToImage(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    EXPECT_IMAGE_SNAPSHOT(*image, "Menus",
                          {.look = "mac-liquid-glass",
                           .backend = "skia",
                           .scale = scale,
                           .tolerance = test::Tolerance::AntiAliased()});
  }
}

}  // namespace
