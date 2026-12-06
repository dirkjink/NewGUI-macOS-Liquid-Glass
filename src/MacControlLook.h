/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */
#pragma once


#include <memory>
#include <optional>

#include <ngui/ControlLook.h>
#include <ngui/WindowDecorator.h>
#include <ngui/gfx/RRect.h>


namespace maclook {


// The names of NewGUI's look interface, as the sources use them
using ngui::ArrowDirection;
using ngui::BAlignment;
using ngui::BBorderStyle;
using ngui::BControl;
using ngui::BHashMarkLocation;
using ngui::BOrientation;
using ngui::BackgroundType;
using ngui::Border;
using ngui::BorderFlags;
using ngui::ControlLook;
using ngui::ColorWellStyle;
using ngui::ControlStateFlags;
using ngui::DrawContext;
using ngui::FrameType;
using ngui::Insets;
using ngui::KnobStyle;
using ngui::ListKind;
using ngui::Material;
using ngui::LookInfo;
using ngui::OutlineRowLayout;
using ngui::Palette;
using ngui::TabBarLayout;
using ngui::TextSystem;
namespace gfx = ngui::gfx;


/*!	The macOS look (CreateMacLook()).

	Drawn in the macOS style so far: the push button (DrawButtonFrame(),
	DrawButtonBackground(), the frame insets of FrameType::Button and the
	label of the default button), the check box (DrawCheckBox()), the
	radio button (DrawRadioButton()), the popup button (DrawMenuFieldFrame(),
	DrawMenuFieldBackground()), the slider (DrawSliderBar(),
	DrawSliderThumb(), SliderBarColor()), the progress bar
	(DrawStatusBar()), the group box and the separator (DrawGroupFrame(),
	GroupBackground(), the frame insets of FrameType::Group, DrawBorder()),
	the tab bar as a segmented control (DrawActiveTab(), DrawInactiveTab(),
	DrawTabFrame(), TabBar(), the label of the selected tab) and the pages
	under it (DrawTabContentFrame()), the text field (DrawTextControlBorder(),
	TextControlInsets()), the split view's divider (DrawSplitter()), the
	scroll bar (DrawScrollBarBackground(),
	DrawScrollBarThumb(), DrawScrollBarBorder(), ScrollBarWidth(),
	HasScrollBarArrows(), DrawScrollViewFrame()), the slider's tick marks
	and triangle (DrawSliderHashMarks(), DrawSliderTriangle()), the
	pull-down button (DrawButtonWithPopUpBackground()), macOS's sizes
	(ControlHeight(), SliderThumbSize(), SwitchSize()), the switch
	(DrawSwitch()), the stepper (HasStepper(), DrawStepperButton()), the
	scroll bar over the content (ScrollBarsOverlay(), DrawOverlayScrollBar()),
	the menu (MenuCornerRadius(), MenuShadowInsets(), DrawMenuShadow(),
	DrawMenuBackground(), DrawMenuItemBackground(), MaterialTint()), the rows
	of lists and the latches of outline lists (ListRowsByLook(),
	DrawListRow(), DrawListRowBackground(), ListRowTextColor(),
	DrawDisclosure()), the rows' height and text inset (ListRowHeight(),
	ListRowTextInset()), the titles of column lists, without lines between
	the rows (ColumnTitleHeight(), DrawColumnTitleBackground(),
	DrawColumnTitleSeparator(), SortIndicatorFrame(), DrawSortIndicator(),
	BoldSortedColumnTitle(), ColumnRowDividers()), selected text and the
	label of an open popup button (TextSelectionBackground(),
	HighlightsMenuFieldLabel()), the source list (ListBackground(),
	ListItemTextColor(), DrawListLatch() and the sidebar kinds of the list
	hooks), the layout of an outline list's rows (OutlineRow()), the color
	well (ColorWellSize(), DrawColorWell()), the room for the focus ring
	around check boxes and radio buttons (MarkFocusInsets()), the menu items'
	margins and check mark (MenuItemMargins(), DrawMenuItemMark()) and the
	window frame with its shadow (CreateWindowDecorator(),
	MacWindowDecorator); the look brings macOS's system colors (Colors(),
	MacPalette()). Every other method still hands its work to a base look,
	NewGUI's flat look; the drawing in the macOS
	style replaces them one by one, with the measurements of
	docs/mac-look-masse.md. The base look is const and without state after
	construction, as the look itself (rule L4).
*/
class MacControlLook final : public ControlLook {
public:
								MacControlLook();

