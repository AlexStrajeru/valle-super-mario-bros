#pragma once

#include "TileMap.h"

namespace valle
{
	// What an entity may read from, or report to, the game while it updates (implementation plan, section 7.3).
	// Entities never call the observers or change the counters themselves: they report here and Game applies
	// the rules. Implemented by Game; faked in the tests.
	//
	// Phase 3 extends this boundary with scoring, coins, spawning and removing entities.
	class IGameContext
	{
	public:
		virtual ~IGameContext() = default;

		virtual const TileMap& GetTileMap() const = 0;

		virtual void ReportPlayerJumped() = 0;
		// The player's head hit this cell from below.
		virtual void ReportCeilingBump(TileCell cell) = 0;
		// The player touched the flagpole.
		virtual void ReportGoalReached() = 0;
	};
} // namespace valle
