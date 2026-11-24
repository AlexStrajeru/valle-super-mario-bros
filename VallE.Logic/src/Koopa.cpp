#include "Koopa.h"

#include <algorithm>

#include "CollisionSystem.h"
#include "PhysicsConfig.h"
#include "PhysicsSystem.h"
#include "Points.h"

namespace valle
{
	Koopa::Koopa(int id, TileCell cell)
	    : Enemy(id, EEntityType::Koopa, MakeBodyInCell(cell, PhysicsConfig::EnemySize, PhysicsConfig::KoopaHeight))
	{
		GetBody().velocityX = -PhysicsConfig::EnemyWalkSpeed;
		SetFacing(EDirection::Left);
	}

	void Koopa::Update(float duration, IGameContext& context)
	{
		if (UpdateKnockedOut(duration))
		{
			return;
		}
		m_playerContactCooldown = std::max(0.f, m_playerContactCooldown - duration);
		if (GetState() != EEntityState::InShell)
		{
			// Walking and sliding share the same motion; only the speed differs.
			Walk(duration, context.GetTileMap());
			return;
		}
		PhysicsSystem::Step(GetBody(), PhysicsConfig::FallingGravity, duration, context.GetTileMap());
		m_shellTimer -= duration;
		if (m_shellTimer <= 0.f && TryWakeUp(context.GetTileMap()))
		{
			GetBody().velocityX = -PhysicsConfig::EnemyWalkSpeed;
			SetFacing(EDirection::Left);
		}
	}

	bool Koopa::CanBeStomped() const
	{
		return !IsDefeated();
	}

	bool Koopa::IsHarmful() const
	{
		return GetState() == EEntityState::Normal ||
		       (GetState() == EEntityState::ShellSliding && m_playerContactCooldown <= 0.f);
	}

	void Koopa::OnPlayerContact(Entity& player, ECollisionSide side, IGameContext& context)
	{
		if (m_playerContactCooldown > 0.f)
		{
			return;
		}
		switch (GetState())
		{
		case EEntityState::Normal:
			if (side == ECollisionSide::Top)
			{
				EnterShell();
				context.ReportEnemyStomped(GetType(), GetX(), GetY());
			}
			break;
		case EEntityState::InShell:
			Kick(player, context);
			break;
		case EEntityState::ShellSliding:
			if (side == ECollisionSide::Top)
			{
				EnterShell();
			}
			break;
		default:
			break;
		}
	}

	void Koopa::OnEnemyContact(Enemy& other, IGameContext& context)
	{
		if (GetState() == EEntityState::ShellSliding)
		{
			other.KnockOut(context);
		}
		else
		{
			Enemy::OnEnemyContact(other, context);
		}
	}

	void Koopa::EnterShell()
	{
		SetState(EEntityState::InShell);
		SetHeight(PhysicsConfig::EnemySize);
		GetBody().velocityX = 0.f;
		m_shellTimer = PhysicsConfig::ShellWakeUpDuration;
		m_playerContactCooldown = PhysicsConfig::KickGraceDuration;
	}

	void Koopa::Kick(const Entity& player, IGameContext& context)
	{
		// Away from the player: a kick from the left sends the shell right.
		const bool isPlayerOnTheLeft = player.GetBody().GetCenterX() <= GetBody().GetCenterX();
		GetBody().velocityX = isPlayerOnTheLeft ? PhysicsConfig::ShellSlideSpeed : -PhysicsConfig::ShellSlideSpeed;
		SetFacing(isPlayerOnTheLeft ? EDirection::Right : EDirection::Left);
		SetState(EEntityState::ShellSliding);
		m_playerContactCooldown = PhysicsConfig::KickGraceDuration;
		context.ReportPointsAwarded(Points::KickedShell, GetX(), GetY());
	}

	bool Koopa::TryWakeUp(const TileMap& tileMap)
	{
		PhysicsBody standing = GetBody();
		standing.height = PhysicsConfig::KoopaHeight;
		standing.y = GetBody().GetBottom() - standing.height;
		if (!CollisionSystem::IsAreaFree(standing, tileMap))
		{
			return false;
		}
		SetHeight(PhysicsConfig::KoopaHeight);
		SetState(EEntityState::Normal);
		return true;
	}

	void Koopa::SetHeight(float height)
	{
		PhysicsBody& body = GetBody();
		const float bottom = body.GetBottom();
		body.height = height;
		body.y = bottom - height;
	}
} // namespace valle
