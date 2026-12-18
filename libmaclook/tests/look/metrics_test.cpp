// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The sizes of the macOS look (NewGUI specification 18.13): the heights of
// buttons, popup buttons, text fields and tabs (control_height()), as the
// controls take them in a window in the macOS look, and those controls
// together, rendered by Skia.

#include <libmaclook/mac_look.hpp>
#include <support/scheme_half.hpp>

#include <gtest/gtest.h>
#include <libngui/gfx/canvas.hpp>
#include <libngui/gfx/display_list.hpp>
#include <libngui/gfx/extension/backend.hpp>
#include <libngui/gfx/rect.hpp>
#include <libngui/gfx/skia_backend.hpp>
#include <libngui/interface_defs.hpp>
#include <libngui/look/control_look.hpp>
#include <libngui/look/look_registry.hpp>
#include <libngui/look/palette.hpp>
#include <libngui/test/gtest.hpp>
#include <libngui/test/image_compare.hpp>
#include <libngui/test/render.hpp>
#include <libngui/text/text_system.hpp>
#include <libngui/view.hpp>
#include <libngui/widgets/button.hpp>
#include <libngui/widgets/check_box.hpp>
#include <libngui/widgets/menu.hpp>
#include <libngui/widgets/menu_field.hpp>
#include <libngui/widgets/menu_item.hpp>
#include <libngui/widgets/scroll_bar.hpp>
#include <libngui/widgets/slider.hpp>
#include <libngui/widgets/tab_view.hpp>
#include <libngui/widgets/text_field.hpp>
#include <libngui/window.hpp>

#include <cmath>
#include <memory>
#include <utility>

