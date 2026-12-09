// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The window frame of the macOS look (MacWindowDecorator, NewGUI
// specification 18.9): its geometry, its states, rendered by Skia against
// the reference images of mac-reference/, and in a window on NewGUI's
// headless platform.

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>

#include <bits/chrono.h>
#include <gtest/gtest.h>
#include <libngui/AppDefs.hpp>
#include <libngui/Application.hpp>
#include <libngui/ControlLook.hpp>
#include <libngui/Error.hpp>
#include <libngui/LookRegistry.hpp>
#include <libngui/Looper.hpp>
#include <libngui/Messenger.hpp>
#include <libngui/Palette.hpp>
#include <libngui/TextSystem.hpp>
#include <libngui/View.hpp>
#include <libngui/Window.hpp>
#include <libngui/WindowDecorator.hpp>
#include <libngui/gfx/Backend.hpp>
#include <libngui/gfx/Canvas.hpp>
#include <libngui/gfx/Color.hpp>
#include <libngui/gfx/DisplayList.hpp>
#include <libngui/gfx/Dump.hpp>
#include <libngui/gfx/Point.hpp>
#include <libngui/gfx/RRect.hpp>
#include <libngui/gfx/Rect.hpp>
#include <libngui/gfx/SkiaBackend.hpp>
#include <libngui/platform/HeadlessPlatform.hpp>
#include <libngui/platform/Platform.hpp>
#include <libngui/test/Driver.hpp>
#include <libngui/test/GTest.hpp>
#include <libngui/test/Image.hpp>
#include <libngui/test/ImageCompare.hpp>
#include <libngui/test/Render.hpp>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace {

using namespace ngui;
using namespace maclook_test;
using namespace std::chrono_literals;
using Region = WindowDecorator::Region;

// The macOS look's frame for a content of 320 x 160, as the reference
// images have it, in \a look with \a flags.
std::unique_ptr<WindowDecorator> make_frame(
    BWindowLook look = BWindowLook::Titled, BWindowFlags flags = {}) {
  std::unique_ptr<WindowDecorator> frame =
      maclook::create_mac_look()->CreateWindowDecorator(TextSystem::Default());
  frame->SetWindowLook(look);
  frame->SetFlags(flags);
  frame->SetContentSize({.w = 320, .h = 160});
  return frame;
}

bool is_empty(const gfx::Rect& rect) {
  return rect.x0 >= rect.x1 || rect.y0 >= rect.y1;
}

