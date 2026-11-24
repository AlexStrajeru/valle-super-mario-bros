#pragma once

#include "TileMap.h"
#include "VallE/EEntityType.h"
#include "VallE/EPlayerForm.h"

namespace valle
{
	// What an entity may read from, or report to, the game while it updates (implementation plan, section 7.3).
	// Entities never call the observers or change the counters themselves: they report here and Game applies
	// the rules. Implemented by Game; faked in the tests.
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

		// Points at a world position (in tiles), added to the score.
		virtual void ReportPointsAwarded(int points, float x, float y) = 0;
		// One more coin; the coin's points are awarded at the position.
		virtual void ReportCoinCollected(float x, float y) = 0;
		virtual void ReportEnemyDefeated(EEntityType enemyType) = 0;
		virtual void ReportPlayerFormChanged(EPlayerForm newForm) = 0;
		// The player lost its last hit: the death pause starts, then a life is lost.
		virtual void ReportPlayerKilled() = 0;
		// Creates an entity standing on the bottom of the cell. It joins the level at the end of the current step.
		virtual void SpawnEntity(EEntityType type, TileCell cell) = 0;
	};
} // namespace valle
