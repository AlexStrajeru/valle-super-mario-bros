#pragma once

#include "Enemy.h"
#include "TileMap.h"

namespace valle
{
	// A walking enemy that hides in its shell when stomped (InShell). Touching the still shell kicks it
	// (ShellSliding): it slides fast, bounces off walls, knocks out every enemy in its way and hurts the player.
	// Stomping a sliding shell stops it. A shell left alone gets back up after a while.
	class Koopa : public Enemy
	{
	public:
		Koopa(int id, TileCell cell);

		void Update(float duration, IGameContext& context) override;
		// A shell can be stomped too, sliding or not.
		bool CanBeStomped() const override;
		// Walking, or sliding once the kick grace is over.
		bool IsHarmful() const override;

	private:
		void OnPlayerContact(Entity& player, ECollisionSide side, IGameContext& context) override;
		void OnEnemyContact(Enemy& other, IGameContext& context) override;

		void EnterShell();
		void Kick(const Entity& player, IGameContext& context);
		// Back on its feet when there is room above the shell; returns false otherwise.
		bool TryWakeUp(const TileMap& tileMap);
		// Changes the hitbox height with the bottom edge fixed.
		void SetHeight(float height);

		float m_shellTimer = 0.f;
		// The player overlaps the Koopa for a few steps after a stomp or a kick; those steps are ignored, so one
		// contact does not stomp and then kick, and a fresh kick does not hurt the kicker.
		float m_playerContactCooldown = 0.f;
	};
} // namespace valle
