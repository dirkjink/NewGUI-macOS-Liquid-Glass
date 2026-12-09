// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

#include <libmaclook/mac_look.hpp>

#include <gtest/gtest.h>
#include <libngui/ControlLook.hpp>
#include <libngui/Error.hpp>
#include <libngui/FlatLook.hpp>
#include <libngui/LookRegistry.hpp>
#include <libngui/Palette.hpp>
#include <libngui/TextSystem.hpp>
#include <libngui/gfx/Backend.hpp>
#include <libngui/gfx/Canvas.hpp>
#include <libngui/gfx/Dump.hpp>
#include <libngui/gfx/Rect.hpp>
#include <libngui/test/LookCalls.hpp>

#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

using namespace ngui;

// What \a call records on a canvas of 100 x 40 with the default palette, as
// text, and the rectangle it leaves.
std::string recorded(const test::LookCall& call, ControlStateFlags flags,
                     gfx::Rect& rect) {
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 100, .y1 = 40});
  const gfx::Caps caps;
  DrawContext context{.canvas = canvas,
                      .caps = caps,
                      .palette = Palette::Default(),
                      .text = TextSystem::Default(),
                      .scale = 1};
  rect = {.x0 = 0, .y0 = 0, .x1 = 100, .y1 = 40};
  call.draw(context, rect, flags);
  return gfx::DumpText(*canvas.Finish());
}

// The drawing methods drawn in the macOS style (names of
// test::EveryLookCall()), each tested on its own (button_test.cpp,
// check_box_test.cpp, pop_up_test.cpp, slider_test.cpp)
const std::set<std::string, std::less<>> mac_style = {
    "DrawButtonFrame",
    "DrawButtonBackground",
    "DrawCheckBox",
    "DrawRadioButton",
    "DrawMenuFieldFrame",
    "DrawMenuFieldBackground",
    "DrawSliderBar",
    "DrawSliderThumb",
    "DrawStatusBar",
    "DrawGroupFrame",
    "DrawBorder",
    "DrawTabs",
    "DrawScrollBarBackground",
    "DrawScrollViewFrame",
    "DrawSliderTriangle",
    "DrawSliderHashMarks",
    "DrawTextControlBorder",
    "DrawButtonWithPopUpBackground",
    "DrawScrollBarThumb",
    "DrawScrollBarBorder",
    "DrawMenuBackground",
    "DrawMenuItemBackground",
    "DrawSplitter"};

bool contains(const std::vector<std::string>& ids, std::string_view id) {
  return std::ranges::find(ids, id) != ids.end();
}

TEST(MacLookTest, IdentifiesItselfAsTheMacLook) {
  // What is tested: Info() of the look create_mac_look() makes.
  // Success criteria: id "mac-liquid-glass" (mac_look_id), the name "macOS
  //   Liquid Glass", version 1 and conformance level C2.
  // Why it matters: The id is what the setting ngui.controlLook and
  //   Window::SetControlLook() name; it names Apple's design generation, so
  //   that a later design can be a look of its own. The level decides on which
  //   backends the registry offers the look (rule L9); C2 because the flat look
  //   draws the parts not yet drawn in the macOS style, with linear gradients.
  const auto look = maclook::create_mac_look();
  ASSERT_NE(look, nullptr);

  const LookInfo info = look->Info();

  EXPECT_EQ(info.id, "mac-liquid-glass");
  EXPECT_EQ(info.id, maclook::mac_look_id);
  EXPECT_EQ(info.displayName, "macOS Liquid Glass");
  EXPECT_EQ(info.version, 1U);
  EXPECT_EQ(info.required, ConformanceLevel::C2);
}

