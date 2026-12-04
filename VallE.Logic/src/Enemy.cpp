#include "Enemy.h"

#include <cmath>

#include "PhysicsConfig.h"
#include "PhysicsSystem.h"
#include "Points.h"

namespace valle
{
	void Enemy::OnCollision(Entity& other, ECollisionSide side, IGameContext& context)
	{
		if (IsDefeated())
		{
			return;
		}
		if (other.GetType() == EEntityType::Player)
		{
			OnPlayerContact(other, side, context);
			return;
		}
		auto* enemy = dynamic_cast<Enemy*>(&other);
		if (enemy != nullptr && !enemy->IsDefeated())
		{
			OnEnemyContact(*enemy, context);
		}
	}

	void Enemy::KnockOut(IGameContext& context)
	{
		if (IsDefeated())
		{
			return;
		}
		SetState(EEntityState::KnockedOut);
		PhysicsBody& body = GetBody();
		body.velocityX = 0.f;
		body.velocityY = -PhysicsConfig::KnockOutHopSpeed;
		body.isGrounded = false;
		context.ReportEnemyDefeated(GetType());
		context.ReportPointsAwarded(Points::KnockedOutEnemy, GetX(), GetY());
	}

	bool Enemy::IsDefeated() const
	{
		return GetState() == EEntityState::Stomped || GetState() == EEntityState::KnockedOut;
	}

	bool Enemy::CanBeStomped() const
	{
		return GetState() == EEntityState::Normal;
	}

	bool Enemy::IsHarmful() const
	{
		return GetState() == EEntityState::Normal;
	}

	bool Enemy::UpdateKnockedOut(float duration)
	{
		if (GetState() != EEntityState::KnockedOut)
		{
			return false;
		}
		// No tile collisions: it falls through the ground; Game removes it once it is below the level.
		PhysicsBody& body = GetBody();
		PhysicsSystem::ApplyGravity(body, PhysicsConfig::FallingGravity, duration);
		body.y += body.velocityY * duration;
		return true;
	}

	void Enemy::StartWalkingLeft()
	{
		GetBody().velocityX = -PhysicsConfig::EnemyWalkSpeed;
		SetFacing(EDirection::Left);
	}

	void Enemy::OnEnemyContact(Enemy& other, IGameContext& /*context*/)
	{
		if (GetState() == EEntityState::Normal)
		{
			TurnAwayFrom(other);
		}
	}

	void Enemy::TurnAwayFrom(const Entity& other)
	{
		PhysicsBody& body = GetBody();
		const bool isOnTheLeft = body.GetCenterX() < other.GetBody().GetCenterX();
		body.velocityX = (isOnTheLeft ? -1.f : 1.f) * std::abs(body.velocityX);
		SetFacing(isOnTheLeft ? EDirection::Left : EDirection::Right);
	}
} // namespace valle
