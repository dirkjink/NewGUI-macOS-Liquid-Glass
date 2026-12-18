// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The text field in the macOS style: draw_text_control_border() and
// text_control_insets(), as recorded drawing commands, rendered by Skia against
// the reference images of mac-reference/ (docs/mac-look-measurements.md), and
// as widgets::TextField draws it in a window in the macOS look.

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>
#include <support/scheme_half.hpp>

#include <gtest/gtest.h>
#include <libngui/app_defs.hpp>
#include <libngui/gfx/canvas.hpp>
#include <libngui/gfx/color.hpp>
#include <libngui/gfx/display_list.hpp>
#include <libngui/gfx/dump.hpp>
#include <libngui/gfx/extension/backend.hpp>
#include <libngui/gfx/rect.hpp>
#include <libngui/gfx/skia_backend.hpp>
#include <libngui/look/control_look.hpp>
#include <libngui/look/look_registry.hpp>
#include <libngui/look/palette.hpp>
#include <libngui/message.hpp>
#include <libngui/test/gtest.hpp>
#include <libngui/test/image.hpp>
#include <libngui/test/image_compare.hpp>
#include <libngui/test/render.hpp>
#include <libngui/text/text_system.hpp>
#include <libngui/widgets/text_field.hpp>
#include <libngui/widgets/text_view.hpp>
#include <libngui/window.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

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

// The macOS look for \a window.
void use_mac_look(Window& window) {
  static const bool registered =
      maclook::register_mac_look(look::LookRegistry::get_default()).has_value();
  (void)registered;
  ASSERT_TRUE(window.set_control_look(maclook::mac_look_id).has_value());
}

TEST(TextFieldTest, TheFieldIsARoundedRingAroundTheText) {
  // What is tested: draw_text_control_border() of a rectangle 144 x 28,
  //   normal and focused; text_control_insets(); a widgets::TextField in a
  //   window in the macOS look, laid out 200 wide.
  // Success criteria: The field lies 2 in from the rectangle (the room for
  //   the focus ring), 140 x 24: a ring rounded 6 and the document's color
  //   inside it, and the rectangle shrinks to inside the ring (3). Focused,
  //   the focus ring (the focus color at half opacity) also lies over it,
  //   from the rectangle's edge to 3.5 in, rounded 8 outside and 4.5
  //   inside (desktop-fokus-textfeld-nativ.*.png: 2 outside the field, 1.5
  //   over it). The text lies 4 in from the field's sides and 3 from its top
  //   and bottom; in the window the control is 26 high (the field macOS's
  //   24 at 13 points, 22 at NewGUI's 12, and the room) and its text view
  //   sits at (6, 5) to (194, 21).
  // Why it matters: The text view fills its rectangle with the document's
  //   color; the room around it keeps the rounded corners free, which a
  //   margin of 2 (Haiku's) would cover. macOS's focus ring reaches beyond
  //   the field, so the control holds the room for it.
  const auto look = maclook::create_mac_look();
  const look::Palette palette = maclook::mac_palette(false);
  const gfx::Color base = palette.get(look::ColorRole::panel_background);
  const auto recorded = [&](look::ControlStateFlags flags, gfx::Rect& rect) {
    gfx::Canvas canvas({0, 0, 160, 40});
    const gfx::extension::Caps caps;
    look::DrawContext context{.canvas = canvas,
                              .caps = caps,
                              .palette = palette,
                              .text = text::TextSystem::get_default(),
                              .scale = 1};
    look->draw_text_control_border(context, rect, base, flags,
                                   look::all_borders);
    return gfx::dump_text(*canvas.finish());
  };
  gfx::Rect normal_rect{0, 0, 144, 28};
  gfx::Rect focused_rect{0, 0, 144, 28};
  const std::string normal = recorded({}, normal_rect);
  const std::string focused =
      recorded(look::ControlState::focused, focused_rect);

  Window window({0, 0, 300, 100}, "field");
  use_mac_look(window);
  auto* field = dynamic_cast<widgets::TextField*>(window.add_child(
      std::make_unique<widgets::TextField>("text", "", "Text", nullptr)));
  field->resize_to(200, field->preferred_size().h);
  field->layout(true);

  EXPECT_EQ(count(normal, "FillRing outer=[2 2 142 26] radii=(6 6 6 6)"), 1)
      << normal;
  EXPECT_EQ(count(normal, "color=(1 1 1 1)"), 1) << normal;
  EXPECT_EQ(count(normal, "FillRing"), 1) << normal;
  EXPECT_EQ(normal_rect, (gfx::Rect{3, 3, 141, 25}));
  EXPECT_EQ(count(focused,
                  "FillRing outer=[0 0 144 28] radii=(8 8 8 8) "
                  "inner=[3.5 3.5 140.5 24.5] radii=(4.5 4.5 4.5 4.5)"),
            1)
      << focused;
  EXPECT_EQ(count(focused, " 0.5)"), 1) << focused;
  EXPECT_EQ(focused_rect, normal_rect);
  EXPECT_EQ(look->text_control_insets(text::TextSystem::get_default()),
            (look::Insets{6, 5, 6, 5}));
  EXPECT_EQ(field->preferred_size().h, 26);
  EXPECT_EQ(field->text_view()->frame(), (gfx::Rect{6, 5, 194, 21}));
}

