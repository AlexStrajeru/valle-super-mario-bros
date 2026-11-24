#pragma once

#include "Entity.h"
#include "TileMap.h"

namespace valle
{
	// The power-up released by a question block: walks right, turns around at walls and falls off ledges.
	// Touching it awards points and removes it; the Player grows on its side of the collision.
	class Mushroom : public Entity
	{
	public:
		Mushroom(int id, TileCell cell);

		void Update(float duration, IGameContext& context) override;
		void OnCollision(Entity& other, ECollisionSide side, IGameContext& context) override;
	};
} // namespace valle
