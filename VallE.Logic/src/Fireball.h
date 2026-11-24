#pragma once

#include "Entity.h"

namespace valle
{
	// Thrown by a player in the Fire form: flies forward, bounces along the ground and bursts against a wall.
	// It knocks out the first enemy it touches and disappears with it; it never hurts the player.
	class Fireball : public Entity
	{
	public:
		// (x, y) is the top-left corner of the hitbox.
		Fireball(int id, float x, float y, EDirection direction);

		void Update(float duration, IGameContext& context) override;
		void OnCollision(Entity& other, ECollisionSide side, IGameContext& context) override;

	private:
		float m_lifetime;
	};
} // namespace valle