// The placeholder text system with other vertical metrics: those of a real
// font, for the room its line needs.
class TallTextSystem final : public text::TextSystem {
 public:
  explicit TallTextSystem(text::FontHeight height) : height_(height) {}

  [[nodiscard]] float font_size(text::FontRole role) const override {
    return inner_->font_size(role);
  }
  [[nodiscard]] text::FontHeight height(
      text::FontRole /*role*/) const override {
    return height_;
  }
  [[nodiscard]] float string_width(std::string_view text,
                                   text::FontRole role) const override {
    return inner_->string_width(text, role);
  }
  [[nodiscard]] std::string truncate(std::string_view text, float width,
                                     text::TruncationMode mode,
                                     text::FontRole role) const override {
    return inner_->truncate(text, width, mode, role);
  }
  [[nodiscard]] text::ShapedText shape(std::string_view text,
                                       text::FontRole role) const override {
    return inner_->shape(text, role);
  }

 private:
  const text::TextSystem* inner_ = &text::TextSystem::get_default();
  text::FontHeight height_;
};

TEST(TextFieldTest, TheLineOfARealFontFitsIntoTheField) {
  // What is tested: text_control_insets() and control_height() of the text
  //   field, and a widgets::TextField in a window in the macOS look, with the
  //   vertical metrics of Noto Sans at 12 (NewGUI's bundled font: ascent
  //   12.83, descent 3.52) and of a taller font (ascent 16, descent 5).
  // Success criteria: With Noto Sans the field stays 22 high (the control
  //   26 with the room of 2 for the focus ring around it) and its text view
  //   moves to 1 from the field's top and bottom (20 high), room for
  //   widgets::TextView's line of 18 and its 1 above and below; the taller font
  //   makes the field 26 high (its line of 22, 1 above and below, the
  //   ring; the control 30), the text view again 1 from the field's edges.
  // Why it matters: On macOS the descenders of "Otto Gugenheim" were cut
  //   off (docs/desktop-test-macos.md): the text view kept 3 from top and
  //   bottom and was 16 high, too low for Noto Sans' line.
  struct Case {
    text::FontHeight height;
    float field;
    float inset;
  };
  for (const Case& c :
       {Case{.height = {.ascent = 12.83F, .descent = 3.52F, .leading = 0},
             .field = 26,
             .inset = 3},
        Case{.height = {.ascent = 16, .descent = 5, .leading = 0},
             .field = 30,
             .inset = 3}}) {
    SCOPED_TRACE(c.field);
    const TallTextSystem text(c.height);
    text::TextSystem::set_default(&text);
    const auto look = maclook::create_mac_look();
    EXPECT_EQ(look->control_height(look::ControlKind::text_control, text),
              c.field);
    EXPECT_EQ(look->text_control_insets(text),
              (look::Insets{6, c.inset, 6, c.inset}));
    {
      Window window({0, 0, 300, 100}, "field");
      use_mac_look(window);
      auto* field = dynamic_cast<widgets::TextField*>(
          window.add_child(std::make_unique<widgets::TextField>(
              "text", "", "Otto Gugenheim", nullptr)));
      field->resize_to(200, field->preferred_size().h);
      field->layout(true);
      const widgets::TextView* view = field->text_view();
      EXPECT_EQ(field->preferred_size().h, c.field);
      EXPECT_EQ(view->frame(), (gfx::Rect{6, c.inset, 194, c.field - c.inset}));
      EXPECT_LE(view->line_height(0) + 2, view->frame().height());
    }
    text::TextSystem::set_default(nullptr);
  }
}

