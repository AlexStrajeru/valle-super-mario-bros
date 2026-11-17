#pragma once

#include <array>

// Every tile picture the UI can generate. Brick has no logic counterpart yet; it is used by the logo.
enum class ETileArt
{
	Ground,
	Brick,
	HardBlock,
	Pipe,
	FlagPole
};

// Order defines the position of each tile inside the atlas texture.
constexpr std::array AllTileArts = {ETileArt::Ground, ETileArt::Brick, ETileArt::HardBlock, ETileArt::Pipe,
                                    ETileArt::FlagPole};
