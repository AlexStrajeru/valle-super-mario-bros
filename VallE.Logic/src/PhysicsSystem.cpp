#include "PhysicsSystem.h"

#include <algorithm>

#include "PhysicsConfig.h"

namespace valle
{
	TileCollisionResult PhysicsSystem::Step(PhysicsBody& body, float gravity, float duration, const TileMap& tileMap)
	{
		body.velocityY = std::min(body.velocityY + gravity * duration, PhysicsConfig::TerminalFallSpeed);
		return CollisionSystem::MoveAndCollide(body, duration, tileMap);
	}
} // namespace valle