TEST(WindowFrameTest, TheTitleBarHasTheMeasuredGeometry) {
  // What is tested: The frame of a titled window with a content of
  //   320 x 160: its bounds, title bar, footprint, the content's shape,
  //   buttons and the parts at a few points.
  // Success criteria: A title bar of 32 above the content and a 1-point
  //   outline around all ({-1, -33, 321, 161}), with the shadow 22 above,
  //   31 beside and 50 below it in the bounds ({-32, -55, 352, 211}); the
  //   content cut to bottom corners of 17 (18 outside the outline); the
  //   buttons 14 across,
  //   centered at x = 16, 39 and 62 and 16 below the title bar's top
  //   (close {9, -23, 23, -9}, minimize {32, ...}, zoom {55, ...}); the
  //   footprint the title bar, the three sides of the outline, the
  //   corner that resizes ({302, 142, 326, 166}) and the other edges and
  //   corners that resize (ResizeAreas()); the
  //   title bar, the outline's sides and corners and the content where
  //   they are.
  // Why it matters: The window system places the content and passes on
  //   the clicks by this geometry; the numbers are the ones measured on
  //   macOS 26 (mac-reference/window-plain-*.2x.png).
  const auto frame = make_frame();

  EXPECT_EQ(frame->Bounds(), (gfx::Rect{-32, -55, 352, 211}));
  EXPECT_EQ(frame->ContentShape(),
            (gfx::RRect{{0, 0, 320, 160}, {0, 0, 17, 17}}));
  EXPECT_EQ(frame->TitleBarRect(), (gfx::Rect{-1, -33, 321, 0}));
  EXPECT_EQ(frame->ButtonRect(Region::CloseButton),
            (gfx::Rect{9, -23, 23, -9}));
  EXPECT_EQ(frame->ButtonRect(Region::MinimizeButton),
            (gfx::Rect{32, -23, 46, -9}));
  EXPECT_EQ(frame->ButtonRect(Region::ZoomButton),
            (gfx::Rect{55, -23, 69, -9}));
  EXPECT_EQ(frame->Footprint(), (std::vector<gfx::Rect>{{-1, -33, 321, 0},
                                                        {-1, 0, 0, 160},
                                                        {320, 0, 321, 160},
                                                        {-1, 160, 321, 161},
                                                        {302, 142, 326, 166},
                                                        {-5, -25, 0, 143},
                                                        {320, -25, 325, 143},
                                                        {7, -37, 313, -32},
                                                        {17, 160, 303, 165},
                                                        {-5, -37, 7, -25},
                                                        {313, -37, 325, -25},
                                                        {-5, 143, 17, 165}}));
  const std::vector<Region> regions = {
      frame->RegionAt({.x = 16, .y = -16}),
      frame->RegionAt({.x = 39, .y = -16}),
      frame->RegionAt({.x = 62, .y = -16}),
      frame->RegionAt({.x = 200, .y = -16}),
      frame->RegionAt({.x = -0.5F, .y = 80}),
      frame->RegionAt({.x = 320.5F, .y = 80}),
      frame->RegionAt({.x = 100, .y = 160.5F}),
      frame->RegionAt({.x = -0.5F, .y = 160.5F}),
      frame->RegionAt({.x = 100, .y = 80}),
      frame->RegionAt({.x = 400, .y = 80})};
  EXPECT_EQ(regions,
            (std::vector<Region>{Region::CloseButton, Region::MinimizeButton,
                                 Region::ZoomButton, Region::TitleBar,
                                 Region::LeftBorder, Region::RightBorder,
                                 Region::BottomBorder, Region::LeftBottomCorner,
                                 Region::None, Region::None}));
}

TEST(WindowFrameTest, TheWindowsLookAndFlagsShapeTheFrame) {
  // What is tested: The frame for a window that is not zoomable and not
  //   resizable, for a resizable one, for a bordered and a modal window and
  //   for one without border.
  // Success criteria: Without zoom the zoom button takes no click (empty,
  //   the title bar there); resizable, the right bottom corner resizes,
  //   over the rounding (18) into the content and 5 out into the shadow
  //   ({302, 142, 326, 166}),
  //   not resizable it does not. Bordered and modal
  //   windows have only the outline ({-1, -1, 321, 161}), no title bar and
  //   no buttons; without border there is no frame at all.
  // Why it matters: The flags take buttons away (BWindowFlag), the window
  //   look decides on the title bar; a button that took clicks though the
  //   window does without it would close or zoom a window that must not.
  //   (Bordered windows have the shadow around the outline too:
  //   {-32, -23, 352, 211}.)
  const auto fixed =
      make_frame(BWindowLook::Titled,
                 BWindowFlag::NotZoomable | BWindowFlag::NotResizable);
  const auto resizable = make_frame();

  EXPECT_TRUE(is_empty(fixed->ButtonRect(Region::ZoomButton)));
  EXPECT_EQ(fixed->RegionAt({62, -16}), Region::TitleBar);
  EXPECT_TRUE(is_empty(fixed->ResizeRect()));
  EXPECT_EQ(resizable->ResizeRect(), (gfx::Rect{302, 142, 326, 166}));
  EXPECT_EQ(resizable->RegionAt({304, 150}), Region::RightBottomCorner);
  EXPECT_EQ(resizable->RegionAt({313, 153}), Region::RightBottomCorner);
  EXPECT_EQ(resizable->RegionAt({325, 165}), Region::RightBottomCorner);
  EXPECT_EQ(fixed->Footprint().size(), 4U);
  for (const BWindowLook look : {BWindowLook::Bordered, BWindowLook::Modal}) {
    const auto bordered = make_frame(look);
    EXPECT_EQ(bordered->Bounds(), (gfx::Rect{-32, -23, 352, 211}));
    EXPECT_TRUE(is_empty(bordered->TitleBarRect()));
    EXPECT_TRUE(is_empty(bordered->ButtonRect(Region::CloseButton)));
  }
  const auto bare = make_frame(BWindowLook::NoBorder);
  EXPECT_EQ(bare->Bounds(), (gfx::Rect{0, 0, 320, 160}));
  EXPECT_TRUE(bare->Footprint().empty());
  EXPECT_EQ(bare->RegionAt({-0.5F, 80}), Region::None);
}