			LookInfo			Info() const override;

			BAlignment			DefaultLabelAlignment() const override;
			float				DefaultLabelSpacing(const TextSystem& text)
									const override;
			float				DefaultItemSpacing(const TextSystem& text)
									const override;

			void				DrawButtonFrame(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									const gfx::Color& background,
									ControlStateFlags flags,
									BorderFlags borders) const override;
			void				DrawButtonFrame(DrawContext& context,
									gfx::Rect& rect, float radius,
									const gfx::Color& base,
									const gfx::Color& background,
									ControlStateFlags flags,
									BorderFlags borders) const override;
			void				DrawButtonFrame(DrawContext& context,
									gfx::Rect& rect, float leftTopRadius,
									float rightTopRadius, float leftBottomRadius,
									float rightBottomRadius, const gfx::Color& base,
									const gfx::Color& background,
									ControlStateFlags flags,
									BorderFlags borders) const override;

			void				DrawButtonBackground(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags, BorderFlags borders,
									BOrientation orientation) const override;
			void				DrawButtonBackground(DrawContext& context,
									gfx::Rect& rect, float radius,
									const gfx::Color& base,
									ControlStateFlags flags, BorderFlags borders,
									BOrientation orientation) const override;
			void				DrawButtonBackground(DrawContext& context,
									gfx::Rect& rect, float leftTopRadius,
									float rightTopRadius, float leftBottomRadius,
									float rightBottomRadius, const gfx::Color& base,
									ControlStateFlags flags, BorderFlags borders,
									BOrientation orientation) const override;

			void				DrawMenuBarBackground(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags,
									BorderFlags borders) const override;

			void				DrawMenuFieldFrame(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									const gfx::Color& background,
									ControlStateFlags flags,
									BorderFlags borders) const override;
			void				DrawMenuFieldFrame(DrawContext& context,
									gfx::Rect& rect, float radius,
									const gfx::Color& base,
									const gfx::Color& background,
									ControlStateFlags flags,
									BorderFlags borders) const override;
			void				DrawMenuFieldFrame(DrawContext& context,
									gfx::Rect& rect, float leftTopRadius,
									float rightTopRadius, float leftBottomRadius,
									float rightBottomRadius, const gfx::Color& base,
									const gfx::Color& background,
									ControlStateFlags flags,
									BorderFlags borders) const override;

			void				DrawMenuFieldBackground(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									bool popupIndicator,
									ControlStateFlags flags) const override;
			void				DrawMenuFieldBackground(DrawContext& context,
									gfx::Rect& rect, float radius,
									const gfx::Color& base, bool popupIndicator,
									ControlStateFlags flags) const override;
			void				DrawMenuFieldBackground(DrawContext& context,
									gfx::Rect& rect, float leftTopRadius,
									float rightTopRadius, float leftBottomRadius,
									float rightBottomRadius, const gfx::Color& base,
									bool popupIndicator,
									ControlStateFlags flags) const override;
			void				DrawMenuFieldBackground(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags,
									BorderFlags borders) const override;

			void				DrawMenuBackground(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags,
									BorderFlags borders) const override;

			void				DrawMenuItemBackground(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags,
									BorderFlags borders) const override;

			void				DrawStatusBar(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									const gfx::Color& barColor,
									float progressPosition) const override;

			void				DrawCheckBox(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags) const override;

			void				DrawRadioButton(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags) const override;

			void				DrawScrollBarBackground(DrawContext& context,
									gfx::Rect& rect1, gfx::Rect& rect2,
									const gfx::Color& base,
									ControlStateFlags flags,
									BOrientation orientation) const override;
			void				DrawScrollBarBackground(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags,
									BOrientation orientation) const override;

			void				DrawScrollViewFrame(DrawContext& context,
									gfx::Rect& rect,
									gfx::Rect verticalScrollBarFrame,
									gfx::Rect horizontalScrollBarFrame,
									const gfx::Color& base,
									BBorderStyle borderStyle,
									ControlStateFlags flags,
									BorderFlags borders) const override;

