#include "Goomba.h"

#include "PhysicsConfig.h"
#include "Points.h"

namespace valle
{
	Goomba::Goomba(int id, TileCell cell)
	    : Entity(id, EEntityType::Goomba, MakeBodyInCell(cell, PhysicsConfig::EnemySize, PhysicsConfig::EnemySize))
	{
		GetBody().velocityX = -PhysicsConfig::EnemyWalkSpeed;
		SetFacing(EDirection::Left);
	}

	void Goomba::Update(float duration, IGameContext& context)
	{
		if (GetState() == EEntityState::Stomped)
		{
			m_stompedTimer -= duration;
			if (m_stompedTimer <= 0.f)
			{
				MarkForRemoval();
			}
			return;
		}
		Walk(duration, context.GetTileMap());
	}

	void Goomba::OnCollision(Entity& other, ECollisionSide side, IGameContext& context)
	{
		if (GetState() != EEntityState::Normal || other.GetType() != EEntityType::Player || side != ECollisionSide::Top)
		{
			return;
		}
		SetState(EEntityState::Stomped);
		GetBody().velocityX = 0.f;
		m_stompedTimer = PhysicsConfig::StompedEnemyDuration;
		context.ReportEnemyDefeated(GetType());
		context.ReportPointsAwarded(Points::StompedEnemy, GetX(), GetY());
	}
} // namespace valle