namespace {

using namespace ngui;

// The macOS look for \a window.
void use_mac_look(Window& window) {
  static const bool registered =
      maclook::register_mac_look(look::LookRegistry::get_default()).has_value();
  (void)registered;
  ASSERT_TRUE(window.set_control_look(maclook::mac_look_id).has_value());
}

// A menu with the item "First", marked.
std::unique_ptr<widgets::Menu> menu() {
  auto menu = std::make_unique<widgets::Menu>("menu");
  menu->set_label_from_marked(true);
  auto item = std::make_unique<widgets::MenuItem>("First", nullptr);
  item->set_marked(true);
  (void)menu->add_item(std::move(item));
  return menu;
}

TEST(MetricsTest, TheControlsHaveMacOSsHeights) {
  // What is tested: control_height() at the plain font's size and at 13
  //   points (macOS's system font) scaled from it; a button, a popup button,
  //   a text field and a tab view in a window in the macOS look.
  // Success criteria: At 13 points the bezels are macOS's 24 (button and
  //   popup button 24 plus the focus ring's frame of 3 and 3), the text
  //   field 24 with its ring (22 inside) plus the focus ring's room of 2
  //   and 2, the tabs 24. At the plain font's size they are scaled by
  //   size / 13, rounded (the frames rounded up, the room not scaled); the
  //   controls in the window are that high, the tabs too (tab_height() one
  //   less, Haiku's measure).
  // Why it matters: Haiku's controls compute their heights from the font
  //   (a button 1.8 times the text); macOS's are fixed per size, and a
  //   layout of the macOS look should be as tall as macOS's.
  const auto look = maclook::create_mac_look();
  const text::TextSystem& text = text::TextSystem::get_default();
  const float scale = text.font_size(text::FontRole::plain) / 13;
  const float frame =
      2 * std::ceil(3 * text.font_size(text::FontRole::plain) / 13);
  const float button = std::round(24 * scale) + frame;
  const float field = std::round(24 * scale) + (2 * 2);

  Window window({0, 0, 400, 300}, "metrics");
  use_mac_look(window);
  auto* push_button = dynamic_cast<widgets::Button*>(window.add_child(
      std::make_unique<widgets::Button>("button", "OK", nullptr)));
  auto* pop_up = dynamic_cast<widgets::MenuField*>(window.add_child(
      std::make_unique<widgets::MenuField>("popup", "", menu())));
  auto* text_control = dynamic_cast<widgets::TextField*>(window.add_child(
      std::make_unique<widgets::TextField>("text", "", "Text", nullptr)));
  auto* tabs = dynamic_cast<widgets::TabView*>(window.add_child(
      std::make_unique<widgets::TabView>(gfx::Rect{0, 100, 300, 250}, "tabs")));
  tabs->add_tab(std::make_unique<View>("page", ViewFlag::will_draw));

  EXPECT_EQ(look->control_height(look::ControlKind::button, text), button);
  EXPECT_EQ(look->control_height(look::ControlKind::menu_field, text), button);
  EXPECT_EQ(look->control_height(look::ControlKind::text_control, text), field);
  EXPECT_EQ(look->control_height(look::ControlKind::tab_bar, text),
            std::round(24 * scale));
  EXPECT_EQ(push_button->preferred_size().h, button);
  EXPECT_EQ(pop_up->preferred_size().h, button);
  EXPECT_EQ(text_control->preferred_size().h, field);
  EXPECT_EQ(tabs->tab_height(), std::round(24 * scale) - 1);
}

TEST(MetricsTest, MatchesItsSnapshot) {
  // What is tested: A window in the macOS look with a button, a pull-down
  //   button, a popup button, a text field, a check box, a slider with
  //   eleven tick marks below and a scroll bar (over the content, shown as
  //   it scrolls), each at its preferred height, light and dark side by
  //   side (each in a window made while the application's colors are the
  //   macOS palette of that scheme, as the text view takes its colors from
  //   them), rendered by Skia at scale 1 and 2 against
  //   MetricsTest_Controls.mac-liquid-glass.{light,dark}.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The other tests draw each control alone; this pins
  //   them as the controls lay them out in the macOS look, at its sizes.
  const gfx::extension::Caps caps;
  gfx::Canvas canvas({0, 0, 440, 230});
  const look::Palette previous = look::Palette::current();
  for (int scheme = 0; scheme < 2; scheme++) {
    const look::Palette palette = maclook::mac_palette(scheme != 0);
    look::Palette::set_current(palette);
    Window window({0, 0, 440, 230}, "controls");
    use_mac_look(window);
    const float left = static_cast<float>(scheme) * 220.0F;
    canvas.fill_rect({left, 0, left + 220, 230},
                     {.color = palette.get(look::ColorRole::panel_background)});
    float top = 8;
    const auto place = [&](std::unique_ptr<View> made, float width) {
      View* view = window.add_child(std::move(made));
      view->move_to({left + 10, top});
      view->resize_to(width, view->preferred_size().h);
      view->layout(true);
      canvas.draw_list(
          view->record_tree({.caps = caps,
                             .palette = palette,
                             .text = text::TextSystem::get_default(),
                             .scale = 1}),
          {view->frame().x0, view->frame().y0});
      top += view->frame().height() + 6;
    };
    place(std::make_unique<widgets::Button>("button", "OK", nullptr), 90);
    auto pull_down =
        std::make_unique<widgets::Button>("pull-down", "Actions", nullptr);
    pull_down->set_behavior(widgets::Button::Behavior::pop_up);
    place(std::move(pull_down), 120);
    place(std::make_unique<widgets::MenuField>("popup", "", menu()), 120);
    place(std::make_unique<widgets::TextField>("text", "", "Text", nullptr),
          180);
    place(std::make_unique<widgets::CheckBox>("check", "Check", nullptr), 120);
    auto slider = std::make_unique<widgets::Slider>(
        "slider", "", nullptr, 0, 10, layout::Orientation::horizontal);
    slider->set_hash_marks(HashMarkLocation::bottom_or_right);
    slider->set_hash_mark_count(11);
    slider->set_value(4);
    place(std::move(slider), 180);
    // over the content (the look's style) it shows while it scrolls:
    // placed, then scrolled and drawn again
    auto made = std::make_unique<widgets::ScrollBar>(
        "bar", nullptr, 0.0F, 100.0F, layout::Orientation::horizontal);
    made->set_proportion(0.3F);
    widgets::ScrollBar* bar = made.get();
    const float bar_top = top;
    place(std::move(made), 180);
    bar->set_value(40.0F);
    canvas.draw_list(bar->record_tree({.caps = caps,
                                       .palette = palette,
                                       .text = text::TextSystem::get_default(),
                                       .scale = 1}),
                     {bar->frame().x0, bar_top});
  }
  look::Palette::set_current(previous);
  const gfx::DisplayListRef list = canvas.finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::render_to_image(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    for (const bool dark_half : {false, true}) {
      LIBNGUI_EXPECT_IMAGE_SNAPSHOT(
          maclook_test::scheme_half(
              *image, maclook_test::SchemeSplit::left_right, dark_half),
          "Controls",
          {.look = "mac-liquid-glass",
           .scheme = dark_half ? "dark" : "light",
           .backend = "skia",
           .scale = scale,
           .tolerance = test::Tolerance::anti_aliased()});
    }
  }
}

}  // namespace