TEST(MacLookTest, RegistersOnceAndIsFoundForTheCoreProfile) {
  // What is tested: register_mac_look() in an empty registry, twice, and
  //   Find() of the look for a backend with the core profile.
  // Success criteria: The first registration succeeds and lists
  //   "mac-liquid-glass", the second is refused; Find() gives a look with
  //   that id.
  // Why it matters: An application registers the look at start; a second
  //   registration must not replace a look windows already draw with, and a
  //   look the registry cannot find would leave the application on the
  //   fallback look without notice.
  LookRegistry registry;

  EXPECT_TRUE(maclook::register_mac_look(registry));
  EXPECT_FALSE(maclook::register_mac_look(registry));

  EXPECT_TRUE(contains(registry.Ids(), "mac-liquid-glass"));
  const auto found = registry.Find(maclook::mac_look_id, gfx::Caps{});
  ASSERT_TRUE(found.has_value());
  EXPECT_EQ((*found)->Info().id, "mac-liquid-glass");
}

TEST(MacLookTest, LoadsAsLookPlugin) {
  // What is tested: LookRegistry::LoadPlugin() with the plugin this project
  //   builds (ngui-look-mac-liquid-glass).
  // Success criteria: The plugin loads with the id "mac-liquid-glass", and the
  // registry
  //   then finds the look under that id with the same info as
  //   create_mac_look()'s.
  // Why it matters: The plugin is how an application takes the look
  //   without linking it; a plugin with another build key, interface
  //   version or missing export is refused by the loader, and that must be
  //   noticed here, not by the application.
  LookRegistry registry;

  const auto id = registry.LoadPlugin(MACLOOK_PLUGIN_FILE);

  ASSERT_TRUE(id.has_value())
      << ErrorCodeName(id.error().code) << ": " << id.error().message;
  EXPECT_EQ(*id, "mac-liquid-glass");
  const auto found = registry.Find("mac-liquid-glass", gfx::Caps{});
  ASSERT_TRUE(found.has_value());
  EXPECT_EQ((*found)->Info().displayName,
            maclook::create_mac_look()->Info().displayName);
}

TEST(MacLookTest, DrawsWhatIsNotYetMacStyleAsTheFlatLook) {
  // What is tested: Every drawing method of the look with all its
  //   overloads (NewGUI's test::EveryLookCall()) that is not yet drawn in the
  //   macOS style (mac_style), drawn with the macOS look and with the flat
  //   look, normal, pressed, focused, activated and disabled.
  // Success criteria: Both looks record the same drawing commands and leave
  //   the same rectangle.
  // Why it matters: Until a control is drawn in the macOS style, the look
  //   hands it to the flat look; an argument forwarded wrongly (a swapped
  //   color, a lost border flag) would draw a control unlike either look.
  //   When a method is drawn in the macOS style, it leaves this test for one
  //   of its own.
  const auto mac = maclook::create_mac_look();
  const auto flat = CreateFlatLook();
  const std::vector<test::LookCall> mac_calls = test::EveryLookCall(*mac);
  const std::vector<test::LookCall> flat_calls = test::EveryLookCall(*flat);
  ASSERT_EQ(mac_calls.size(), flat_calls.size());

  for (std::size_t i = 0; i < mac_calls.size(); i++) {
    if (mac_style.contains(mac_calls[i].name)) {
      continue;
    }
    SCOPED_TRACE(mac_calls[i].name);
    for (const ControlStateFlags flags :
         {ControlStateFlags{}, ControlStateFlags{ControlState::Clicked},
          ControlStateFlags{ControlState::Focused},
          ControlStateFlags{ControlState::Activated},
          ControlStateFlags{ControlState::Disabled}}) {
      SCOPED_TRACE(flags.Raw());
      gfx::Rect mac_rect{};
      gfx::Rect flat_rect{};
      EXPECT_EQ(recorded(mac_calls[i], flags, mac_rect),
                recorded(flat_calls[i], flags, flat_rect));
      EXPECT_EQ(mac_rect, flat_rect);
    }
  }
}