TEST(WindowFrameTest, ANarrowWindowKeepsRoomForItsButtons) {
  // What is tested: The frame of a titled window whose content is 40 x 20,
  //   narrower than the three buttons, and of one with an empty content.
  // Success criteria: The title bar is 78 wide inside the outline
  //   ({-1, -33, 79, 0}), so the zoom button ({55, -23, 69, -9}) lies in it
  //   and in the bounds ({-32, -55, 110, 71} with the shadow); the outline
  //   beside and below
  //   the content keeps the content's width (the right side at 40, a point
  //   right of it below the title bar is no part of the frame). The empty
  //   content gives the same title bar.
  // Why it matters: A window can be made narrower than its buttons, or
  //   empty (NewGUI keeps the content size at 0 then); buttons outside the
  //   frame could not be drawn or clicked, as fuzzing found.
  const auto narrow =
      maclook::create_mac_look()->CreateWindowDecorator(TextSystem::Default());
  narrow->SetContentSize({.w = 40, .h = 20});
  const auto empty =
      maclook::create_mac_look()->CreateWindowDecorator(TextSystem::Default());

  EXPECT_EQ(narrow->TitleBarRect(), (gfx::Rect{-1, -33, 79, 0}));
  EXPECT_EQ(narrow->Bounds(), (gfx::Rect{-32, -55, 110, 71}));
  EXPECT_EQ(narrow->ButtonRect(Region::ZoomButton),
            (gfx::Rect{55, -23, 69, -9}));
  EXPECT_EQ(narrow->RegionAt({40.5F, 10}), Region::RightBorder);
  EXPECT_EQ(narrow->RegionAt({60, 10}), Region::None);
  EXPECT_EQ(empty->TitleBarRect(), (gfx::Rect{-1, -33, 79, 0}));
}

TEST(WindowFrameTest, ANarrowWindowsOutlineFollowsItsContent) {
  // What is tested: The frame of a titled, active window whose content is
  //   40 x 20, drawn from (40, 60) on a transparent canvas of 200 x 150 and
  //   rendered by Skia at scale 2; its ResizeAreas().
  // Success criteria: 10 below the title bar the outline is drawn at the
  //   content's right edge (x = 40.5); beside it lies only the content's
  //   shadow (x = 60, alpha under 30, the outline's is over 40), and where
  //   the title bar's right side is (x = 78.5) nothing; the title bar keeps
  //   its outline at the top. The right border's area lies at the
  //   content's right edge ({40, 0, 45, 7}), the bottom border's within the
  //   content's width.
  // Why it matters: The title bar reaches beyond a content narrower than
  //   the buttons (ANarrowWindowKeepsRoomForItsButtons); the outline, the
  //   shadow and the resize areas followed the title bar, leaving a strip
  //   beside the content inside the outline that RegionAt() does not count
  //   as the window's (docs/assessment, finding 3).
  auto frame =
      maclook::create_mac_look()->CreateWindowDecorator(TextSystem::Default());
  frame->SetContentSize({.w = 40, .h = 20});
  frame->SetFocus(true);
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 200, .y1 = 150});
  const gfx::Caps caps;
  const Palette light = maclook::mac_palette(false);
  DrawContext context{.canvas = canvas,
                      .caps = caps,
                      .palette = light,
                      .text = TextSystem::Default(),
                      .scale = 2};
  canvas.Save();
  canvas.Translate(40, 60);
  frame->Draw(context);
  canvas.Restore();
  gfx::SkiaBackend backend;
  const auto image = test::RenderToImage(
      backend, *canvas.Finish(), 2, gfx::Color{.r = 0, .g = 0, .b = 0, .a = 0});
  ASSERT_TRUE(image.has_value());
  const auto alpha = [&](float x, float y) {
    return image
        ->At(static_cast<int>((40 + x) * 2), static_cast<int>((60 + y) * 2))
        .a;
  };

  EXPECT_GT(alpha(40.5F, 10), 40);
  EXPECT_LT(alpha(60, 10), 30);
  EXPECT_EQ(alpha(78.5F, 10), 0);
  EXPECT_GT(alpha(60, -32.5F), 40);
  for (const auto& area : frame->ResizeAreas()) {
    if (area.region == Region::RightBorder) {
      EXPECT_EQ(area.rect, (gfx::Rect{40, 0, 45, 7}));
    }
    if (area.region == Region::BottomBorder) {
      EXPECT_LE(area.rect.x1, 40);
    }
  }
}

