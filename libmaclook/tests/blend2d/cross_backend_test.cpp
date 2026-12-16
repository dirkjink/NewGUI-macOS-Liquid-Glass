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
#include <libngui/gfx/blend2d_backend.hpp>
#include <libngui/gfx/canvas.hpp>
#include <libngui/gfx/display_list.hpp>
#include <libngui/gfx/extension/backend.hpp>
#include <libngui/gfx/rect.hpp>
#include <libngui/gfx/skia_backend.hpp>
#include <libngui/look/control_look.hpp>
#include <libngui/look/palette.hpp>
#include <libngui/look/window_decorator.hpp>
#include <libngui/test/image.hpp>
#include <libngui/test/image_compare.hpp>
#include <libngui/test/look_calls.hpp>
#include <libngui/test/render.hpp>
#include <libngui/text/text_system.hpp>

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
  auto reference = test::render_to_image(skia, list, scale);
  auto actual = test::render_to_image(blend2d, list, scale);
  if (!reference.has_value() || !actual.has_value()) {
    return {};
  }
  return {std::move(*reference), std::move(*actual)};
}

// \a draw on 100 x 40 over the window's background, light and dark, in every
// state of test::look_states(), at scale 1 and 2: Skia's and Blend2D's
// drawings look alike. Gives the number of pairs compared.
int expect_alike(const std::string& name,
                 const std::function<void(look::DrawContext&, gfx::Rect&,
                                          look::ControlStateFlags)>& draw) {
  const text::TextSystem& text = text::TextSystem::get_default();
  const gfx::extension::Caps caps;
  int compared = 0;
  for (const bool dark : {false, true}) {
    const look::Palette palette = maclook::mac_palette(dark);
    for (const look::ControlStateFlags state : test::look_states()) {
      gfx::Canvas canvas({0, 0, 100, 40});
      canvas.fill_rect(
          {0, 0, 100, 40},
          {.color = palette.get(look::ColorRole::panel_background)});
      look::DrawContext context{.canvas = canvas,
                                .caps = caps,
                                .palette = palette,
                                .text = text,
                                .scale = 1};
      gfx::Rect rect{4, 4, 96, 36};
      draw(context, rect, state);
      const gfx::DisplayListRef list = canvas.finish();
      for (const float scale : {1.0F, 2.0F}) {
        const auto [reference, actual] = render_both(*list, scale);
        EXPECT_FALSE(reference.is_empty() || actual.is_empty()) << name;
        const test::RasterizerComparison alike =
            test::compare_rasterizers(reference, actual);
        EXPECT_TRUE(alike.passed)
            << name << " flags " << state.raw() << (dark ? " dark" : " light")
            << " scale " << scale << ": " << alike.describe();
        compared++;
      }
    }
  }
  return compared;
}

TEST(CrossBackendTest, EveryDrawingMethodLooksTheSame) {
  // What is tested: Every drawing method of the macOS look in every state
  //   of NewGUI's test::look_states(), as NewGUI's test kit lists them:
  //   Haiku's (test::every_look_call()) and NewGUI's additions
  //   (test::every_added_look_call(): switch, stepper, tab view's pages,
  //   scroll bar over the content, menu shadow and check mark, column
  //   titles and sort indicator, latches, list rows of every kind, color
  //   well in its three styles), on 100 x 40 over the window's background,
  //   light and dark, at scale 1 and 2, rendered by Skia and by Blend2D.
  // Success criteria: Each pair looks alike as NewGUI's compare_rasterizers()
  //   judges two rasterizers: on average at most 3/255 apart, at most 0.5 %
  //   of the pixels more than 64/255; every image was rendered.
  // Why it matters: The look needs only NewGUI's core profile (level C2),
  //   so an application may run it on Blend2D (NGUI_BACKEND=blend2d); its
  //   measurements were checked with Skia only, and the two rasterizers may
  //   differ only where they antialias.
  const auto look = maclook::create_mac_look();
  int compared = 0;
  for (const test::LookCall& call : test::every_look_call(*look)) {
    compared += expect_alike(call.name, call.draw);
  }
  for (const test::LookCall& call : test::every_added_look_call(*look)) {
    compared += expect_alike(call.name, call.draw);
  }
  EXPECT_GT(compared, 0);
}

TEST(CrossBackendTest, TheWindowFrameLooksTheSame) {
  // What is tested: The look's window frame around a content of 200 x 100,
  //   titled "Window", active and inactive, light and dark, with its shadow,
  //   at scale 1 and 2, rendered by Skia and by Blend2D.
  // Success criteria: Each pair looks alike (compare_rasterizers(), as above).
  // Why it matters: The frame is drawn by the look too (NGUI_WINDOW_FRAMES=
  //   look); its rounded outline, shadow rings and round buttons are all
  //   antialiased.
  const text::TextSystem& text = text::TextSystem::get_default();
  const gfx::extension::Caps caps;
  for (const bool dark : {false, true}) {
    for (const bool active : {true, false}) {
      auto frame = maclook::create_mac_look()->create_window_decorator(text);
      ASSERT_NE(frame, nullptr);
      frame->set_content_size({200, 100});
      frame->set_title("Window");
      frame->set_focus(active);
      const gfx::Rect bounds = frame->bounds();
      const gfx::Rect area{0, 0, bounds.width(), bounds.height()};
      const look::Palette palette = maclook::mac_palette(dark);
      gfx::Canvas canvas(area);
      canvas.fill_rect(
          area, {.color = palette.get(look::ColorRole::panel_background)});
      look::DrawContext context{.canvas = canvas,
                                .caps = caps,
                                .palette = palette,
                                .text = text,
                                .scale = 1};
      canvas.save();
      canvas.translate(-bounds.x0, -bounds.y0);
      frame->draw(context);
      canvas.restore();
      const gfx::DisplayListRef list = canvas.finish();
      for (const float scale : {1.0F, 2.0F}) {
        const auto [reference, actual] = render_both(*list, scale);
        ASSERT_FALSE(reference.is_empty() || actual.is_empty());
        const test::RasterizerComparison alike =
            test::compare_rasterizers(reference, actual);
        EXPECT_TRUE(alike.passed)
            << (active ? "active" : "inactive") << (dark ? " dark" : " light")
            << " scale " << scale << ": " << alike.describe();
      }
    }
  }
}

}  // namespace
