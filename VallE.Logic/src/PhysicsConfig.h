#pragma once

namespace valle
{
	// Every tuning value of the game, in tiles and seconds (implementation plan, section 6.2).
	// No physics number may appear anywhere else in the logic: tune here, in short playtest sessions.
	struct PhysicsConfig
	{
		// Fixed simulation step. The real frame time is clamped first, so a debugger pause or a window drag
		// does not cause a burst of steps.
		static constexpr float StepDuration = 1.f / 120.f;
		static constexpr float MaxFrameDuration = 0.1f;

		static constexpr float MaxWalkSpeed = 6.f;
		static constexpr float MaxRunSpeed = 9.5f;
		static constexpr float WalkAcceleration = 14.f;
		static constexpr float RunAcceleration = 20.f;
		static constexpr float ReleaseDeceleration = 16.f;
		static constexpr float SkidDeceleration = 40.f;
		// Share of the ground acceleration available in the air.
		static constexpr float AirControl = 0.85f;

		// The jump speed grows linearly from standing to running jump with the horizontal speed.
		static constexpr float StandingJumpSpeed = 16.f;
		static constexpr float RunningJumpSpeed = 18.5f;
		// Variable jump height: while rising with jump held the gravity is low; releasing jump switches to the
		// falling gravity. Jump height = v^2 / (2 * g), so 16^2 / (2 * 32) = 4 tiles.
		static constexpr float RisingGravity = 32.f;
		static constexpr float FallingGravity = 90.f;
		static constexpr float TerminalFallSpeed = 17.f;
		// A jump still works this long after walking off a ledge.
		static constexpr float CoyoteTime = 0.08f;
		// A jump pressed this long before landing still triggers on landing.
		static constexpr float JumpBufferTime = 0.10f;

		// A rising player whose head clips a block corner by at most this much is nudged sideways.
		static constexpr float CornerCorrection = 0.25f;
		// Falling this far below the bottom of the level kills the player.
		static constexpr float PitDeathDepth = 2.f;
		// Entities further than this from the player are inactive. Larger than the widest view (35 tiles), so
		// the rule never depends on the screen.
		static constexpr float ActivationDistance = 40.f;

		// Hitboxes are narrower than the sprite (12 of 16 art pixels) so near misses feel fair.
		static constexpr float PlayerWidth = 0.75f;
		static constexpr float SmallPlayerHeight = 0.875f;
		static constexpr float BigPlayerHeight = 1.75f;

		// Stomping an enemy bounces the player up; holding jump bounces higher (section 6.2).
		static constexpr float StompBounceSpeed = 12.f;
		static constexpr float StompBounceSpeedJumpHeld = 16.f;
		// After taking damage, enemy contact is ignored this long (section 7.2).
		static constexpr float InvincibilityDuration = 2.f;
		// The world stands still this long after the player dies, before the level restarts or the game ends.
		static constexpr float DeathPauseDuration = 2.f;

		// Walking enemies and items keep a constant speed and turn around at walls.
		static constexpr float EnemyWalkSpeed = 2.f;
		static constexpr float ItemWalkSpeed = 3.f;
		// Enemies are slightly smaller than their tile so contact feels fair.
		static constexpr float EnemySize = 0.875f;
		static constexpr float ItemSize = 0.875f;
		static constexpr float CoinWidth = 0.5f;
		static constexpr float CoinHeight = 0.75f;
		// A stomped enemy stays flat on the ground this long before it disappears.
		static constexpr float StompedEnemyDuration = 0.5f;
		// An enemy knocked out by a shell, a fireball or a bumped block hops up, then falls out of the level.
		static constexpr float KnockOutHopSpeed = 8.f;

		// A walking Koopa is taller than a Goomba; in its shell it has the Goomba size.
		static constexpr float KoopaHeight = 1.375f;
		static constexpr float ShellSlideSpeed = 10.f;
		// A shell left alone this long gets back up and walks again.
		static constexpr float ShellWakeUpDuration = 5.f;
		// Right after a kick the shell still overlaps the player; it cannot hurt the player during this time.
		static constexpr float KickGraceDuration = 0.2f;

		// An item released by a question block rises out of it at this speed before it starts moving.
		static constexpr float ItemEmergeSpeed = 2.f;

		// Fireballs fly forward, bounce along the ground and burst against a wall.
		static constexpr float FireballSize = 0.375f;
		static constexpr float FireballSpeed = 12.f;
		static constexpr float FireballGravity = 60.f;
		static constexpr float FireballBounceSpeed = 7.f;
		// A fireball that hits nothing disappears after this long.
		static constexpr float FireballLifetime = 2.f;
		static constexpr int MaxFireballs = 2;
	};
} // namespace valle
