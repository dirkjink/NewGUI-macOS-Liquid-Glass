// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The group box and the separator in the macOS style: DrawGroupFrame(),
// GroupBackground(), the frame insets of FrameType::Group and DrawBorder(),
// as recorded drawing commands, rendered by Skia against the reference
// images of mac-reference/ (docs/mac-look-measurements.md), and as BBox and
// BSeparatorView draw them in a window in the macOS look.

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>

#include <gtest/gtest.h>
#include <libngui/Box.hpp>
#include <libngui/CheckBox.hpp>
#include <libngui/ControlLook.hpp>
#include <libngui/GroupView.hpp>
#include <libngui/InterfaceDefs.hpp>
#include <libngui/LookRegistry.hpp>
#include <libngui/Palette.hpp>
#include <libngui/RadioButton.hpp>
#include <libngui/SeparatorView.hpp>
#include <libngui/TextSystem.hpp>
#include <libngui/View.hpp>
#include <libngui/Window.hpp>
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
  // What is tested: GroupBackground() light and dark; DrawGroupFrame() of
  //   a box (all borders), of the content of a tab view (no top border) and
  //   of a box as a horizontal separator (the top border only); DrawBorder()
  //   plain with the top and bottom border, and without border; the frame
  //   insets of FrameType::Group.
  // Success criteria: The surface is #F7F7F7 light and #252525 dark. A box
  //   and a tab view's content fill one rounded rectangle, whatever their
  //   borders, and keep their rectangle (no frame); a separator box fills a
  //   line 1 high at its top, a plain border one line per side, both
  //   shrinking the rectangle by it; no border draws nothing. The group's
  //   insets are 6 on every side.
  // Why it matters: BBox and BTabView fill their inside by the surface
  //   NewGUI hands their views (specification 18.11); a box one pixel high
  //   is a separator and must stay a line, and BSeparatorView, the menu bar
  //   and a plain tab view draw their lines with DrawBorder().
  const auto look = maclook::create_mac_look();
  const Palette palette = maclook::mac_palette(false);
  const gfx::Color base = palette.Get(BColorWhich::PanelBackground);
  const auto recorded = [&](auto draw) {
    gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 120, .y1 = 60});
    const gfx::Caps caps;
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 1};
    draw(context);
    return gfx::DumpText(*canvas.Finish());
  };

  gfx::Rect box_rect{.x0 = 0, .y0 = 0, .x1 = 100, .y1 = 50};
  const std::string box = recorded([&](DrawContext& context) {
    look->DrawGroupFrame(context, box_rect, base, kAllBorders);
  });
  const std::string tab_content = recorded([&](DrawContext& context) {
    gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 100, .y1 = 50};
    look->DrawGroupFrame(context, rect, base,
                         kAllBorders & ~BorderFlags(Border::Top));
  });
  gfx::Rect separator_rect{.x0 = 0, .y0 = 10, .x1 = 100, .y1 = 12};
  const std::string separator = recorded([&](DrawContext& context) {
    look->DrawGroupFrame(context, separator_rect, base, Border::Top);
  });
  gfx::Rect border_rect{.x0 = 0, .y0 = 0, .x1 = 100, .y1 = 20};
  const std::string border = recorded([&](DrawContext& context) {
    look->DrawBorder(context, border_rect, base, BBorderStyle::Plain, {},
                     BorderFlags(Border::Top) | Border::Bottom);
  });
  const std::string none = recorded([&](DrawContext& context) {
    gfx::Rect rect{.x0 = 0, .y0 = 0, .x1 = 100, .y1 = 20};
    look->DrawBorder(context, rect, base, BBorderStyle::None, {}, kAllBorders);
  });

  EXPECT_EQ(look->GroupBackground(palette),
            gfx::Color::FromRgba8(0xF7, 0xF7, 0xF7, 255));
  EXPECT_EQ(look->GroupBackground(maclook::mac_palette(true)),
            gfx::Color::FromRgba8(0x25, 0x25, 0x25, 255));
  EXPECT_EQ(count(box, "FillRRect"), 1) << box;
  EXPECT_EQ(box_rect, (gfx::Rect{0, 0, 100, 50}));
  EXPECT_EQ(count(tab_content, "FillRRect"), 1) << tab_content;
  EXPECT_EQ(count(separator, "FillRect rect=[0 10 100 11]"), 1) << separator;
  EXPECT_EQ(separator_rect, (gfx::Rect{0, 11, 100, 12}));
  EXPECT_EQ(count(border, "FillRect"), 2) << border;
  EXPECT_EQ(border_rect, (gfx::Rect{0, 1, 100, 19}));
  EXPECT_EQ(count(none, "Fill"), 0) << none;
  EXPECT_EQ(look->FrameInsets(TextSystem::Default(), FrameType::Group, {}),
            (Insets{6, 6, 6, 6}));
}

