// Copyright 2026, The NewGUI Authors. All rights reserved.
// Distributed under the terms of the MIT License.
// SPDX-License-Identifier: MIT

// The text field in the macOS style: DrawTextControlBorder() and
// TextControlInsets(), as recorded drawing commands, rendered by Skia against
// the reference images of mac-reference/ (docs/mac-look-measurements.md), and
// as BTextControl draws it in a window in the macOS look.

#include <libmaclook/mac_look.hpp>
#include <support/reference.hpp>

#include <gtest/gtest.h>
#include <libngui/AppDefs.hpp>
#include <libngui/ControlLook.hpp>
#include <libngui/LookRegistry.hpp>
#include <libngui/Message.hpp>
#include <libngui/Palette.hpp>
#include <libngui/TextControl.hpp>
#include <libngui/TextSystem.hpp>
#include <libngui/TextView.hpp>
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
void use_mac_look(BWindow& window) {
  static const bool registered =
      maclook::register_mac_look(LookRegistry::Default());
  (void)registered;
  ASSERT_TRUE(window.SetControlLook(maclook::mac_look_id).has_value());
}

TEST(TextFieldTest, TheFieldIsARoundedRingAroundTheText) {
  // What is tested: DrawTextControlBorder() of a rectangle 144 x 28,
  //   normal and focused; TextControlInsets(); a BTextControl in a window
  //   in the macOS look, laid out 200 wide.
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
  const Palette palette = maclook::mac_palette(false);
  const gfx::Color base = palette.Get(BColorWhich::PanelBackground);
  const auto recorded = [&](ControlStateFlags flags, gfx::Rect& rect) {
    gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 160, .y1 = 40});
    const gfx::Caps caps;
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 1};
    look->DrawTextControlBorder(context, rect, base, flags, kAllBorders);
    return gfx::DumpText(*canvas.Finish());
  };
  gfx::Rect normal_rect{.x0 = 0, .y0 = 0, .x1 = 144, .y1 = 28};
  gfx::Rect focused_rect{.x0 = 0, .y0 = 0, .x1 = 144, .y1 = 28};
  const std::string normal = recorded({}, normal_rect);
  const std::string focused = recorded(ControlState::Focused, focused_rect);

  BWindow window({.x0 = 0, .y0 = 0, .x1 = 300, .y1 = 100}, "field");
  use_mac_look(window);
  auto* field = dynamic_cast<BTextControl*>(window.AddChild(
      std::make_unique<BTextControl>("text", "", "Text", nullptr)));
  field->ResizeTo(200, field->PreferredSize().h);
  field->Layout(true);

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
  EXPECT_EQ(look->TextControlInsets(TextSystem::Default()),
            (Insets{6, 5, 6, 5}));
  EXPECT_EQ(field->PreferredSize().h, 26);
  EXPECT_EQ(field->TextView()->Frame(), (gfx::Rect{6, 5, 194, 21}));
}

// The placeholder text system with other vertical metrics: those of a real
// font, for the room its line needs.
class TallTextSystem final : public TextSystem {
 public:
  explicit TallTextSystem(FontHeight height) : height_(height) {}

  [[nodiscard]] float FontSize(FontRole role) const override {
    return inner_->FontSize(role);
  }
  [[nodiscard]] FontHeight Height(FontRole /*role*/) const override {
    return height_;
  }
  [[nodiscard]] float StringWidth(std::string_view text,
                                  FontRole role) const override {
    return inner_->StringWidth(text, role);
  }
  [[nodiscard]] std::string Truncate(std::string_view text, float width,
                                     TruncationMode mode,
                                     FontRole role) const override {
    return inner_->Truncate(text, width, mode, role);
  }
  [[nodiscard]] ShapedText Shape(std::string_view text,
                                 FontRole role) const override {
    return inner_->Shape(text, role);
  }

