#pragma once

namespace valle
{
	// Content of one cell of the level grid. Every type except Empty is solid.
	enum class ETileType
	{
		Empty,
		Ground,
		HardBlock,
		Pipe,
		FlagPole
	};
} // namespace valle
