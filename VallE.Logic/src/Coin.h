#pragma once

#include "Entity.h"
#include "TileMap.h"

namespace valle
{
	// A coin floating in the level. It does not move; touching it collects it.
	// Coins inside question blocks are not entities: the block counts them directly.
	class Coin : public Entity
	{
	public:
		Coin(int id, TileCell cell);

		void OnCollision(Entity& other, ECollisionSide side, IGameContext& context) override;
	};
} // namespace valle
