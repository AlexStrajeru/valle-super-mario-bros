#include "Mushroom.h"

#include "PhysicsConfig.h"
#include "Points.h"

namespace valle
{
	Mushroom::Mushroom(int id, TileCell cell)
	    : Entity(id, EEntityType::Mushroom, MakeBodyInCell(cell, PhysicsConfig::ItemSize, PhysicsConfig::ItemSize))
	{
		GetBody().velocityX = PhysicsConfig::ItemWalkSpeed;
	}

	void Mushroom::Update(float duration, IGameContext& context)
	{
		Walk(duration, context.GetTileMap());
	}

	void Mushroom::OnCollision(Entity& other, ECollisionSide /*side*/, IGameContext& context)
	{
		if (other.GetType() != EEntityType::Player)
		{
			return;
		}
		context.ReportPointsAwarded(Points::PowerUp, GetX(), GetY());
		MarkForRemoval();
	}
} // namespace valle