// The frame rendered by Skia at scale 2 on a window of the reference's size:
// the title bar (32) over a content of 320 x 160 in the window's background.
std::expected<test::Image, Error> rendered(WindowDecorator& frame,
                                           const Palette& palette) {
  const gfx::Color window = palette.IsDark()
                                ? gfx::Color::FromRgba8(0x1E, 0x1E, 0x1E, 255)
                                : gfx::Color{.r = 1, .g = 1, .b = 1, .a = 1};
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 320, .y1 = 192});
  const gfx::Caps caps;
  DrawContext context{.canvas = canvas,
                      .caps = caps,
                      .palette = palette,
                      .text = TextSystem::Default(),
                      .scale = 2};
  canvas.FillRect({.x0 = 0, .y0 = 0, .x1 = 320, .y1 = 192}, {.color = window});
  canvas.Save();
  canvas.Translate(0, 32);
  frame.Draw(context);
  canvas.Restore();
  gfx::SkiaBackend backend;
  return test::RenderToImage(backend, *canvas.Finish(), 2, window);
}

TEST(WindowFrameTest, MatchesTheReferenceImages) {
  // What is tested: The frame of a titled window with the title "Window",
  //   active and inactive, light and dark, rendered by Skia at scale 2 over
  //   the reference images of macOS 26
  //   (mac-reference/window-plain-{active,inactive}.{light,dark}.2x.png),
  //   compared pixel by pixel in the title bar, except the title and the
  //   top corners.
  // Success criteria: At least 97 % of the compared pixels are within 6 of
  //   the reference in every component. Measured: 98.4 % active and 99.1 %
  //   inactive, light and dark alike; every other pixel lies on the edge of
  //   a button (its darker ring and the anti-aliasing), the background, the
  //   separator and the dark top edge match. The title is left out:
  //   macOS draws it in SF, the tests in the text system's placeholder; the
  //   corners because the reference renders the title bar square, without
  //   the window's rounded corners.
  // Why it matters: The reference images are what the frame imitates; this
  //   ties the title bar's height and color, the separator, the dark top
  //   edge and the buttons' places and colors, active and inactive, to them.
  for (const bool dark : {false, true}) {
    for (const bool active : {true, false}) {
      const std::string file = std::string("window-plain-") +
                               (active ? "active" : "inactive") +
                               (dark ? ".dark" : ".light") + ".2x.png";
      SCOPED_TRACE(file);
      const auto expected = read_reference(file);
      ASSERT_TRUE(expected.has_value()) << expected.error().message;
      const auto frame = make_frame();
      frame->SetTitle("Window");
      frame->SetFocus(active);

      const auto image =
          rendered(*frame, dark ? Palette::Dark() : Palette::Default());
      ASSERT_TRUE(image.has_value()) << image.error().message;
      ASSERT_EQ(image->Width(), expected->Width());
      ASSERT_EQ(image->Height(), expected->Height());

      const Agreement agreement =
          compare(*image, *expected, 6, [](std::int32_t x, std::int32_t y) {
            const bool title = x >= 160 && x < 320 && y < 62;
            const bool corner = y < 40 && (x < 40 || x >= 600);
            return y < 64 && !title && !corner;
          });
      EXPECT_TRUE(agreement.at_least(97))
          << agreement.matching << " of " << agreement.compared;
    }
  }
}