TEST(BoxTest, MatchesTheReferenceImages) {
  // What is tested: The box's surface and the separator, light and dark,
  //   rendered by Skia at scale 2 in the size and place of the reference
  //   images of macOS 26 (mac-reference/box.*.2x.png: the frame 160 x 80
  //   at (12, 12), the surface below the title from y = 24;
  //   mac-reference/separator.*.2x.png: a line 120 long at y = 12),
  //   compared pixel by pixel around them except the box's title, which
  //   BBox draws.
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
    const Palette palette = maclook::mac_palette(dark);
    const std::string scheme = dark ? ".dark" : ".light";
    const auto render = [&](const test::Image& expected, auto draw) {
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
      draw(context);
      gfx::SkiaBackend backend;
      return test::RenderToImage(backend, *canvas.Finish(), 2,
                                 background_of(expected));
    };
    {
      SCOPED_TRACE("box" + scheme);
      const auto expected = read_reference("box" + scheme + ".2x.png");
      ASSERT_TRUE(expected.has_value()) << expected.error().message;
      const auto image = render(*expected, [&](DrawContext& context) {
        gfx::Rect rect{.x0 = 12, .y0 = 24, .x1 = 172, .y1 = 92};
        look->DrawGroupFrame(context, rect,
                             palette.Get(BColorWhich::PanelBackground),
                             kAllBorders);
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
      const auto image = render(*expected, [&](DrawContext& context) {
        gfx::Rect rect{.x0 = 12, .y0 = 11.5F, .x1 = 132, .y1 = 12.5F};
        look->DrawBorder(context, rect,
                         palette.Get(BColorWhich::PanelBackground),
                         BBorderStyle::Plain, {}, Border::Top);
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
  explicit Panel(BWindow& window, float left) {
    view = window.AddChild(std::make_unique<BView>(
        gfx::Rect{.x0 = left, .y0 = 0, .x1 = left + 220, .y1 = 150}, "panel",
        kFollowLeftTop, BViewFlag::WillDraw));
    view->SetViewUIColor(BColorWhich::PanelBackground);
    box = dynamic_cast<BBox*>(view->AddChild(std::make_unique<BBox>("box")));
    box->SetLabel("Options");
    auto group = std::make_unique<BGroupView>(BOrientation::Vertical);
    check =
        group->AddChild(std::make_unique<BCheckBox>("check", "Check", nullptr));
    (void)group->AddChild(
        std::make_unique<BRadioButton>("radio", "Radio", nullptr));
    (void)box->AddChild(std::move(group));
    box->MoveTo({.x = 12, .y = 10});
    box->ResizeTo(196, 100);
    box->Layout(true);
    BView* separator = view->AddChild(
        std::make_unique<BSeparatorView>(BOrientation::Horizontal));
    separator->MoveTo({.x = 12, .y = 124});
    separator->ResizeTo(196, 10);
  }

  BView* view = nullptr;
  BBox* box = nullptr;
  BView* check = nullptr;
};

// The macOS look for \a window.
void use_mac_look(BWindow& window) {
  static const bool registered =
      maclook::register_mac_look(LookRegistry::Default());
  (void)registered;
  ASSERT_TRUE(window.SetControlLook(maclook::mac_look_id).has_value());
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
  BWindow window({.x0 = 0, .y0 = 0, .x1 = 240, .y1 = 160}, "box");
  use_mac_look(window);
  const Panel panel(window, 0);
  const Palette palette = maclook::mac_palette(false);
  const gfx::Caps caps;
  const DrawEnvironment environment{.caps = caps,
                                    .palette = palette,
                                    .text = TextSystem::Default(),
                                    .scale = 1};
  gfx::SkiaBackend backend;
  const auto image =
      test::RenderToImage(backend, *panel.view->RecordTree(environment), 1);
  ASSERT_TRUE(image.has_value()) << image.error().message;

  // the check box's top left pixel, outside its rounded mark; the panel is
  // at the window's origin
  const gfx::Point in_check = panel.check->ConvertToWindow(
      gfx::Point{.x = panel.check->Bounds().x0, .y = panel.check->Bounds().y0});
  const float top = panel.box->Frame().y0 + panel.box->TopBorderOffset();

  EXPECT_EQ(image->At(static_cast<std::int32_t>(in_check.x),
                      static_cast<std::int32_t>(in_check.y)),
            rgb(gfx::Color::FromRgba8(0xF7, 0xF7, 0xF7, 255)));
  EXPECT_EQ(image->At(4, 60), rgb(palette.Get(BColorWhich::PanelBackground)));
  EXPECT_EQ(image->At(110, static_cast<std::int32_t>(top) - 1),
            rgb(palette.Get(BColorWhich::PanelBackground)));
  EXPECT_EQ(image->At(110, static_cast<std::int32_t>(top) + 1),
            rgb(gfx::Color::FromRgba8(0xF7, 0xF7, 0xF7, 255)));
}

TEST(BoxTest, TheSplitterIsAThinLine) {
  // What is tested: DrawSplitter() of a split view side by side (a
  //   splitter 6 x 40 at x = 10) and one above the other (40 x 6 at
  //   y = 10), light and dark, on the surface's color (#F7F7F7 / #252525),
  //   rendered by Skia at scale 1.
  // Success criteria: In the middle of the splitter lies a line of 1 in
  //   the color of the look's lines (BColorWhich::ControlBorder, #E6E6E6 /
  //   #343434), across the split view's orientation; the rest of the
  //   splitter is the background.
  // Why it matters: macOS's split view has a thin divider. The flat look's
  //   splitter, which the look used before, drew light edges that became a
  //   white bar on a dark page (docs/desktop-test-macos.md, section 7).
  const auto look = maclook::create_mac_look();
  for (const bool dark : {false, true}) {
    SCOPED_TRACE(dark ? "dark" : "light");
    const Palette palette = maclook::mac_palette(dark);
    const gfx::Color base = dark ? gfx::Color::FromRgba8(0x25, 0x25, 0x25, 255)
                                 : gfx::Color::FromRgba8(0xF7, 0xF7, 0xF7, 255);
    gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 40, .y1 = 40});
    const gfx::Caps caps;
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 1};
    canvas.FillRect({.x0 = 0, .y0 = 0, .x1 = 40, .y1 = 40},
                    {.color = gfx::Color::FromRgba8(255, 0, 0, 255)});
    gfx::Rect across{.x0 = 10, .y0 = 0, .x1 = 16, .y1 = 40};
    look->DrawSplitter(context, across, base, BOrientation::Horizontal, {}, {});
    gfx::Rect down{.x0 = 20, .y0 = 10, .x1 = 40, .y1 = 16};
    look->DrawSplitter(context, down, base, BOrientation::Vertical, {}, {});
    gfx::SkiaBackend backend;
    const auto image = test::RenderToImage(backend, *canvas.Finish(), 1);
    ASSERT_TRUE(image.has_value()) << image.error().message;

    const test::Rgba8 line = rgb(palette.Get(BColorWhich::ControlBorder));
    const test::Rgba8 background = rgb(base);
    for (std::int32_t x = 10; x < 16; x++) {
      EXPECT_EQ(image->At(x, 5), x == 12 ? line : background) << x;
    }
    for (std::int32_t y = 10; y < 16; y++) {
      EXPECT_EQ(image->At(30, y), y == 12 ? line : background) << y;
    }
  }
}

TEST(BoxTest, MatchesItsSnapshot) {
  // What is tested: The panel of the test above, light and dark side by
  //   side, rendered by Skia at scale 1 and 2 against
  //   BoxTest_Boxes.mac-liquid-glass.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference images show the surface and the line
  //   alone; the snapshot pins the box as BBox lays it out in the macOS
  //   look (title above, the controls on the surface) and the separator as
  //   BSeparatorView draws it.
  BWindow window({.x0 = 0, .y0 = 0, .x1 = 440, .y1 = 160}, "boxes");
  use_mac_look(window);
  const Panel light(window, 0);
  const Panel dark(window, 220);
  const gfx::Caps caps;
  const Palette light_colors = maclook::mac_palette(false);
  const Palette dark_colors = maclook::mac_palette(true);
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 440, .y1 = 150});
  canvas.DrawList(light.view->RecordTree({.caps = caps,
                                          .palette = light_colors,
                                          .text = TextSystem::Default(),
                                          .scale = 1}),
                  {.x = 0, .y = 0});
  canvas.DrawList(dark.view->RecordTree({.caps = caps,
                                         .palette = dark_colors,
                                         .text = TextSystem::Default(),
                                         .scale = 1}),
                  {.x = 220, .y = 0});
  const gfx::DisplayListRef list = canvas.Finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::RenderToImage(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    EXPECT_IMAGE_SNAPSHOT(*image, "Boxes",
                          {.look = "mac-liquid-glass",
                           .backend = "skia",
                           .scale = scale,
                           .tolerance = test::Tolerance::AntiAliased()});
  }
}

}  // namespace
