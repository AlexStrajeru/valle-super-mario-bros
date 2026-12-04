#pragma once

#include "CollisionSystem.h"
#include "PhysicsBody.h"
#include "TileMap.h"

namespace valle
{
	// Advances a body by one fixed step (implementation plan, section 6.1) with semi-implicit Euler:
	// velocity first (gravity, clamped to the terminal fall speed), then position, resolved against the tiles.
	// Horizontal acceleration is the caller's job: the player and the enemies move in different ways.
	class PhysicsSystem
	{
	public:
		static TileCollisionResult Step(PhysicsBody& body, float gravity, float duration, const TileMap& tileMap);
		// The velocity half of Step: gravity for one step, clamped to the terminal fall speed.
		static void ApplyGravity(PhysicsBody& body, float gravity, float duration);
	};
} // namespace valle