TEST(TextFieldTest, SelectedTextLiesOnMacOSsBlue) {
  // What is tested: text_selection_background() light and dark and
  //   highlights_menu_field_label(); a text view with "Hello" selected,
  //   focused in an active window in the macOS look, recorded with the
  //   light palette.
  // Success criteria: The selection is #B3D7FF light and #3F638B dark,
  //   also with another system's accent (52, 199, 89), and with macOS's
  //   green accent (#62BA46) macOS's tone of it, #D0EAC8 / #5C7654; a
  //   menu field's label is not highlighted. The text view fills its
  //   selection light blue, not inverted (black).
  // Why it matters: macOS marks selected text light blue under the text;
  //   Haiku's inversion made it black (docs/desktop-test-macos.md).
  const auto look = maclook::create_mac_look();
  const auto selection = [&look](bool dark) {
    return look->text_selection_background(maclook::mac_palette(dark),
                                           look::ControlState::focused);
  };
  const std::optional<gfx::Color> light_selection = selection(false);
  const std::optional<gfx::Color> dark_selection = selection(true);
  ASSERT_TRUE(light_selection.has_value());
  ASSERT_TRUE(dark_selection.has_value());
  // NOLINTNEXTLINE(bugprone-unchecked-optional-access): asserted above
  EXPECT_EQ(*light_selection, gfx::Color::from_rgba8(0xB3, 0xD7, 0xFF, 255));
  // NOLINTNEXTLINE(bugprone-unchecked-optional-access): asserted above
  EXPECT_EQ(*dark_selection, gfx::Color::from_rgba8(0x3F, 0x63, 0x8B, 255));
  const auto accented = [&look](bool dark, std::uint8_t r, std::uint8_t g,
                                std::uint8_t b) {
    return look->text_selection_background(
        maclook::mac_palette(dark, gfx::Color::from_rgba8(r, g, b, 255)),
        look::ControlState::focused);
  };
  EXPECT_EQ(accented(false, 52, 199, 89),
            gfx::Color::from_rgba8(0xB3, 0xD7, 0xFF, 255));
  EXPECT_EQ(accented(false, 0x62, 0xBA, 0x46),
            gfx::Color::from_rgba8(0xD0, 0xEA, 0xC8, 255));
  EXPECT_EQ(accented(true, 0x62, 0xBA, 0x46),
            gfx::Color::from_rgba8(0x5C, 0x76, 0x54, 255));
  EXPECT_FALSE(look->highlights_menu_field_label());

  Window window({0, 0, 300, 100}, "selection");
  use_mac_look(window);
  auto* view = dynamic_cast<widgets::TextView*>(
      window.add_child(std::make_unique<widgets::TextView>(
          gfx::Rect{10, 10, 210, 40}, "text", gfx::Rect{0, 0, 200, 30})));
  view->set_text("Hello");
  view->make_focus(true);
  Message activated(msg_window_activated);
  EXPECT_TRUE(activated.add_bool("active", true));
  window.dispatch_message(&activated, &window);
  view->select(0, 5);
  const gfx::extension::Caps caps;
  const std::string dump = gfx::dump_text(
      *view->record_tree({.caps = caps,
                          .palette = maclook::mac_palette(false),
                          .text = text::TextSystem::get_default(),
                          .scale = 1}));
  EXPECT_EQ(count(dump, "color=(0.702 0.843 1 1)"), 1) << dump;
}