TEST(WindowFrameTest, TheButtonsShowTheirSymbolsUnderTheMouse) {
  // What is tested: The drawing commands of an active frame without and
  //   with the mouse over the minimize button, and of one that is not
  //   zoomable with the mouse over its buttons.
  // Success criteria: Without the mouse no symbol (no stroked line); with
  //   it the close button's two strokes, the minimize button's one and the
  //   zoom button's two (5); without zoom the zoom button shows none (3).
  // Why it matters: macOS shows ×, − and + only while the mouse is over
  //   the buttons; a button the window does without must not offer its
  //   symbol, since it takes no click.
  const auto strokes = [](WindowDecorator& frame) {
    gfx::Canvas canvas({.x0 = 0, .y0 = -40, .x1 = 320, .y1 = 0});
    const gfx::Caps caps;
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = Palette::Default(),
                        .text = TextSystem::Default(),
                        .scale = 1};
    frame.Draw(context);
    const std::string dump = gfx::DumpText(*canvas.Finish());
    int count = 0;
    for (std::size_t at = dump.find("StrokePolyline"); at != std::string::npos;
         at = dump.find("StrokePolyline", at + 1)) {
      count++;
    }
    return count;
  };
  const auto frame = make_frame();
  frame->SetFocus(true);
  const int idle = strokes(*frame);
  frame->SetHover(Region::MinimizeButton);
  const int hovered = strokes(*frame);
  const auto no_zoom =
      make_frame(BWindowLook::Titled, BWindowFlag::NotZoomable);
  no_zoom->SetHover(Region::CloseButton);

  EXPECT_EQ(idle, 0);
  EXPECT_EQ(hovered, 5);
  EXPECT_EQ(strokes(*no_zoom), 3);
}

// Where the red of a close button lies in \a image (its bounding box) and
// its green component there: the button's color without the symbol.
struct RedButton {
  float x = 0;
  float y = 0;
  int green = 0;
};

RedButton find_red_button(const test::Image& image, std::int32_t width,
                          std::int32_t height) {
  std::int32_t x0 = width;
  std::int32_t y0 = height;
  std::int32_t x1 = -1;
  std::int32_t y1 = -1;
  std::vector<int> greens;
  for (std::int32_t y = 0; y < height; y++) {
    for (std::int32_t x = 0; x < width; x++) {
      const test::Rgba8 p = image.At(x, y);
      if (p.r > 180 && p.g < 140 && p.b < 140) {
        x0 = std::min(x0, x);
        y0 = std::min(y0, y);
        x1 = std::max(x1, x);
        y1 = std::max(y1, y);
        greens.push_back(p.g);
      }
    }
  }
  if (greens.empty()) {
    return {};
  }
  std::ranges::sort(greens);
  return {.x = to_points(x0 + x1 + 1),
          .y = to_points(y0 + y1 + 1),
          .green = greens[greens.size() / 2]};
}

