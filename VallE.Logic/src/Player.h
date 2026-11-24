#pragma once

#include "Entity.h"
#include "TileMap.h"
#include "VallE/EInputAction.h"
#include "VallE/IPlayer.h"

namespace valle
{
	// The character the player controls (implementation plan, section 6).
	// Input arrives as held actions; every fixed step turns them into acceleration, starts jumps (with coyote
	// time and jump buffering), applies the variable-height gravity and moves through the tiles.
	//
	// Implements IEntity through Entity and IPlayer directly, without a diamond (see IPlayer.h).
	class Player : public Entity, public IPlayer
	{
	public:
		// Placed on the spawn cell: centred horizontally, feet on the bottom of the cell.
		Player(int id, TileCell spawnCell, EPlayerForm form);

		const IEntity& AsEntity() const override;
		EPlayerForm GetForm() const override;
		EPlayerAction GetAction() const override;
		bool IsGrounded() const override;
		bool IsInvincible() const override;

		void Update(float duration, IGameContext& context) override;
		// Bottom contact with an enemy is a stomp (bounce); any other contact hurts. A mushroom makes it Big.
		void OnCollision(Entity& other, ECollisionSide side, IGameContext& context) override;

		// Pressing Jump starts the jump buffer; the jump itself happens in the next step that allows it.
		void SetActionHeld(EInputAction action, bool isHeld);
		// A big player shrinks and becomes invincible for a while; a small one is killed.
		// Ignored while invincible or dead.
		void TakeDamage(IGameContext& context);
		// Stops all movement; the action becomes Dead.
		void Die();

	private:
		struct HeldActions
		{
			bool moveLeft = false;
			bool moveRight = false;
			bool run = false;
			bool jump = false;
			bool crouch = false;
		};

		// -1 for left, +1 for right, 0 for none or both.
		int GetInputDirection() const;
		bool IsCrouching() const;
		void UpdateHorizontalVelocity(float duration);
		void TryStartJump(IGameContext& context);
		float GetGravity() const;
		void UpdateFacingAndAction();
		// Changes the hitbox height with the bottom edge fixed (section 6.1) and reports the new form.
		void SetForm(EPlayerForm form, IGameContext& context);

		EPlayerForm m_form;
		EPlayerAction m_action = EPlayerAction::Idle;
		HeldActions m_held;
		float m_coyoteTimer = 0.f;
		float m_jumpBufferTimer = 0.f;
		float m_invincibilityTimer = 0.f;
	};
} // namespace valle
