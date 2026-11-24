#include "Fireball.h"

#include "Enemy.h"
#include "PhysicsConfig.h"
#include "PhysicsSystem.h"

namespace valle
{
	namespace
	{
		PhysicsBody MakeFireballBody(float x, float y, EDirection direction)
		{
			PhysicsBody body;
			body.x = x;
			body.y = y;
			body.width = PhysicsConfig::FireballSize;
			body.height = PhysicsConfig::FireballSize;
			body.velocityX =
			    direction == EDirection::Right ? PhysicsConfig::FireballSpeed : -PhysicsConfig::FireballSpeed;
			return body;
		}
	} // namespace

	Fireball::Fireball(int id, float x, float y, EDirection direction)
	    : Entity(id, EEntityType::Fireball, MakeFireballBody(x, y, direction)),
	      m_lifetime(PhysicsConfig::FireballLifetime)
	{
		SetFacing(direction);
	}

	void Fireball::Update(float duration, IGameContext& context)
	{
		m_lifetime -= duration;
		PhysicsSystem::Step(GetBody(), PhysicsConfig::FireballGravity, duration, context.GetTileMap());
		// The collisions stop it at a wall or at a level edge.
		if (m_lifetime <= 0.f || GetBody().velocityX == 0.f)
		{
			MarkForRemoval();
			return;
		}
		if (GetBody().isGrounded)
		{
			GetBody().velocityY = -PhysicsConfig::FireballBounceSpeed;
		}
	}

	void Fireball::OnCollision(Entity& other, ECollisionSide /*side*/, IGameContext& context)
	{
		auto* enemy = dynamic_cast<Enemy*>(&other);
		if (enemy == nullptr || enemy->IsDefeated() || IsMarkedForRemoval())
		{
			return;
		}
		enemy->KnockOut(context);
		MarkForRemoval();
	}
} // namespace valle
