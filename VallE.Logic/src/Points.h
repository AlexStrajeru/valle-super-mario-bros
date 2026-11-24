#pragma once

namespace valle
{
	// Points awarded by the game rules, in one place like the physics values in PhysicsConfig.
	struct Points
	{
		static constexpr int StompedEnemy = 100;
		static constexpr int Coin = 200;
		static constexpr int PowerUp = 1000;
		static constexpr int BrokenBrick = 50;
	};
} // namespace valle
