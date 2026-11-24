#include "PowerUp.h"

#include "CollisionSystem.h"
#include "PhysicsConfig.h"
#include "Points.h"

namespace valle
{
	PowerUp::PowerUp(int id, EEntityType type, TileCell cell)
	    : Entity(id, type, MakeBodyInCell(cell, PhysicsConfig::ItemSize, PhysicsConfig::ItemSize))
	{
	}

	void PowerUp::Update(float duration, IGameContext& context)
	{
		UpdateEmerging(duration, context.GetTileMap());
	}

	void PowerUp::OnCollision(Entity& other, ECollisionSide /*side*/, IGameContext& context)
	{
		if (other.GetType() != EEntityType::Player)
		{
			return;
		}
		context.ReportPointsAwarded(Points::PowerUp, GetX(), GetY());
		MarkForRemoval();
	}

	bool PowerUp::UpdateEmerging(float duration, const TileMap& tileMap)
	{
		if (m_isEmerging && !CollisionSystem::IsAreaFree(GetBody(), tileMap))
		{
			// No collisions while rising: the block it comes out of is solid.
			GetBody().y -= PhysicsConfig::ItemEmergeSpeed * duration;
			return true;
		}
		m_isEmerging = false;
		return false;
	}
} // namespace valle
