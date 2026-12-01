/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


// The drawing methods of the macOS look with what a view hands them: any
// rectangle, state, border sides, orientation and label. The input is read
// as a sequence of calls: a byte chooses the method, the bytes after it its
// arguments (FuzzInput), until the input is used up.


#include <maclook/MacLook.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <span>
#include <string_view>

#include <ngui/gfx/Canvas.h>

#include "FuzzTarget.h"


namespace {


using namespace ngui;


// Reads the arguments from the input; past its end, every value is 0.
class FuzzInput {
public:
	explicit FuzzInput(std::span<const std::uint8_t> data)
		:
		fData(data)
	{
	}

	bool AtEnd() const { return fData.empty(); }

	std::uint8_t Byte()
	{
		if (fData.empty())
			return 0;
		const std::uint8_t byte = fData.front();
		fData = fData.subspan(1);
		return byte;
	}

	std::uint32_t Bits()
	{
		std::uint32_t bits = 0;
		for (int i = 0; i < 4; i++)
			bits = (bits << 8) | Byte();
		return bits;
	}

	// A coordinate in quarter points, -4096 to +4096: views have any size,
	// also an empty or inverted one.
	float Coordinate()
	{
		const auto raw = static_cast<std::int16_t>((Byte() << 8) | Byte());
		return static_cast<float>(raw) / 8.0f;
	}

	gfx::Rect Rect() { return {Coordinate(), Coordinate(), Coordinate(), Coordinate()}; }

	gfx::Color Color()
	{
		return {Byte() / 255.0f, Byte() / 255.0f, Byte() / 255.0f, Byte() / 255.0f};
	}

	BOrientation Orientation()
	{
		return Byte() % 2 == 0 ? BOrientation::Horizontal : BOrientation::Vertical;
	}

	// Up to 32 bytes as they come: labels are UTF-8 from anywhere, valid
	// or not.
	std::string_view Label()
	{
		const std::size_t length = std::min<std::size_t>(Byte() % 33, fData.size());
		const std::string_view label(reinterpret_cast<const char*>(fData.data()), length);
		fData = fData.subspan(length);
		return label;
	}

private:
	std::span<const std::uint8_t> fData;
};


bool
IsFinite(const gfx::Rect& rect)
{
	return std::isfinite(rect.x0) && std::isfinite(rect.y0) && std::isfinite(rect.x1)
		&& std::isfinite(rect.y1);
}


} // namespace


MACLOOK_FUZZ_TARGET(LookDraw)
{
	// What is tested: The drawing methods of the macOS look (frames,
	//   backgrounds, check boxes, radio buttons, scroll bars, sliders, tabs,
	//   labels) and its metrics, in any order, with arbitrary rectangles,
	//   states, border sides, colors, orientations and labels.
	// Success criteria: No call crashes or runs into undefined behaviour
	//   (ASan, UBSan); every rectangle a frame method leaves is finite, and the
	//   canvas finishes into a display list.
	// Why it matters: Views hand the look their bounds and state as they are,
	//   also empty, inverted or huge ones, and labels in any bytes; the look
	//   draws in every window of an application, so one bad rectangle must
	//   not take the application down.
	static const auto look = maclook::CreateMacLook();

	FuzzInput input(data);
	gfx::Canvas canvas({0, 0, 256, 256});
	const gfx::Caps caps;
	DrawContext context{canvas, caps, Palette::Default(), TextSystem::Default(), 1};

	while (!input.AtEnd()) {
		const std::uint8_t method = input.Byte();
		gfx::Rect rect = input.Rect();
		const gfx::Color base = input.Color();
		const auto flags = ControlStateFlags::FromRaw(input.Bits());
		const auto borders = BorderFlags::FromRaw(static_cast<std::uint8_t>(input.Byte() & 0x0f));
		const BOrientation orientation = input.Orientation();
		switch (method % 14) {
			case 0:
				look->DrawButtonFrame(context, rect, base, base, flags, borders);
				MACLOOK_FUZZ_CHECK(IsFinite(rect));
				break;
			case 1:
				look->DrawButtonBackground(context, rect, input.Coordinate(), base, flags,
					borders, orientation);
				break;
			case 2:
				look->DrawMenuFieldFrame(context, rect, base, base, flags, borders);
				MACLOOK_FUZZ_CHECK(IsFinite(rect));
				break;
			case 3:
				look->DrawMenuFieldBackground(context, rect, base, input.Byte() % 2 == 0,
					flags);
				break;
			case 4:
				look->DrawCheckBox(context, rect, base, flags);
				break;
			case 5:
				look->DrawRadioButton(context, rect, base, flags);
				break;
			case 6:
				look->DrawScrollBarThumb(context, rect, base, flags, orientation,
					static_cast<KnobStyle>(input.Byte() % 3));
				break;
			case 7:
				look->DrawSliderBar(context, rect, base, input.Color(), input.Color(),
					input.Byte() / 255.0f, flags, orientation);
				break;
			case 8:
				look->DrawSliderThumb(context, rect, base, flags, orientation);
				break;
			case 9:
				look->DrawActiveTab(context, rect, base, flags, borders,
					static_cast<Border>(1u << (input.Byte() % 4)));
				break;
			case 10:
				look->DrawTextControlBorder(context, rect, base, flags, borders);
				MACLOOK_FUZZ_CHECK(IsFinite(rect));
				break;
			case 11:
				look->DrawStatusBar(context, rect, base, input.Color(),
					input.Coordinate());
				break;
			case 12:
				look->DrawLabel(context, input.Label(), rect, base, flags);
				break;
			default:
				(void)look->FrameInsets(context.text,
					static_cast<FrameType>(input.Byte() % 5), flags);
				(void)look->ScrollBarWidth(context.text, orientation);
				break;
		}
	}

	MACLOOK_FUZZ_CHECK(canvas.Finish() != nullptr);
}