TEST(TextFieldTest, MatchesTheReferenceImages) {
  // What is tested: The text field of macOS 26, light and dark, rendered
  //   by Skia at scale 2 in the size and place of the reference images
  //   (mac-reference/textfield.*.2x.png: the field 140 x 22 at (12, 12),
  //   its ring 1 outside it), compared pixel by pixel in the ring and 2
  //   points around it except the selected text, which the text view
  //   draws.
  // Success criteria: At least 97 % of the compared pixels are within 6 of
  //   the reference in every component. Measured: 99.5 % light and 99.2 %
  //   dark; the rest are the corners, which macOS rounds as a continuous
  //   curve.
  // Why it matters: The reference images are what the look imitates; this
  //   ties the ring's color, width and radius and the field's color to
  //   them.
  const auto look = maclook::create_mac_look();
  for (const bool dark : {false, true}) {
    const std::string file =
        std::string("textfield") + (dark ? ".dark" : ".light") + ".2x.png";
    SCOPED_TRACE(file);
    const auto expected = read_reference(file);
    ASSERT_TRUE(expected.has_value()) << expected.error().message;
    const look::Palette palette = maclook::mac_palette(dark);
    gfx::Canvas canvas(
        {0, 0, to_points(expected->width()), to_points(expected->height())});
    const gfx::extension::Caps caps;
    look::DrawContext context{.canvas = canvas,
                              .caps = caps,
                              .palette = palette,
                              .text = text::TextSystem::get_default(),
                              .scale = 2};
    // the field with the room for the focus ring around it
    gfx::Rect rect{9, 9, 155, 37};
    look->draw_text_control_border(
        context, rect, palette.get(look::ColorRole::panel_background), {},
        look::all_borders);
    gfx::SkiaBackend backend;
    const auto image = test::render_to_image(backend, *canvas.finish(), 2,
                                             background_of(*expected));
    ASSERT_TRUE(image.has_value()) << image.error().message;

    // the field and 2 points around it, without the selected text
    const Agreement agreement =
        compare(*image, *expected, 6, [](std::int32_t x, std::int32_t y) {
          const bool text = x >= 32 && x < 92 && y >= 26 && y < 66;
          return x >= 18 && x < 310 && y >= 18 && y < 74 && !text;
        });
    EXPECT_TRUE(agreement.at_least(97))
        << agreement.matching << " of " << agreement.compared;
  }
}

TEST(TextFieldTest, MatchesItsSnapshot) {
  // What is tested: Text fields 140 x 22 drawn with draw_text_control_border()
  //   - normal, focused and disabled - light and dark, rendered by Skia at
  //   scale 1 and 2 against
  //   TextFieldTest_TextFields.mac-liquid-glass.{light,dark}.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference images show one field; the snapshot pins
  //   the focus ring and the disabled field.
  const auto look = maclook::create_mac_look();
  const auto states = std::to_array<look::ControlStateFlags>(
      {{}, look::ControlState::focused, look::ControlState::disabled});
  gfx::Canvas canvas({0, 0, 2 * 170, 3 * 34});
  const gfx::extension::Caps caps;
  for (int scheme = 0; scheme < 2; scheme++) {
    const look::Palette palette = maclook::mac_palette(scheme != 0);
    look::DrawContext context{.canvas = canvas,
                              .caps = caps,
                              .palette = palette,
                              .text = text::TextSystem::get_default(),
                              .scale = 1};
    const float left = static_cast<float>(scheme) * 170.0F;
    canvas.fill_rect({left, 0, left + 170, 3 * 34},
                     {.color = palette.get(look::ColorRole::panel_background)});
    for (int row = 0; row < 3; row++) {
      const float top = static_cast<float>(row) * 34.0F;
      gfx::Rect rect{left + 15, top + 6, left + 155, top + 28};
      look->draw_text_control_border(
          context, rect, palette.get(look::ColorRole::panel_background),
          states.at(static_cast<std::size_t>(row)), look::all_borders);
    }
  }
  const gfx::DisplayListRef list = canvas.finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::render_to_image(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    for (const bool dark_half : {false, true}) {
      LIBNGUI_EXPECT_IMAGE_SNAPSHOT(
          maclook_test::scheme_half(
              *image, maclook_test::SchemeSplit::left_right, dark_half),
          "TextFields",
          {.look = "mac-liquid-glass",
           .scheme = dark_half ? "dark" : "light",
           .backend = "skia",
           .scale = scale,
           .tolerance = test::Tolerance::anti_aliased()});
    }
  }
}

}  // namespace
