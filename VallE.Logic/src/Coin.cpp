#include "Coin.h"

#include "PhysicsConfig.h"

namespace valle
{
	Coin::Coin(int id, TileCell cell)
	    : Entity(id, EEntityType::Coin, MakeBodyInCell(cell, PhysicsConfig::CoinWidth, PhysicsConfig::CoinHeight))
	{
	}

	void Coin::OnCollision(Entity& other, ECollisionSide /*side*/, IGameContext& context)
	{
		if (other.GetType() != EEntityType::Player)
		{
			return;
		}
		context.ReportCoinCollected(GetX(), GetY());
		MarkForRemoval();
	}
} // namespace valle
