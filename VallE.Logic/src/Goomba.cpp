#include "Goomba.h"

#include "PhysicsConfig.h"

namespace valle
{
	Goomba::Goomba(int id, TileCell cell)
	    : Enemy(id, EEntityType::Goomba, MakeBodyInCell(cell, PhysicsConfig::EnemySize, PhysicsConfig::EnemySize))
	{
		GetBody().velocityX = -PhysicsConfig::EnemyWalkSpeed;
		SetFacing(EDirection::Left);
	}

	void Goomba::Update(float duration, IGameContext& context)
	{
		if (UpdateKnockedOut(duration))
		{
			return;
		}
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

	void Goomba::OnPlayerContact(Entity& /*player*/, ECollisionSide side, IGameContext& context)
	{
		if (side != ECollisionSide::Top)
		{
			return;
		}
		SetState(EEntityState::Stomped);
		GetBody().velocityX = 0.f;
		m_stompedTimer = PhysicsConfig::StompedEnemyDuration;
		context.ReportEnemyStomped(GetType(), GetX(), GetY());
	}
} // namespace valle
