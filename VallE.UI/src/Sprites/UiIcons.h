#pragma once

#include <string_view>

#include "Sprites/PixelArt.h"

// Small pixel-art pictures for the menus.
namespace UiIcons
{
	// K outline, W fill. The fill is white so a sprite colour tints it (idle, hovered, greyed out).
	inline constexpr std::string_view PaletteKeys = "KW";

	// Points right; mirrored for the left arrow.
	const PixelArt& RightArrow();
} // namespace UiIcons