			void				DrawArrowShape(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ArrowDirection direction,
									ControlStateFlags flags, float tint)
									const override;

			gfx::Color			SliderBarColor(const Palette& palette,
									const gfx::Color& base) const override;

			void				DrawSliderBar(DrawContext& context,
									gfx::Rect rect, const gfx::Color& base,
									gfx::Color leftFillColor,
									gfx::Color rightFillColor, float sliderScale,
									ControlStateFlags flags,
									BOrientation orientation) const override;
			void				DrawSliderBar(DrawContext& context,
									gfx::Rect rect, const gfx::Color& base,
									gfx::Color fillColor,
									ControlStateFlags flags,
									BOrientation orientation) const override;

			void				DrawSliderThumb(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags,
									BOrientation orientation) const override;

			void				DrawSliderTriangle(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags,
									BOrientation orientation) const override;
			void				DrawSliderTriangle(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									const gfx::Color& fill,
									ControlStateFlags flags,
									BOrientation orientation) const override;

			void				DrawSliderHashMarks(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									std::int32_t count, BHashMarkLocation location,
									ControlStateFlags flags,
									BOrientation orientation) const override;

			void				DrawActiveTab(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags, BorderFlags borders,
									Border side, std::int32_t index,
									std::int32_t selected, std::int32_t first,
									std::int32_t last) const override;
			void				DrawInactiveTab(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags, BorderFlags borders,
									Border side, std::int32_t index,
									std::int32_t selected, std::int32_t first,
									std::int32_t last) const override;

			void				DrawSplitter(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									BOrientation orientation,
									ControlStateFlags flags,
									BorderFlags borders) const override;

			void				DrawBorder(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									BBorderStyle borderStyle,
									ControlStateFlags flags,
									BorderFlags borders) const override;

			void				DrawRaisedBorder(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags,
									BorderFlags borders) const override;

			void				DrawGroupFrame(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									BorderFlags borders) const override;

			void				DrawTextControlBorder(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags,
									BorderFlags borders) const override;

			// The non-virtual overload with an icon and without alignment
			using ControlLook::DrawLabel;
			void				DrawLabel(DrawContext& context,
									std::string_view label, gfx::Rect rect,
									const gfx::Color& base,
									ControlStateFlags flags,
									const gfx::Color* textColor) const override;
			void				DrawLabel(DrawContext& context,
									std::string_view label, gfx::Rect rect,
									const gfx::Color& base,
									ControlStateFlags flags,
									const BAlignment& alignment,
									const gfx::Color* textColor) const override;
			void				DrawLabel(DrawContext& context,
									std::string_view label, const gfx::Color& base,
									ControlStateFlags flags,
									const gfx::Point& where,
									const gfx::Color* textColor) const override;
			void				DrawLabel(DrawContext& context,
									std::string_view label, gfx::ImageHandle icon,
									gfx::Rect rect, const gfx::Color& base,
									ControlStateFlags flags,
									const BAlignment& alignment,
									const gfx::Color* textColor) const override;

			Insets				FrameInsets(const TextSystem& text,
									FrameType frameType,
									ControlStateFlags flags) const override;
			Insets				BackgroundInsets(const TextSystem& text,
									BackgroundType backgroundType,
									ControlStateFlags flags) const override;

			void				DrawButtonWithPopUpBackground(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags, BorderFlags borders,
									BOrientation orientation) const override;
			void				DrawButtonWithPopUpBackground(DrawContext& context,
									gfx::Rect& rect, float radius,
									const gfx::Color& base,
									ControlStateFlags flags, BorderFlags borders,
									BOrientation orientation) const override;
			void				DrawButtonWithPopUpBackground(DrawContext& context,
									gfx::Rect& rect, float leftTopRadius,
									float rightTopRadius, float leftBottomRadius,
									float rightBottomRadius, const gfx::Color& base,
									ControlStateFlags flags, BorderFlags borders,
									BOrientation orientation) const override;

			void				DrawTabFrame(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags, BorderFlags borders,
									BBorderStyle borderStyle,
									Border side) const override;