TEST(WindowFrameTest, TheCloseSymbolMatchesTheScreenshots) {
  // What is tested: The close button of an active frame with the mouse
  //   over it, light and dark, rendered by Skia at scale 2, against macOS's
  //   in mac-reference/screenshots/desktop-ampel-nativ.{hell,dunkel}.png
  //   (2x): how much each pixel within 6 points of the button's middle
  //   darkens the button's color (its green component), the native colors
  //   being the display's.
  // Success criteria: At least 90 % of the pixels darken it within 0.1 of
  //   macOS's. Measured: 99.1 % light and dark; with the earlier symbol
  //   (6 pt across, strokes of 1.25 in black at half opacity) 79.7 %.
  // Why it matters: macOS's × is bolder than the look's was: 7 pt across,
  //   strokes of about 2, the button's color darkened by half and no
  //   darker where they cross.
  for (const bool dark : {false, true}) {
    const std::string file = std::string("screenshots/desktop-ampel-nativ.") +
                             (dark ? "dunkel" : "hell") + ".png";
    SCOPED_TRACE(file);
    const auto native = read_reference(file);
    ASSERT_TRUE(native.has_value()) << native.error().message;
    const auto frame = make_frame();
    frame->SetFocus(true);
    frame->SetHover(Region::CloseButton);
    const Palette palette = maclook::mac_palette(dark);
    const auto image = rendered(*frame, palette);
    ASSERT_TRUE(image.has_value()) << image.error().message;

    // the close buttons lie in the windows' corners, left of the others
    const RedButton theirs = find_red_button(*native, 60, 160);
    const RedButton ours = find_red_button(*image, 60, 64);
    ASSERT_GT(theirs.green, 0);
    ASSERT_GT(ours.green, 0);
    int compared = 0;
    int matching = 0;
    for (std::int32_t dy = -12; dy < 12; dy++) {
      for (std::int32_t dx = -12; dx < 12; dx++) {
        const float fx = static_cast<float>(dx) + 0.5F;
        const float fy = static_cast<float>(dy) + 0.5F;
        if (fx * fx + fy * fy > 12.0F * 12.0F) {
          continue;
        }
        const auto darkening = [](const test::Image& in,
                                  const RedButton& button, std::int32_t dx,
                                  std::int32_t dy) {
          const test::Rgba8 p = in.At(static_cast<std::int32_t>(button.x) + dx,
                                      static_cast<std::int32_t>(button.y) + dy);
          return 1.0F -
                 (static_cast<float>(p.g) / static_cast<float>(button.green));
        };
        compared++;
        if (std::abs(darkening(*image, ours, dx, dy) -
                     darkening(*native, theirs, dx, dy)) <= 0.1F) {
          matching++;
        }
      }
    }
    EXPECT_GE(matching * 100, compared * 90) << matching << " of " << compared;
  }
}

TEST(WindowFrameTest, MatchesItsSnapshot) {
  // What is tested: The frame of a titled window of 200 x 24 in six
  //   states - active, inactive, inactive with the mouse over a button,
  //   active with the close button pressed, without zoom, and bordered -
  //   light and dark, rendered by Skia at scale 1 and 2 against
  //   WindowFrameTest_Frames.mac-liquid-glass.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference images show the frame active and
  //   inactive only; the snapshot pins the rounded corners, the outline,
  //   the symbols under the mouse, a pressed and a missing button.
  struct State {
    BWindowLook look;
    BWindowFlags flags;
    bool focus;
    Region hover;
    Region pressed;
  };
  const auto states = std::to_array<State>({
      {.look = BWindowLook::Titled,
       .flags = {},
       .focus = true,
       .hover = Region::None,
       .pressed = Region::None},
      {.look = BWindowLook::Titled,
       .flags = {},
       .focus = false,
       .hover = Region::None,
       .pressed = Region::None},
      {.look = BWindowLook::Titled,
       .flags = {},
       .focus = false,
       .hover = Region::ZoomButton,
       .pressed = Region::None},
      {.look = BWindowLook::Titled,
       .flags = {},
       .focus = true,
       .hover = Region::CloseButton,
       .pressed = Region::CloseButton},
      {.look = BWindowLook::Titled,
       .flags = BWindowFlag::NotZoomable,
       .focus = true,
       .hover = Region::None,
       .pressed = Region::None},
      {.look = BWindowLook::Bordered,
       .flags = {},
       .focus = true,
       .hover = Region::None,
       .pressed = Region::None},
  });

  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 2 * 220, .y1 = 6 * 72});
  const gfx::Caps caps;
  for (int scheme = 0; scheme < 2; scheme++) {
    const Palette& palette = scheme == 0 ? Palette::Default() : Palette::Dark();
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 1};
    const float left = static_cast<float>(scheme) * 220.0F;
    canvas.FillRect(
        {.x0 = left, .y0 = 0, .x1 = left + 220, .y1 = 6 * 72},
        {.color = scheme == 0
                      ? gfx::Color{.r = 0.9F, .g = 0.9F, .b = 0.9F, .a = 1}
                      : gfx::Color{.r = 0.1F, .g = 0.1F, .b = 0.1F, .a = 1}});
    for (int row = 0; row < 6; row++) {
      const State& state = states.at(static_cast<std::size_t>(row));
      auto frame = maclook::create_mac_look()->CreateWindowDecorator(
          TextSystem::Default());
      frame->SetWindowLook(state.look);
      frame->SetFlags(state.flags);
      frame->SetContentSize({.w = 200, .h = 24});
      frame->SetFocus(state.focus);
      frame->SetHover(state.hover);
      frame->SetPressed(state.pressed, true);
      canvas.Save();
      canvas.Translate(left + 10, (static_cast<float>(row) * 72.0F) + 40);
      frame->Draw(context);
      canvas.Restore();
    }
  }
  const gfx::DisplayListRef list = canvas.Finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::RenderToImage(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    EXPECT_IMAGE_SNAPSHOT(*image, "Frames",
                          {.look = "mac-liquid-glass",
                           .backend = "skia",
                           .scale = scale,
                           .tolerance = test::Tolerance::AntiAliased()});
  }
}

