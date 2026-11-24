#pragma once

namespace valle
{
	// Points awarded by the game rules, in one place like the physics values in PhysicsConfig.
	struct Points
	{
		// Doubled for every further stomp before the player lands again (100, 200, 400, ...).
		static constexpr int StompedEnemy = 100;
		// The chain stops doubling here (100 * 2^16), far beyond any real chain, so the score cannot overflow.
		static constexpr int MaxStompChainDoublings = 16;
		// An enemy knocked out by a shell, a fireball or a block bumped under it.
		static constexpr int KnockedOutEnemy = 200;
		static constexpr int KickedShell = 400;
		static constexpr int Coin = 200;
		static constexpr int PowerUp = 1000;
		static constexpr int BrokenBrick = 50;
		// For every second left on the level timer when the level is completed.
		static constexpr int TimeBonusPerSecond = 50;
	};
} // namespace valle
