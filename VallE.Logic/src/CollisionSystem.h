#pragma once

#include <optional>

#include "PhysicsBody.h"
#include "TileMap.h"

namespace valle
{
	// What happened while a body moved through the tile grid during one step.
	struct TileCollisionResult
	{
		bool hitWall = false;
		bool hitCeiling = false;
		bool landed = false;
		bool touchedFlagPole = false;
		// The single cell hit from below ("one block per bump"): of the cells above the head, the one whose
		// centre is closest to the body's centre.
		std::optional<TileCell> bumpedCell;
	};

	// Resolves collisions between axis-aligned bodies and the tile grid (implementation plan, section 7.1).
	// Per axis: move on X and push out of solid cells, then move on Y and push out. Only the cells the hitbox
	// overlaps are tested. At 120 steps per second the largest move is about 0.14 tiles, smaller than any
	// hitbox, so a body cannot pass through a tile and no swept test is needed.
	//
	// The left and right edges of the level are walls (the player may walk back to the level start);
	// the top is open and the bottom is a pit.
	class CollisionSystem
	{
	public:
		// Moves the body by velocity * duration and updates isGrounded.
		static TileCollisionResult MoveAndCollide(PhysicsBody& body, float duration, const TileMap& tileMap);
		// True when the hitbox overlaps no solid cell (resting exactly on a cell edge does not count).
		static bool IsAreaFree(const PhysicsBody& body, const TileMap& tileMap);

	private:
		static void MoveHorizontally(PhysicsBody& body, float distance, const TileMap& tileMap,
		                             TileCollisionResult& result);
		static void MoveVertically(PhysicsBody& body, float distance, const TileMap& tileMap,
		                           TileCollisionResult& result);
		// Corner correction: nudges a rising body sideways past a block corner it clips by a small amount.
		static bool TryCornerCorrection(PhysicsBody& body, int blockedColumnLeft, int blockedColumnRight,
		                                const TileMap& tileMap);
	};
} // namespace valle