 private:
  const TextSystem* inner_ = &TextSystem::Default();
  FontHeight height_;
};

TEST(TextFieldTest, TheLineOfARealFontFitsIntoTheField) {
  // What is tested: TextControlInsets() and ControlHeight() of the text
  //   field, and a BTextControl in a window in the macOS look, with the
  //   vertical metrics of Noto Sans at 12 (NewGUI's bundled font: ascent
  //   12.83, descent 3.52) and of a taller font (ascent 16, descent 5).
  // Success criteria: With Noto Sans the field stays 22 high (the control
  //   26 with the room of 2 for the focus ring around it) and its text view
  //   moves to 1 from the field's top and bottom (20 high), room for
  //   BTextView's line of 18 and its 1 above and below; the taller font
  //   makes the field 26 high (its line of 22, 1 above and below, the
  //   ring; the control 30), the text view again 1 from the field's edges.
  // Why it matters: On macOS the descenders of "Otto Gugenheim" were cut
  //   off (docs/desktop-test-macos.md): the text view kept 3 from top and
  //   bottom and was 16 high, too low for Noto Sans' line.
  struct Case {
    FontHeight height;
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
    TextSystem::SetDefault(&text);
    const auto look = maclook::create_mac_look();
    EXPECT_EQ(look->ControlHeight(ControlKind::TextControl, text), c.field);
    EXPECT_EQ(look->TextControlInsets(text), (Insets{6, c.inset, 6, c.inset}));
    {
      BWindow window({.x0 = 0, .y0 = 0, .x1 = 300, .y1 = 100}, "field");
      use_mac_look(window);
      auto* field = dynamic_cast<BTextControl*>(
          window.AddChild(std::make_unique<BTextControl>(
              "text", "", "Otto Gugenheim", nullptr)));
      field->ResizeTo(200, field->PreferredSize().h);
      field->Layout(true);
      const BTextView* view = field->TextView();
      EXPECT_EQ(field->PreferredSize().h, c.field);
      EXPECT_EQ(view->Frame(), (gfx::Rect{6, c.inset, 194, c.field - c.inset}));
      EXPECT_LE(view->LineHeight(0) + 2, view->Frame().Height());
    }
    TextSystem::SetDefault(nullptr);
  }
}

