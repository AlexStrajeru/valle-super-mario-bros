#pragma once

#include "PowerUp.h"
#include "TileMap.h"

namespace valle
{
	// The power-up released by a question block for a small player: once out of the block it walks right,
	// turns around at walls and falls off ledges.
	class Mushroom : public PowerUp
	{
	public:
		Mushroom(int id, TileCell cell);

		void Update(float duration, IGameContext& context) override;
	};
} // namespace valle
