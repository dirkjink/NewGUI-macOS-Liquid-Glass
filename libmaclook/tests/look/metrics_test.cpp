// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The sizes of the macOS look (NewGUI specification 18.13): the heights of
// buttons, popup buttons, text fields and tabs (ControlHeight()), as the
// controls take them in a window in the macOS look, and those controls
// together, rendered by Skia.

#include <libmaclook/mac_look.hpp>

#include <gtest/gtest.h>
#include <libngui/Button.hpp>
#include <libngui/CheckBox.hpp>
#include <libngui/ControlLook.hpp>
#include <libngui/InterfaceDefs.hpp>
#include <libngui/LookRegistry.hpp>
#include <libngui/Menu.hpp>
#include <libngui/MenuField.hpp>
#include <libngui/MenuItem.hpp>
#include <libngui/Palette.hpp>
#include <libngui/ScrollBar.hpp>
#include <libngui/Slider.hpp>
#include <libngui/TabView.hpp>
#include <libngui/TextControl.hpp>
#include <libngui/TextSystem.hpp>
#include <libngui/View.hpp>
#include <libngui/Window.hpp>
#include <libngui/gfx/Backend.hpp>
#include <libngui/gfx/Canvas.hpp>
#include <libngui/gfx/DisplayList.hpp>
#include <libngui/gfx/Rect.hpp>
#include <libngui/gfx/SkiaBackend.hpp>
#include <libngui/test/GTest.hpp>
#include <libngui/test/ImageCompare.hpp>
#include <libngui/test/Render.hpp>

#include <cmath>
#include <memory>
#include <utility>

