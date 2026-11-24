#include "Player.h"

#include <algorithm>
#include <cmath>

#include "CollisionSystem.h"
#include "Enemy.h"
#include "PhysicsConfig.h"
#include "PhysicsSystem.h"

namespace valle
{
	namespace
	{
		// Below this horizontal speed the player counts as standing still.
		constexpr float StandingSpeed = 0.01f;

		float GetHeightFor(EPlayerForm form)
		{
			return form == EPlayerForm::Small ? PhysicsConfig::SmallPlayerHeight : PhysicsConfig::BigPlayerHeight;
		}

		float MoveTowards(float current, float target, float maxChange)
		{
			if (current < target)
			{
				return std::min(current + maxChange, target);
			}
			return std::max(current - maxChange, target);
		}
	} // namespace

	Player::Player(int id, TileCell spawnCell, EPlayerForm form)
	    : Entity(id, EEntityType::Player, MakeBodyInCell(spawnCell, PhysicsConfig::PlayerWidth, GetHeightFor(form))),
	      m_form(form)
	{
	}

	const IEntity& Player::AsEntity() const
	{
		return *this;
	}

	EPlayerForm Player::GetForm() const
	{
		return m_form;
	}

	EPlayerAction Player::GetAction() const
	{
		return m_action;
	}

	bool Player::IsGrounded() const
	{
		return GetBody().isGrounded;
	}

	bool Player::IsInvincible() const
	{
		return m_invincibilityTimer > 0.f;
	}

	void Player::Update(float duration, IGameContext& context)
	{
		m_invincibilityTimer = std::max(0.f, m_invincibilityTimer - duration);
		UpdateHitboxHeight(context.GetTileMap());
		UpdateHorizontalVelocity(duration);
		TryStartJump(context);

		const TileCollisionResult result = PhysicsSystem::Step(GetBody(), GetGravity(), duration, context.GetTileMap());
		if (result.bumpedCell)
		{
			context.ReportCeilingBump(*result.bumpedCell);
		}
		if (result.touchedFlagPole)
		{
			context.ReportGoalReached();
		}

		m_coyoteTimer = GetBody().isGrounded ? PhysicsConfig::CoyoteTime : std::max(0.f, m_coyoteTimer - duration);
		m_jumpBufferTimer = std::max(0.f, m_jumpBufferTimer - duration);
		UpdateFacingAndAction();
		TryThrowFireball(context);
	}

	void Player::SetActionHeld(EInputAction action, bool isHeld)
	{
		switch (action)
		{
		case EInputAction::MoveLeft:
			m_held.moveLeft = isHeld;
			break;
		case EInputAction::MoveRight:
			m_held.moveRight = isHeld;
			break;
		case EInputAction::Run:
			m_held.run = isHeld;
			break;
		case EInputAction::Jump:
			if (isHeld && !m_held.jump)
			{
				m_jumpBufferTimer = PhysicsConfig::JumpBufferTime;
			}
			m_held.jump = isHeld;
			break;
		case EInputAction::Crouch:
			m_held.crouch = isHeld;
			break;
		case EInputAction::Fire:
			if (isHeld && !m_held.fire)
			{
				m_isFireballRequested = true;
			}
			m_held.fire = isHeld;
			break;
		case EInputAction::Pause:
			// Handled by Game.
			break;
		}
	}

	void Player::OnCollision(Entity& other, ECollisionSide side, IGameContext& context)
	{
		if (m_action == EPlayerAction::Dead)
		{
			return;
		}
		switch (other.GetType())
		{
		case EEntityType::Goomba:
		case EEntityType::Koopa:
			HitEnemy(other, side, context);
			break;
		case EEntityType::Mushroom:
			if (m_form == EPlayerForm::Small)
			{
				SetForm(EPlayerForm::Big, context);
			}
			break;
		case EEntityType::FireFlower:
			if (m_form != EPlayerForm::Fire)
			{
				SetForm(m_form == EPlayerForm::Small ? EPlayerForm::Big : EPlayerForm::Fire, context);
			}
			break;
		default:
			break;
		}
	}

	void Player::TakeDamage(IGameContext& context)
	{
		if (IsInvincible() || m_action == EPlayerAction::Dead)
		{
			return;
		}
		if (m_form == EPlayerForm::Small)
		{
			context.ReportPlayerKilled();
			return;
		}
		SetForm(EPlayerForm::Small, context);
		m_invincibilityTimer = PhysicsConfig::InvincibilityDuration;
	}

	void Player::Die()
	{
		m_action = EPlayerAction::Dead;
		GetBody().velocityX = 0.f;
		GetBody().velocityY = 0.f;
		m_invincibilityTimer = 0.f;
	}

	void Player::HitEnemy(const Entity& other, ECollisionSide side, IGameContext& context)
	{
		// Goomba and Koopa are the enemy types; both derive from Enemy.
		const auto& enemy = static_cast<const Enemy&>(other);
		if (side == ECollisionSide::Bottom && enemy.CanBeStomped())
		{
			PhysicsBody& body = GetBody();
			body.velocityY = -(m_held.jump ? PhysicsConfig::StompBounceSpeedJumpHeld : PhysicsConfig::StompBounceSpeed);
			body.isGrounded = false;
		}
		else if (enemy.IsHarmful())
		{
			TakeDamage(context);
		}
	}