// A window "Frame" of 320 x 160 at (100, 100) with \a flags, with an empty
// view to run code on the window's thread.
class FramedWindow : public BWindow {
 public:
  explicit FramedWindow(BWindowFlags flags)
      : BWindow({.x0 = 100, .y0 = 100, .x1 = 420, .y1 = 260}, "Frame",
                BWindowLook::Titled, flags) {
    AddChild(
        std::make_unique<BView>(gfx::Rect{.x0 = 0, .y0 = 0, .x1 = 0, .y1 = 0},
                                "probe", kFollowLeftTop, BViewFlags()));
  }
};

TEST(WindowFrameTest, AWindowInTheMacLookHasItsFrame) {
  // What is tested: A window on NewGUI's headless platform with the frames
  //   of the look (BWindowFrames::Look) in the macOS look; its minimize
  //   button is clicked. A second window, not minimizable, is clicked at
  //   the same place.
  // Success criteria: The content lies 32 to the right of the window's
  //   left and 55 below its top (shadow, outline and title bar); the window
  //   system is told the three buttons as areas the window gets the mouse
  //   in; the click minimizes the first window. The second offers two
  //   buttons and stays shown.
  // Why it matters: This is the frame as an application shows it: NewGUI
  //   asks the look for it (CreateWindowDecorator()), places the content by
  //   it and carries out its buttons.
  //
  // Given
  static const bool registered =
      maclook::register_mac_look(LookRegistry::Default());
  (void)registered;
  const std::string previous(LookRegistry::Default().Current()->Info().id);
  ASSERT_TRUE(
      LookRegistry::Default().SetCurrent(maclook::mac_look_id).has_value());
  BApplication::SetWindowFrames(BWindowFrames::Look);

  struct Result {
    gfx::Point offset{};
    int buttons = 0;
    bool minimized = false;
  };
  const auto run = [](BWindowFlags flags) {
    const test::TestEnvironment environment;
    BApplication app("application/x-vnd.maclook-window-frame-test");
    EXPECT_TRUE(
        app.UsePlatform(std::make_unique<platform::HeadlessPlatform>()));
    test::Driver driver(app);
    auto window = std::make_unique<FramedWindow>(flags);
    window->Show();
    const BMessenger messenger = *BLooper::Run(std::move(window));
    EXPECT_TRUE(driver.WaitForIdle());
    Result result;
    platform::HeadlessWindow* platform_window =
        driver.Window("Frame").PlatformWindow();
    if (platform_window != nullptr) {
      result.offset = platform_window->FrameLayout().contentOffset;
      for (const platform::WindowFrameArea& area :
           platform_window->FrameLayout().areas) {
        if (area.hit == platform::WindowFrameHit::Normal) {
          result.buttons++;
        }
      }
      EXPECT_TRUE(driver.ClickAt(driver.Window("Frame"), {.x = 39, .y = -16}));
      EXPECT_TRUE(driver.WaitForIdle());
      result.minimized = platform_window->IsMinimized();
    }
    EXPECT_TRUE(messenger.SendMessage(kQuitRequested));
    EXPECT_TRUE(messenger.WaitForLooperQuit(5s));
    return result;
  };

  // When
  const Result minimizable = run({});
  const Result fixed = run(BWindowFlag::NotMinimizable);
  BApplication::SetWindowFrames(BWindowFrames::System);
  EXPECT_TRUE(LookRegistry::Default().SetCurrent(previous));

  // Then
  EXPECT_EQ(minimizable.offset, (gfx::Point{32, 55}));
  EXPECT_EQ(minimizable.buttons, 3);
  EXPECT_TRUE(minimizable.minimized);
  EXPECT_EQ(fixed.buttons, 2);
  EXPECT_FALSE(fixed.minimized);
}

