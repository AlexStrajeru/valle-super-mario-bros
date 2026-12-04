#include "PhysicsSystem.h"

#include <algorithm>

#include "PhysicsConfig.h"

namespace valle
{
	TileCollisionResult PhysicsSystem::Step(PhysicsBody& body, float gravity, float duration, const TileMap& tileMap)
	{
		ApplyGravity(body, gravity, duration);
		return CollisionSystem::MoveAndCollide(body, duration, tileMap);
	}

	void PhysicsSystem::ApplyGravity(PhysicsBody& body, float gravity, float duration)
	{
		body.velocityY = std::min(body.velocityY + gravity * duration, PhysicsConfig::TerminalFallSpeed);
	}
} // namespace valle
