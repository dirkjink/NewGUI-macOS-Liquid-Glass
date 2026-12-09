/*
 * Copyright 2026, The NewGUI Authors. All rights reserved.
 * Distributed under the terms of the MIT License.
 * SPDX-License-Identifier: MIT
 */


// The window frame of the macOS look with the state a window hands it: any
// window look, flags, content size, focus, title, pressed button and part
// under the mouse. The input is read as one state, then as points the frame
// is asked about.


#include <libmaclook/mac_look.hpp>

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <span>
#include <string>

#include <libngui/WindowDecorator.hpp>
#include <libngui/gfx/Canvas.hpp>


namespace {


using namespace ngui;
using Region = WindowDecorator::Region;


// Reads the input; past its end, every value is 0.
class FuzzInput {
public:
	explicit FuzzInput(std::span<const std::uint8_t> data)
		:
		data_(data)
	{
	}

	bool AtEnd() const { return data_.empty(); }

	std::uint8_t Byte()
	{
		if (data_.empty())
			return 0;
		const std::uint8_t byte = data_.front();
		data_ = data_.subspan(1);
		return byte;
	}

	// A length or coordinate in quarter points, -8192 to +8192
	float Value()
	{
		const auto raw = static_cast<std::int16_t>((Byte() << 8) | Byte());
		return static_cast<float>(raw) / 4.0f;
	}

	Region AnyRegion() { return static_cast<Region>(Byte() % 13); }

	// Up to 64 bytes as they come: a title from anywhere, valid UTF-8 or not
	std::string Title()
	{
		const std::size_t length = std::min<std::size_t>(Byte() % 65, data_.size());
		std::string title(reinterpret_cast<const char*>(data_.data()), length);
		data_ = data_.subspan(length);
		return title;
	}

private:
	std::span<const std::uint8_t> data_;
};


bool
Inside(const gfx::Rect& inner, const gfx::Rect& outer)
{
	return inner.x0 >= outer.x0 && inner.y0 >= outer.y0 && inner.x1 <= outer.x1
		&& inner.y1 <= outer.y1;
}


bool
IsEmpty(const gfx::Rect& rect)
{
	return !(rect.x0 < rect.x1 && rect.y0 < rect.y1);
}


// Ends the run when an invariant of the code under test breaks: an abort is
// a finding for libFuzzer and a failed test in the regression run.
void
Check(bool holds)
{
	if (!holds)
		std::abort();
}


} // namespace


// libFuzzer's entry point; the name is fixed by libFuzzer.
// NOLINTNEXTLINE(readability-identifier-naming)
extern "C" int
LLVMFuzzerTestOneInput(const std::uint8_t* bytes, std::size_t byte_count)
{
	// What is tested: The macOS look's window frame with an arbitrary
	//   window look, flags, content size (also negative or huge), focus,
	//   title bytes, pressed button and part under the mouse: its geometry,
	//   its drawing, and the parts at arbitrary points.
	// Success criteria: Nothing crashes or runs into undefined behavior
	//   (ASan, UBSan); the bounds hold the content; every button, the title
	//   bar and the areas that resize lie in the bounds; a point in the middle of a non-empty
	//   content is no part of the frame; a point the frame calls a button
	//   lies in that button.
	// Why it matters: The window hands the frame its size and title as they
	//   are - a window can be resized to nothing, a title comes from a file
	//   name or a document; a frame that drew outside its bounds or claimed
	//   the content would take the views' clicks.
	const std::span<const std::uint8_t> data(bytes, byte_count);
	static const auto look = maclook::CreateMacLook();
	FuzzInput input(data);
	std::unique_ptr<WindowDecorator> frame = look->CreateWindowDecorator(TextSystem::Default());
	Check(frame != nullptr);

	frame->SetWindowLook(static_cast<BWindowLook>(input.Byte() % 6));
	frame->SetFlags(BWindowFlags::FromRaw(input.Byte() & 0x3f));
	frame->SetContentSize({input.Value(), input.Value()});
	frame->SetFocus(input.Byte() % 2 == 0);
	frame->SetTitle(input.Title());
	frame->SetPressed(input.AnyRegion(), input.Byte() % 2 == 0);
	frame->SetHover(input.AnyRegion());

	const gfx::Rect bounds = frame->Bounds();
	const gfx::Size size = frame->ContentSize();
	Check(Inside({0, 0, size.w, size.h}, bounds));
	for (const Region button : {Region::CloseButton, Region::MinimizeButton,
			Region::ZoomButton}) {
		const gfx::Rect rect = frame->ButtonRect(button);
		Check(IsEmpty(rect) || Inside(rect, bounds));
	}
	const gfx::Rect bar = frame->TitleBarRect();
	Check(IsEmpty(bar) || Inside(bar, bounds));
	for (const WindowDecorator::ResizeArea& area : frame->ResizeAreas())
		Check(IsEmpty(area.rect) || Inside(area.rect, bounds));
	if (size.w > 8 && size.h > 8)
		Check(frame->RegionAt({size.w / 2, size.h / 2}) == Region::None);

	gfx::Canvas canvas(bounds);
	const gfx::Caps caps;
	DrawContext context{canvas, caps, Palette::Default(), TextSystem::Default(), 1};
	frame->Draw(context);
	Check(canvas.Finish() != nullptr);

	while (!input.AtEnd()) {
		const gfx::Point where{input.Value(), input.Value()};
		const Region region = frame->RegionAt(where);
		if (region == Region::CloseButton || region == Region::MinimizeButton
			|| region == Region::ZoomButton) {
			Check(frame->ButtonRect(region).Contains(where));
		}
	}
	return 0;
}