TEST(TextFieldTest, SelectedTextLiesOnMacOSsBlue) {
  // What is tested: TextSelectionBackground() light and dark and
  //   HighlightsMenuFieldLabel(); a text view with "Hello" selected,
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
    return look->TextSelectionBackground(maclook::mac_palette(dark),
                                         ControlState::Focused);
  };
  const std::optional<gfx::Color> light_selection = selection(false);
  const std::optional<gfx::Color> dark_selection = selection(true);
  ASSERT_TRUE(light_selection.has_value());
  ASSERT_TRUE(dark_selection.has_value());
  // NOLINTNEXTLINE(bugprone-unchecked-optional-access): asserted above
  EXPECT_EQ(*light_selection, gfx::Color::FromRgba8(0xB3, 0xD7, 0xFF, 255));
  // NOLINTNEXTLINE(bugprone-unchecked-optional-access): asserted above
  EXPECT_EQ(*dark_selection, gfx::Color::FromRgba8(0x3F, 0x63, 0x8B, 255));
  const auto accented = [&look](bool dark, std::uint8_t r, std::uint8_t g,
                                std::uint8_t b) {
    return look->TextSelectionBackground(
        maclook::mac_palette(dark, gfx::Color::FromRgba8(r, g, b, 255)),
        ControlState::Focused);
  };
  EXPECT_EQ(accented(false, 52, 199, 89),
            gfx::Color::FromRgba8(0xB3, 0xD7, 0xFF, 255));
  EXPECT_EQ(accented(false, 0x62, 0xBA, 0x46),
            gfx::Color::FromRgba8(0xD0, 0xEA, 0xC8, 255));
  EXPECT_EQ(accented(true, 0x62, 0xBA, 0x46),
            gfx::Color::FromRgba8(0x5C, 0x76, 0x54, 255));
  EXPECT_FALSE(look->HighlightsMenuFieldLabel());

  BWindow window({.x0 = 0, .y0 = 0, .x1 = 300, .y1 = 100}, "selection");
  use_mac_look(window);
  auto* view =
      dynamic_cast<BTextView*>(window.AddChild(std::make_unique<BTextView>(
          gfx::Rect{.x0 = 10, .y0 = 10, .x1 = 210, .y1 = 40}, "text",
          gfx::Rect{.x0 = 0, .y0 = 0, .x1 = 200, .y1 = 30})));
  view->SetText("Hello");
  view->MakeFocus(true);
  BMessage activated(kWindowActivated);
  EXPECT_TRUE(activated.AddBool("active", true));
  window.DispatchMessage(&activated, &window);
  view->Select(0, 5);
  const gfx::Caps caps;
  const std::string dump =
      gfx::DumpText(*view->RecordTree({.caps = caps,
                                       .palette = maclook::mac_palette(false),
                                       .text = TextSystem::Default(),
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
    // the field with the room for the focus ring around it
    gfx::Rect rect{.x0 = 9, .y0 = 9, .x1 = 155, .y1 = 37};
    look->DrawTextControlBorder(context, rect,
                                palette.Get(BColorWhich::PanelBackground), {},
                                kAllBorders);
    gfx::SkiaBackend backend;
    const auto image = test::RenderToImage(backend, *canvas.Finish(), 2,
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
  // What is tested: Text fields 140 x 22 drawn with DrawTextControlBorder()
  //   - normal, focused and disabled - light and dark, rendered by Skia at
  //   scale 1 and 2 against
  //   TextFieldTest_TextFields.mac-liquid-glass.skia.{1,2}x.png.
  // Success criteria: Equal within the anti-aliasing tolerance.
  // Why it matters: The reference images show one field; the snapshot pins
  //   the focus ring and the disabled field.
  const auto look = maclook::create_mac_look();
  const auto states = std::to_array<ControlStateFlags>(
      {{}, ControlState::Focused, ControlState::Disabled});
  gfx::Canvas canvas({.x0 = 0, .y0 = 0, .x1 = 2 * 170, .y1 = 3 * 34});
  const gfx::Caps caps;
  for (int scheme = 0; scheme < 2; scheme++) {
    const Palette palette = maclook::mac_palette(scheme != 0);
    DrawContext context{.canvas = canvas,
                        .caps = caps,
                        .palette = palette,
                        .text = TextSystem::Default(),
                        .scale = 1};
    const float left = static_cast<float>(scheme) * 170.0F;
    canvas.FillRect({.x0 = left, .y0 = 0, .x1 = left + 170, .y1 = 3 * 34},
                    {.color = palette.Get(BColorWhich::PanelBackground)});
    for (int row = 0; row < 3; row++) {
      const float top = static_cast<float>(row) * 34.0F;
      gfx::Rect rect{
          .x0 = left + 15, .y0 = top + 6, .x1 = left + 155, .y1 = top + 28};
      look->DrawTextControlBorder(context, rect,
                                  palette.Get(BColorWhich::PanelBackground),
                                  states.at(row), kAllBorders);
    }
  }
  const gfx::DisplayListRef list = canvas.Finish();

  for (const float scale : {1.0F, 2.0F}) {
    gfx::SkiaBackend backend;
    const auto image = test::RenderToImage(backend, *list, scale);
    ASSERT_TRUE(image.has_value()) << image.error().message;
    EXPECT_IMAGE_SNAPSHOT(*image, "TextFields",
                          {.look = "mac-liquid-glass",
                           .backend = "skia",
                           .scale = scale,
                           .tolerance = test::Tolerance::AntiAliased()});
  }
}

}  // namespace