TEST(WindowFrameTest, TheWindowResizesAtEveryEdge) {
  // What is tested: ResizeAreas() of a titled window with a content of
  //   320 x 160 and of one that is not resizable; a window on NewGUI's
  //   headless platform in the macOS look, its left edge dragged 20 to the
  //   left from 3 outside the outline, in one step.
  // Success criteria: Strips along the outline from 4 out in the shadow to
  //   the outline's inside, at the left, right, top and bottom, and squares
  //   at three corners, the left bottom one over the rounding (18 along the
  //   edges), the top ones 8, which keeps the close button free (the right
  //   bottom one is ResizeRect()); none when not resizable. The drag makes the
  //   content 20 wider, its left edge 20 further left.
  // Why it matters: macOS's windows resize at every edge, also slightly
  //   outside them; NewGUI does it with the primary button where the frame
  //   names it (NewGUI specification 18.9), also under macOS, where SDL
  //   only moves (docs/desktop-test-macos.md).
  using Area = WindowDecorator::ResizeArea;
  const auto frame = make_frame();
  const auto fixed = make_frame(BWindowLook::Titled, BWindowFlag::NotResizable);
  const auto same = [](const std::vector<Area>& a, const std::vector<Area>& b) {
    return a.size() == b.size() &&
           std::ranges::equal(a, b, [](const Area& x, const Area& y) {
             return x.rect == y.rect && x.region == y.region;
           });
  };
  EXPECT_TRUE(same(frame->ResizeAreas(),
                   {{{-5, -25, 0, 143}, Region::LeftBorder},
                    {{320, -25, 325, 143}, Region::RightBorder},
                    {{7, -37, 313, -32}, Region::TopBorder},
                    {{17, 160, 303, 165}, Region::BottomBorder},
                    {{-5, -37, 7, -25}, Region::LeftTopCorner},
                    {{313, -37, 325, -25}, Region::RightTopCorner},
                    {{-5, 143, 17, 165}, Region::LeftBottomCorner}}));
  EXPECT_TRUE(fixed->ResizeAreas().empty());

  static const bool registered =
      maclook::register_mac_look(LookRegistry::Default());
  (void)registered;
  const std::string previous(LookRegistry::Default().Current()->Info().id);
  ASSERT_TRUE(
      LookRegistry::Default().SetCurrent(maclook::mac_look_id).has_value());
  BApplication::SetWindowFrames(BWindowFrames::Look);
  gfx::Rect before{};
  gfx::Rect after{};
  {
    const test::TestEnvironment environment;
    BApplication app("application/x-vnd.maclook-window-frame-test");
    EXPECT_TRUE(
        app.UsePlatform(std::make_unique<platform::HeadlessPlatform>()));
    test::Driver driver(app);
    auto window = std::make_unique<FramedWindow>(BWindowFlags{});
    window->Show();
    const BMessenger messenger = *BLooper::Run(std::move(window));
    EXPECT_TRUE(driver.WaitForIdle());
    before = driver.Window("Frame").Frame();
    EXPECT_TRUE(driver.Drag(driver.Window("Frame"), {.x = -4, .y = 80},
                            {.x = -24, .y = 80}, 1));
    EXPECT_TRUE(driver.WaitForIdle());
    after = driver.Window("Frame").Frame();
    EXPECT_TRUE(messenger.SendMessage(kQuitRequested));
    EXPECT_TRUE(messenger.WaitForLooperQuit(5s));
  }
  BApplication::SetWindowFrames(BWindowFrames::System);
  EXPECT_TRUE(LookRegistry::Default().SetCurrent(previous));
  EXPECT_EQ(after,
            (gfx::Rect{before.x0 - 20, before.y0, before.x1, before.y1}));
}

}  // namespace