namespace {

using namespace ngui;

// The macOS look for \a window.
void use_mac_look(BWindow& window) {
  static const bool registered =
      maclook::register_mac_look(LookRegistry::Default());
  (void)registered;
  ASSERT_TRUE(window.SetControlLook(maclook::mac_look_id).has_value());
}

// A menu with the item "First", marked.
std::unique_ptr<BMenu> menu() {
  auto menu = std::make_unique<BMenu>("menu");
  menu->SetLabelFromMarked(true);
  auto item = std::make_unique<BMenuItem>("First", nullptr);
  item->SetMarked(true);
  (void)menu->AddItem(std::move(item));
  return menu;
}

TEST(MetricsTest, TheControlsHaveMacOSsHeights) {
  // What is tested: ControlHeight() at the plain font's size and at 13
  //   points (macOS's system font) scaled from it; a button, a popup button,
  //   a text field and a tab view in a window in the macOS look.
  // Success criteria: At 13 points the bezels are macOS's 24 (button and
  //   popup button 24 plus the focus ring's frame of 3 and 3), the text
  //   field 24 with its ring (22 inside) plus the focus ring's room of 2
  //   and 2, the tabs 24. At the plain font's size they are scaled by
  //   size / 13, rounded (the frames rounded up, the room not scaled); the
  //   controls in the window are that high, the tabs too (TabHeight() one
  //   less, Haiku's measure).
  // Why it matters: Haiku's controls compute their heights from the font
  //   (a button 1.8 times the text); macOS's are fixed per size, and a
  //   layout of the macOS look should be as tall as macOS's.
  const auto look = maclook::create_mac_look();
  const TextSystem& text = TextSystem::Default();
  const float scale = text.FontSize(FontRole::Plain) / 13;
  const float frame = 2 * std::ceil(3 * text.FontSize(FontRole::Plain) / 13);
  const float button = std::round(24 * scale) + frame;
  const float field = std::round(24 * scale) + (2 * 2);

  BWindow window({.x0 = 0, .y0 = 0, .x1 = 400, .y1 = 300}, "metrics");
  use_mac_look(window);
  auto* push_button = dynamic_cast<BButton*>(
      window.AddChild(std::make_unique<BButton>("button", "OK", nullptr)));
  auto* pop_up = dynamic_cast<BMenuField*>(
      window.AddChild(std::make_unique<BMenuField>("popup", "", menu())));
  auto* text_control = dynamic_cast<BTextControl*>(window.AddChild(
      std::make_unique<BTextControl>("text", "", "Text", nullptr)));
  auto* tabs =
      dynamic_cast<BTabView*>(window.AddChild(std::make_unique<BTabView>(
          gfx::Rect{.x0 = 0, .y0 = 100, .x1 = 300, .y1 = 250}, "tabs")));
  tabs->AddTab(std::make_unique<BView>("page", BViewFlag::WillDraw));

  EXPECT_EQ(look->ControlHeight(ControlKind::Button, text), button);
  EXPECT_EQ(look->ControlHeight(ControlKind::MenuField, text), button);
  EXPECT_EQ(look->ControlHeight(ControlKind::TextControl, text), field);
  EXPECT_EQ(look->ControlHeight(ControlKind::TabBar, text),
            std::round(24 * scale));
  EXPECT_EQ(push_button->PreferredSize().h, button);
  EXPECT_EQ(pop_up->PreferredSize().h, button);
  EXPECT_EQ(text_control->PreferredSize().h, field);
  EXPECT_EQ(tabs->TabHeight(), std::round(24 * scale) - 1);
}

TEST(MetricsTest, MatchesItsSnapshot) {
  // What is tested: A window in the macOS look with a button, a pull-down
  //   button, a popup button, a text field, a check box, a slider with
  //   eleven tick marks below and a scroll bar (over the content, shown as
  //   it scrolls), each at its preferred height, light and dark side by
  //   side (each in a window made while the application's colors are the
  //   macOS palette of that scheme, as the text view takes its colors from
  //   them), rendered by Skia at scale 1 and 2 against
  //   MetricsTest_Controls.mac-liquid-glass.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The other tests draw each control alone; this pins
  //   them as the controls lay them out in the macOS look, at its sizes.
  const gfx::Caps caps;
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 440, .y1 = 230});
  const Palette previous = Palette::Current();
  for (int scheme = 0; scheme < 2; scheme++) {
    const Palette palette = maclook::mac_palette(scheme != 0);
    Palette::SetCurrent(palette);
    BWindow window({.x0 = 0, .y0 = 0, .x1 = 440, .y1 = 230}, "controls");
    use_mac_look(window);
    const float left = static_cast<float>(scheme) * 220.0F;
    canvas.FillRect({.x0 = left, .y0 = 0, .x1 = left + 220, .y1 = 230},
                    {.color = palette.Get(BColorWhich::PanelBackground)});
    float top = 8;
    const auto place = [&](std::unique_ptr<BView> made, float width) {
      BView* view = window.AddChild(std::move(made));
      view->MoveTo({.x = left + 10, .y = top});
      view->ResizeTo(width, view->PreferredSize().h);
      view->Layout(true);
      canvas.DrawList(view->RecordTree({.caps = caps,
                                        .palette = palette,
                                        .text = TextSystem::Default(),
                                        .scale = 1}),
                      {.x = view->Frame().x0, .y = view->Frame().y0});
      top += view->Frame().Height() + 6;
    };
    place(std::make_unique<BButton>("button", "OK", nullptr), 90);
    auto pull_down = std::make_unique<BButton>("pull-down", "Actions", nullptr);
    pull_down->SetBehavior(BButton::BBehavior::PopUp);
    place(std::move(pull_down), 120);
    place(std::make_unique<BMenuField>("popup", "", menu()), 120);
    place(std::make_unique<BTextControl>("text", "", "Text", nullptr), 180);
    place(std::make_unique<BCheckBox>("check", "Check", nullptr), 120);
    auto slider = std::make_unique<BSlider>("slider", "", nullptr, 0, 10,
                                            BOrientation::Horizontal);
    slider->SetHashMarks(BHashMarkLocation::BottomOrRight);
    slider->SetHashMarkCount(11);
    slider->SetValue(4);
    place(std::move(slider), 180);
    // over the content (the look's style) it shows while it scrolls:
    // placed, then scrolled and drawn again
    auto made = std::make_unique<BScrollBar>("bar", nullptr, 0.0F, 100.0F,
                                             BOrientation::Horizontal);
    made->SetProportion(0.3F);
    BScrollBar* bar = made.get();
    const float bar_top = top;
    place(std::move(made), 180);
    bar->SetValue(40.0F);
    canvas.DrawList(bar->RecordTree({.caps = caps,
                                     .palette = palette,
                                     .text = TextSystem::Default(),
                                     .scale = 1}),
                    {.x = bar->Frame().x0, .y = bar_top});
  }
  Palette::SetCurrent(previous);
  const gfx::DisplayListRef list = canvas.Finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::RenderToImage(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    EXPECT_IMAGE_SNAPSHOT(*image, "Controls",
                          {.look = "mac-liquid-glass",
                           .backend = "skia",
                           .scale = scale,
                           .tolerance = test::Tolerance::AntiAliased()});
  }
}

}  // namespace