	void Player::TryThrowFireball(IGameContext& context)
	{
		if (!m_isFireballRequested)
		{
			return;
		}
		m_isFireballRequested = false;
		if (m_form != EPlayerForm::Fire || IsCrouching())
		{
			return;
		}
		// From the hand on the side the player faces.
		const PhysicsBody& body = GetBody();
		const bool isFacingRight = GetFacing() == EDirection::Right;
		const float x = isFacingRight ? body.GetRight() : body.x - PhysicsConfig::FireballSize;
		const float y = body.y + (body.height - PhysicsConfig::FireballSize) / 2.f;
		context.SpawnFireball(x, y, GetFacing());
	}

	void Player::SetForm(EPlayerForm form, IGameContext& context)
	{
		m_form = form;
		UpdateHitboxHeight(context.GetTileMap());
		context.ReportPlayerFormChanged(form);
	}

	void Player::UpdateHitboxHeight(const TileMap& tileMap)
	{
		const float targetHeight = IsCrouching() ? PhysicsConfig::SmallPlayerHeight : GetHeightFor(m_form);
		PhysicsBody& body = GetBody();
		if (targetHeight == body.height)
		{
			return;
		}
		PhysicsBody resized = body;
		resized.height = targetHeight;
		resized.y = body.GetBottom() - targetHeight;
		if (targetHeight < body.height || CollisionSystem::IsAreaFree(resized, tileMap))
		{
			body.height = resized.height;
			body.y = resized.y;
		}
	}

	int Player::GetInputDirection() const
	{
		return (m_held.moveRight ? 1 : 0) - (m_held.moveLeft ? 1 : 0);
	}

	bool Player::IsCrouching() const
	{
		// Only the big forms can crouch, and only on the ground.
		return m_form != EPlayerForm::Small && m_held.crouch && GetBody().isGrounded;
	}

	void Player::UpdateHorizontalVelocity(float duration)
	{
		PhysicsBody& body = GetBody();
		const float control = body.isGrounded ? 1.f : PhysicsConfig::AirControl;
		const int direction = IsCrouching() ? 0 : GetInputDirection();
		const float maxSpeed = m_held.run ? PhysicsConfig::MaxRunSpeed : PhysicsConfig::MaxWalkSpeed;

		if (direction == 0)
		{
			body.velocityX = MoveTowards(body.velocityX, 0.f, PhysicsConfig::ReleaseDeceleration * control * duration);
		}
		else if (body.velocityX * static_cast<float>(direction) < 0.f)
		{
			// Pressing against the current motion: skid to a quick turnaround.
			body.velocityX += static_cast<float>(direction) * PhysicsConfig::SkidDeceleration * control * duration;
		}
		else if (std::abs(body.velocityX) <= maxSpeed)
		{
			const float acceleration = m_held.run ? PhysicsConfig::RunAcceleration : PhysicsConfig::WalkAcceleration;
			body.velocityX = MoveTowards(body.velocityX, static_cast<float>(direction) * maxSpeed,
			                             acceleration * control * duration);
		}
		else
		{
			// Faster than allowed, e.g. Run was released at full speed: slow down instead of snapping.
			body.velocityX = MoveTowards(body.velocityX, static_cast<float>(direction) * maxSpeed,
			                             PhysicsConfig::ReleaseDeceleration * control * duration);
		}
	}

	void Player::TryStartJump(IGameContext& context)
	{
		PhysicsBody& body = GetBody();
		const bool canJump = body.isGrounded || m_coyoteTimer > 0.f;
		if (!canJump || m_jumpBufferTimer <= 0.f)
		{
			return;
		}

		const float speedShare = std::min(std::abs(body.velocityX) / PhysicsConfig::MaxRunSpeed, 1.f);
		const float jumpSpeed = PhysicsConfig::StandingJumpSpeed +
		                        (PhysicsConfig::RunningJumpSpeed - PhysicsConfig::StandingJumpSpeed) * speedShare;
		body.velocityY = -jumpSpeed;
		body.isGrounded = false;
		m_coyoteTimer = 0.f;
		m_jumpBufferTimer = 0.f;
		context.ReportPlayerJumped();
	}

	float Player::GetGravity() const
	{
		const bool isRisingWithJumpHeld = GetBody().velocityY < 0.f && m_held.jump;
		return isRisingWithJumpHeld ? PhysicsConfig::RisingGravity : PhysicsConfig::FallingGravity;
	}

	void Player::UpdateFacingAndAction()
	{
		const PhysicsBody& body = GetBody();
		const int direction = GetInputDirection();
		// Also in the air: the player turns to the pressed direction even before the momentum changes.
		if (direction != 0 && !IsCrouching())
		{
			SetFacing(direction > 0 ? EDirection::Right : EDirection::Left);
		}

		if (!body.isGrounded)
		{
			m_action = body.velocityY < 0.f ? EPlayerAction::Jumping : EPlayerAction::Falling;
		}
		else if (IsCrouching())
		{
			m_action = EPlayerAction::Crouching;
		}
		else if (direction != 0 && body.velocityX * static_cast<float>(direction) < 0.f)
		{
			m_action = EPlayerAction::Skidding;
		}
		else if (std::abs(body.velocityX) > PhysicsConfig::MaxWalkSpeed)
		{
			m_action = EPlayerAction::Running;
		}
		else if (std::abs(body.velocityX) > StandingSpeed)
		{
			m_action = EPlayerAction::Walking;
		}
		else
		{
			m_action = EPlayerAction::Idle;
		}
	}
} // namespace valle
