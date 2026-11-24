#pragma once

#include "Entity.h"
#include "TileMap.h"

namespace valle
{
	// The basic enemy: walks towards the player's start (left), turns around at walls and falls off ledges.
	// A stomp from above flattens it (Stomped) and it disappears shortly after; touching it from any other side
	// hurts the player, which the Player decides on its side of the collision.
	class Goomba : public Entity
	{
	public:
		Goomba(int id, TileCell cell);

		void Update(float duration, IGameContext& context) override;
		void OnCollision(Entity& other, ECollisionSide side, IGameContext& context) override;

	private:
		float m_stompedTimer = 0.f;
	};
} // namespace valle
