#pragma once

#include "Entity.h"
#include "TileMap.h"

namespace valle
{
	// An item the player collects to change form: the Fire Flower as it is, the Mushroom through its subclass.
	// Released inside its question block, it first rises out of the block; touching it awards points and
	// removes it. The Player changes form on its side of the collision.
	class PowerUp : public Entity
	{
	public:
		PowerUp(int id, EEntityType type, TileCell cell);

		// Rises while it overlaps a solid cell, then stands still.
		void Update(float duration, IGameContext& context) override;
		void OnCollision(Entity& other, ECollisionSide side, IGameContext& context) override;

	protected:
		// Moves up while the item is still inside its block; returns false once it is out.
		bool UpdateEmerging(float duration, const TileMap& tileMap);

	private:
		bool m_isEmerging = true;
	};
} // namespace valle