			void				DrawScrollBarButton(DrawContext& context,
									gfx::Rect rect, const gfx::Color& base,
									const gfx::Color& text,
									ControlStateFlags flags,
									ArrowDirection direction,
									BOrientation orientation, bool down)
									const override;
			void				DrawScrollBarThumb(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									ControlStateFlags flags,
									BOrientation orientation,
									KnobStyle knobStyle) const override;
			void				DrawScrollBarBorder(DrawContext& context,
									gfx::Rect rect, const gfx::Color& base,
									ControlStateFlags flags,
									BOrientation orientation) const override;
			float				ScrollBarWidth(const TextSystem& text,
									BOrientation orientation) const override;

			ControlStateFlags Flags(const BControl& control) const override;

			std::unique_ptr<ngui::WindowDecorator> CreateWindowDecorator(
									const TextSystem& text) const override;
									// MacWindowDecorator: the title bar with the
									// three buttons (NewGUI specification 18.9).
			std::optional<Palette> Colors(bool dark,
									const std::optional<gfx::Color>& accent)
									const override;
									// MacPalette(): macOS's system colors (NewGUI
									// specification 18.10).
			std::optional<gfx::Color> GroupBackground(const Palette& palette)
									const override;
									// The surface of boxes and tab views (NewGUI
									// specification 18.11).
			TabBarLayout		TabBar() const override;
									// The tabs centered on the content's surface
									// (NewGUI specification 18.12).
			std::optional<float> ControlHeight(ngui::ControlKind kind,
									const TextSystem& text) const override;
			Insets				TextControlInsets(const TextSystem& text)
									const override;
			bool				HasScrollBarArrows() const override;
			void				DrawTabContentFrame(DrawContext& context,
									gfx::Rect& rect, const gfx::Color& base,
									BorderFlags borders) const override;
									// macOS's heights, the text field's room, the
									// scroll bar without arrows and the tab view's
									// pages (NewGUI specification 18.13).
			std::optional<gfx::Size> SliderThumbSize(const TextSystem& text,
									BOrientation orientation) const override;
			gfx::Size			SwitchSize(const TextSystem& text) const override;
			void				DrawSwitch(DrawContext& context, gfx::Rect& rect,
									const gfx::Color& base,
									ControlStateFlags flags) const override;
			bool				HasStepper() const override;
			void				DrawStepperButton(DrawContext& context, gfx::Rect& rect,
									const gfx::Color& base, ControlStateFlags flags,
									ArrowDirection direction) const override;
									// The switch, the stepper and macOS's sizes of
									// boxes and the slider's thumb (NewGUI
									// specification 18.14).
			bool				ScrollBarsOverlay() const override;
			void				DrawOverlayScrollBar(DrawContext& context,
									gfx::Rect bar, gfx::Rect thumb,
									const gfx::Color& base, ControlStateFlags flags,
									BOrientation orientation,
									float opacity) const override;
									// Scroll bars over the content (NewGUI
									// specification 18.15).
			float				MenuCornerRadius() const override;
									// Rounded menus (NewGUI specification 18.16).
			bool				ListRowsByLook() const override;
			void				DrawListRow(DrawContext& context, gfx::Rect row,
									const gfx::Color& base, ControlStateFlags flags,
									ListKind kind) const override;
			void				DrawListRowBackground(DrawContext& context,
									gfx::Rect row, const gfx::Color& base,
									ControlStateFlags flags) const override;
			gfx::Color			ListRowTextColor(const Palette& palette,
									ControlStateFlags flags) const override;
			void				DrawDisclosure(DrawContext& context, gfx::Rect rect,
									const gfx::Color& base, bool expanded,
									ControlStateFlags flags) const override;
									// The rows of lists and the latches of outline
									// lists (NewGUI specification 18.17).
			float				ListRowHeight(float height) const override;
			float				ListRowTextInset(const TextSystem& text,
									ListKind kind) const override;
			float				ColumnTitleHeight(float height) const override;
			void				DrawColumnTitleBackground(DrawContext& context,
									gfx::Rect rect, const gfx::Color& base,
									ControlStateFlags flags) const override;
			void				DrawColumnTitleSeparator(DrawContext& context,
									gfx::Rect rect, const gfx::Color& line,
									const gfx::Color& light,
									BOrientation orientation) const override;
			gfx::Rect			SortIndicatorFrame(gfx::Rect title) const override;
			void				DrawSortIndicator(DrawContext& context, gfx::Rect rect,
									const gfx::Color& base, bool ascending,
									bool primary) const override;
			bool				BoldSortedColumnTitle() const override;
									// The rows' height and text, the titles of
									// column lists (NewGUI specification 18.17,
									// interface version 14).
			bool				ColumnRowDividers() const override;
									// No lines between the rows of a column list, as
									// macOS's tables (interface version 17).
			std::optional<gfx::Color> TextSelectionBackground(const Palette& palette,
									ControlStateFlags flags) const override;
			bool				HighlightsMenuFieldLabel() const override;
									// macOS's light blue under selected text, and a
									// popup button's label as it is while the menu is
									// open (NewGUI specification 18.18, interface
									// version 18).
			std::optional<gfx::Color> ListBackground(const Palette& palette,
									ListKind kind) const override;
			gfx::Color			ListItemTextColor(const Palette& palette,
									ControlStateFlags flags, ListKind kind) const override;
			void				DrawListLatch(DrawContext& context, gfx::Rect rect,
									const gfx::Color& base, bool expanded,
									ControlStateFlags flags, ListKind kind) const override;
									// A list marked as a sidebar as macOS's source
									// list (NewGUI specification 18.17, interface
									// version 19).
			OutlineRowLayout	OutlineRow(const TextSystem& text, gfx::Rect row,
									std::int32_t level, ListKind kind) const override;
									// The chevron and the levels of an outline list
									// where macOS has them (NewGUI specification
									// 18.17, interface version 20).
			gfx::Size			ColorWellSize(const TextSystem& text,
									ColorWellStyle style) const override;
			void				DrawColorWell(DrawContext& context, gfx::Rect rect,
									const gfx::Color& base, const gfx::Color& color,
									ColorWellStyle style, ControlStateFlags flags) const override;
									// macOS's color well in its three styles (NewGUI
									// specification 18.19, interface version 21).
			std::optional<gfx::Color> MaterialTint(Material material,
									const Palette& palette) const override;
									// macOS's material behind menus and its tint
									// (NewGUI specification 18.20, interface
									// version 22).
			Insets				MarkFocusInsets(const TextSystem& text) const override;
									// Room around the box of a check box or radio
									// button for the focus ring outside it (NewGUI
									// specification 18.14, interface version 23).
			Insets				MenuShadowInsets() const override;
			void				DrawMenuShadow(DrawContext& context,
									gfx::Rect menu) const override;
									// The shadow around an open menu (NewGUI
									// specification 18.16).
			Insets				MenuItemMargins(const TextSystem& text) const override;
			void				DrawMenuItemMark(DrawContext& context,
									const gfx::Rect& margin, const gfx::Color& color,
									ControlStateFlags flags) const override;
									// The items' margins and check mark (NewGUI
									// specification 18.16, interface version 15).

private:
			void				_DrawButtonFrame(DrawContext& context, gfx::Rect& rect,
									const gfx::Radii& radii, ControlStateFlags flags,
									BorderFlags borders) const;
			void				_DrawButtonBackground(DrawContext& context,
									gfx::Rect& rect, const gfx::Radii& radii,
									ControlStateFlags flags, BorderFlags borders) const;
			void				_DrawMenuFieldBackground(DrawContext& context,
									gfx::Rect& rect, const gfx::Radii& radii,
									bool popupIndicator, ControlStateFlags flags) const;
			void				_DrawLines(DrawContext& context, gfx::Rect& rect,
									BorderFlags borders) const;
			void				_DrawPullDownBackground(DrawContext& context,
									gfx::Rect& rect, const gfx::Radii& radii,
									ControlStateFlags flags, BorderFlags borders) const;
			float				_ButtonFrameInset(const TextSystem& text) const;
			gfx::Rect			_DrawMarkBox(DrawContext& context, const gfx::Rect& rect,
									float radiusPer16, ControlStateFlags flags) const;

			std::shared_ptr<const ControlLook> fBase;
									// The flat look, which draws what is not yet
									// drawn in the macOS style.
};


} // namespace maclook