TEST(MacLookTest, MeasuresAsTheFlatLook) {
  // What is tested: The metrics of the look: label alignment and spacings,
  //   the insets of every frame and background type with and without the
  //   default-button state.
  //   The frames of a button and a group, the slider bar's color and the
  //   scroll bar's width are the macOS look's own (button_test.cpp,
  //   box_test.cpp, slider_test.cpp, scroll_bar_test.cpp).
  // Success criteria: Every metric equals the flat look's.
  // Why it matters: The metrics decide the layout; a metric forwarded
  //   wrongly would move every view of a window once the look is switched,
  //   before any control is drawn in the macOS style.
  const auto mac = maclook::create_mac_look();
  const auto flat = CreateFlatLook();
  const TextSystem& text = TextSystem::Default();

  EXPECT_EQ(mac->DefaultLabelAlignment(), flat->DefaultLabelAlignment());
  EXPECT_EQ(mac->DefaultLabelSpacing(text), flat->DefaultLabelSpacing(text));
  EXPECT_EQ(mac->DefaultItemSpacing(text), flat->DefaultItemSpacing(text));
  for (const ControlStateFlags flags :
       {ControlStateFlags{}, ControlStateFlags{ControlState::DefaultButton}}) {
    for (int type = 0; type <= static_cast<int>(FrameType::TextControl);
         type++) {
      if (static_cast<FrameType>(type) == FrameType::Button ||
          static_cast<FrameType>(type) == FrameType::Group) {
        continue;
      }
      EXPECT_EQ(mac->FrameInsets(text, static_cast<FrameType>(type), flags),
                flat->FrameInsets(text, static_cast<FrameType>(type), flags))
          << type;
    }
    for (int type = 0;
         type <= static_cast<int>(BackgroundType::VerticalScrollBar); type++) {
      EXPECT_EQ(
          mac->BackgroundInsets(text, static_cast<BackgroundType>(type), flags),
          flat->BackgroundInsets(text, static_cast<BackgroundType>(type),
                                 flags))
          << type;
    }
  }
}

TEST(MacLookTest, ANonFiniteRectangleDrawsNothing) {
  // What is tested: Every drawing method of NewGUI's test kit
  //   (test::EveryLookCall(), test::EveryAddedLookCall()) that the look
  //   draws itself, in every state, on a rectangle whose left edge is NaN,
  //   light and dark; not DrawArrowShape() and DrawRaisedBorder(), which it
  //   hands to the flat look.
  // Success criteria: No call hands the canvas an operation it has to
  //   discard (gfx::Canvas::DiscardedOperations() stays 0): the look's
  //   methods return early, as gfx::Rect::IsEmpty() is true for NaN.
  // Why it matters: The look checks emptiness with IsEmpty() (decided
  //   2026-12-06, code-style analysis, open question 13); a NaN edge
  //   would otherwise pass a comparison like x0 >= x1 and the method would
  //   go on drawing operations the canvas drops one by one.
  const auto look = maclook::create_mac_look();
  const gfx::Caps caps;
  std::vector<test::LookCall> calls = test::EveryLookCall(*look);
  for (test::LookCall& call : test::EveryAddedLookCall(*look)) {
    calls.push_back(std::move(call));
  }
  for (const bool dark : {false, true}) {
    const Palette palette = maclook::mac_palette(dark);
    for (const test::LookCall& call : calls) {
      if (std::string_view(call.name) == "DrawArrowShape" ||
          std::string_view(call.name) == "DrawRaisedBorder") {
        continue;
      }
      for (const ControlStateFlags state : test::LookStates()) {
        gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 100, .y1 = 40});
        DrawContext context{.canvas = canvas,
                            .caps = caps,
                            .palette = palette,
                            .text = TextSystem::Default(),
                            .scale = 1};
        gfx::Rect rect{.x0 = std::numeric_limits<float>::quiet_NaN(),
                       .y0 = 0,
                       .x1 = 100,
                       .y1 = 40};
        call.draw(context, rect, state);
        EXPECT_EQ(canvas.DiscardedOperations(), 0U)
            << call.name << " flags " << state.Raw()
            << (dark ? " dark" : " light");
      }
    }
  }
}

}  // namespace
