#include "Mushroom.h"

#include "PhysicsConfig.h"

namespace valle
{
	Mushroom::Mushroom(int id, TileCell cell) : PowerUp(id, EEntityType::Mushroom, cell)
	{
		GetBody().velocityX = PhysicsConfig::ItemWalkSpeed;
	}

	void Mushroom::Update(float duration, IGameContext& context)
	{
		if (!UpdateEmerging(duration, context.GetTileMap()))
		{
			Walk(duration, context.GetTileMap());
		}
	}
} // namespace valle
