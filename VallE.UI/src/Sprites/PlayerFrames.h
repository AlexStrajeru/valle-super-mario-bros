#pragma once

#include <array>
#include <cstddef>
#include <string_view>

#include "Sprites/PixelArt.h"

// The player's frames, drawn facing right (the renderer mirrors them for left).
namespace PlayerFrames
{
	// K outline, S skin, C cap and shirt, O overalls, H hair and shoes, W eyes and buttons.
	// C and O change per character and form; the others stay the same.
	inline constexpr std::string_view PaletteKeys = "KSCOHW";
	// Every frame is one tile wide, so this is also the art scale.
	inline constexpr unsigned int PixelsPerTile = 16;
	inline constexpr unsigned int SmallHeight = 16;
	inline constexpr unsigned int BigHeight = 32;

	// The order of the frames in both sets and in the sprite atlas columns.
	enum class EFrame : std::size_t
	{
		Idle,
		WalkContact,
		WalkPassing,
		WalkStride,
		RunReach,
		RunPassing,
		RunPush,
		Jump,
		Fall,
		Skid,
		Crouch,
		Dead,
		Count
	};

	constexpr std::size_t ToIndex(EFrame frame)
	{
		return static_cast<std::size_t>(frame);
	}

	using FrameSet = std::array<PixelArt, ToIndex(EFrame::Count)>;

	// 16 x 16, for the small form.
	const FrameSet& SmallFrames();
	// 16 x 32, for the big and fire forms.
	const FrameSet& BigFrames();
} // namespace PlayerFrames
