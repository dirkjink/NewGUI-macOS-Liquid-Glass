// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The look on NewGUI's two backends, as NewGUI's CrossBackendTest checks its
// own looks: every drawing method in every state, and the window frame,
// rendered by Skia and by Blend2D. The look draws almost only rounded and
// antialiased shapes, so the two must look alike (specification 21.2), not
// be equal pixel for pixel.

#include <libmaclook/mac_look.hpp>

#include <gtest/gtest.h>
#include <libngui/ControlLook.hpp>
#include <libngui/Palette.hpp>
#include <libngui/TextSystem.hpp>
#include <libngui/WindowDecorator.hpp>
#include <libngui/gfx/Backend.hpp>
#include <libngui/gfx/Blend2DBackend.hpp>
#include <libngui/gfx/Canvas.hpp>
#include <libngui/gfx/DisplayList.hpp>
#include <libngui/gfx/Rect.hpp>
#include <libngui/gfx/SkiaBackend.hpp>
#include <libngui/test/Image.hpp>
#include <libngui/test/ImageCompare.hpp>
#include <libngui/test/LookCalls.hpp>
#include <libngui/test/Render.hpp>

#include <functional>
#include <string>
#include <utility>

namespace {

using namespace ngui;

// \a list rendered by Skia (first) and by Blend2D (second) at \a scale.
std::pair<test::Image, test::Image> render_both(const gfx::DisplayList& list,
                                                float scale) {
  gfx::SkiaBackend skia;
  gfx::Blend2DBackend blend2d;
  auto reference = test::RenderToImage(skia, list, scale);
  auto actual = test::RenderToImage(blend2d, list, scale);
  if (!reference.has_value() || !actual.has_value()) {
    return {};
  }
  return {std::move(*reference), std::move(*actual)};
}

// \a draw on 100 x 40 over the window's background, light and dark, in every
// state of test::LookStates(), at scale 1 and 2: Skia's and Blend2D's
// drawings look alike. Gives the number of pairs compared.
int expect_alike(const std::string& name,
                 const std::function<void(DrawContext&, gfx::Rect&,
                                          ControlStateFlags)>& draw) {
  const TextSystem& text = TextSystem::Default();
  const gfx::Caps caps;
  int compared = 0;
  for (const bool dark : {false, true}) {
    const Palette palette = maclook::mac_palette(dark);
    for (const ControlStateFlags state : test::LookStates()) {
      gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 100, .y1 = 40});
      canvas.FillRect({.x0 = 0, .y0 = 0, .x1 = 100, .y1 = 40},
                      {.color = palette.Get(BColorWhich::PanelBackground)});
      DrawContext context{.canvas = canvas,
                          .caps = caps,
                          .palette = palette,
                          .text = text,
                          .scale = 1};
      gfx::Rect rect{.x0 = 4, .y0 = 4, .x1 = 96, .y1 = 36};
      draw(context, rect, state);
      const gfx::DisplayListRef list = canvas.Finish();
      for (const float scale : {1.0F, 2.0F}) {
        const auto [reference, actual] = render_both(*list, scale);
        EXPECT_FALSE(reference.IsEmpty() || actual.IsEmpty()) << name;
        const test::RasterizerComparison alike =
            test::CompareRasterizers(reference, actual);
        EXPECT_TRUE(alike.passed)
            << name << " flags " << state.Raw() << (dark ? " dark" : " light")
            << " scale " << scale << ": " << alike.Describe();
        compared++;
      }
    }
  }
  return compared;
}

TEST(CrossBackendTest, EveryDrawingMethodLooksTheSame) {
  // What is tested: Every drawing method of the macOS look in every state
  //   of NewGUI's test::LookStates(), as NewGUI's test kit lists them:
  //   Haiku's (test::EveryLookCall()) and NewGUI's additions
  //   (test::EveryAddedLookCall(): switch, stepper, tab view's pages,
  //   scroll bar over the content, menu shadow and check mark, column
  //   titles and sort indicator, latches, list rows of every kind, color
  //   well in its three styles), on 100 x 40 over the window's background,
  //   light and dark, at scale 1 and 2, rendered by Skia and by Blend2D.
  // Success criteria: Each pair looks alike as NewGUI's CompareRasterizers()
  //   judges two rasterizers: on average at most 3/255 apart, at most 0.5 %
  //   of the pixels more than 64/255; every image was rendered.
  // Why it matters: The look needs only NewGUI's core profile (level C2),
  //   so an application may run it on Blend2D (NGUI_BACKEND=blend2d); its
  //   measurements were checked with Skia only, and the two rasterizers may
  //   differ only where they antialias.
  const auto look = maclook::create_mac_look();
  int compared = 0;
  for (const test::LookCall& call : test::EveryLookCall(*look)) {
    compared += expect_alike(call.name, call.draw);
  }
  for (const test::LookCall& call : test::EveryAddedLookCall(*look)) {
    compared += expect_alike(call.name, call.draw);
  }
  EXPECT_GT(compared, 0);
}

TEST(CrossBackendTest, TheWindowFrameLooksTheSame) {
  // What is tested: The look's window frame around a content of 200 x 100,
  //   titled "Window", active and inactive, light and dark, with its shadow,
  //   at scale 1 and 2, rendered by Skia and by Blend2D.
  // Success criteria: Each pair looks alike (CompareRasterizers(), as above).
  // Why it matters: The frame is drawn by the look too (NGUI_WINDOW_FRAMES=
  //   look); its rounded outline, shadow rings and round buttons are all
  //   antialiased.
  const TextSystem& text = TextSystem::Default();
  const gfx::Caps caps;
  for (const bool dark : {false, true}) {
    for (const bool active : {true, false}) {
      auto frame = maclook::create_mac_look()->CreateWindowDecorator(text);
      ASSERT_NE(frame, nullptr);
      frame->SetContentSize({.w = 200, .h = 100});
      frame->SetTitle("Window");
      frame->SetFocus(active);
      const gfx::Rect bounds = frame->Bounds();
      const gfx::Rect area{
          .x0 = 0, .y0 = 0, .x1 = bounds.Width(), .y1 = bounds.Height()};
      const Palette palette = maclook::mac_palette(dark);
      gfx::Canvas canvas(area);
      canvas.FillRect(area,
                      {.color = palette.Get(BColorWhich::PanelBackground)});
      DrawContext context{.canvas = canvas,
                          .caps = caps,
                          .palette = palette,
                          .text = text,
                          .scale = 1};
      canvas.Save();
      canvas.Translate(-bounds.x0, -bounds.y0);
      frame->Draw(context);
      canvas.Restore();
      const gfx::DisplayListRef list = canvas.Finish();
      for (const float scale : {1.0F, 2.0F}) {
        const auto [reference, actual] = render_both(*list, scale);
        ASSERT_FALSE(reference.IsEmpty() || actual.IsEmpty());
        const test::RasterizerComparison alike =
            test::CompareRasterizers(reference, actual);
        EXPECT_TRUE(alike.passed)
            << (active ? "active" : "inactive") << (dark ? " dark" : " light")
            << " scale " << scale << ": " << alike.Describe();
      }
    }
  }
}

}  // namespace
