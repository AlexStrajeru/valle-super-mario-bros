#include "Entity.h"

#include "PhysicsConfig.h"
#include "PhysicsSystem.h"

namespace valle
{
	Entity::Entity(int id, EEntityType type, PhysicsBody body) : m_id(id), m_type(type), m_body(body) {}

	int Entity::GetId() const
	{
		return m_id;
	}

	EEntityType Entity::GetType() const
	{
		return m_type;
	}

	EEntityState Entity::GetState() const
	{
		return m_state;
	}

	float Entity::GetX() const
	{
		return m_body.x;
	}

	float Entity::GetY() const
	{
		return m_body.y;
	}

	float Entity::GetWidth() const
	{
		return m_body.width;
	}

	float Entity::GetHeight() const
	{
		return m_body.height;
	}

	EDirection Entity::GetFacing() const
	{
		return m_facing;
	}

	bool Entity::IsActive() const
	{
		return m_isActive;
	}

	void Entity::Update(float /*duration*/, IGameContext& /*context*/) {}

	void Entity::OnCollision(Entity& /*other*/, ECollisionSide /*side*/, IGameContext& /*context*/) {}

	void Entity::SetActive(bool isActive)
	{
		m_isActive = isActive;
	}

	PhysicsBody& Entity::GetBody()
	{
		return m_body;
	}

	const PhysicsBody& Entity::GetBody() const
	{
		return m_body;
	}

	void Entity::MarkForRemoval()
	{
		m_isMarkedForRemoval = true;
	}

	bool Entity::IsMarkedForRemoval() const
	{
		return m_isMarkedForRemoval;
	}

	PhysicsBody Entity::MakeBodyInCell(TileCell cell, float width, float height)
	{
		PhysicsBody body;
		body.width = width;
		body.height = height;
		body.x = static_cast<float>(cell.column) + (1.f - width) / 2.f;
		body.y = static_cast<float>(cell.row + 1) - height;
		return body;
	}

	void Entity::SetState(EEntityState state)
	{
		m_state = state;
	}

	void Entity::SetFacing(EDirection facing)
	{
		m_facing = facing;
	}

	void Entity::Walk(float duration, const TileMap& tileMap)
	{
		const float walkVelocity = m_body.velocityX;
		PhysicsSystem::Step(m_body, PhysicsConfig::FallingGravity, duration, tileMap);
		// The collisions stop a body at a wall or a level edge; a walker turns around instead.
		m_body.velocityX = m_body.velocityX == 0.f ? -walkVelocity : walkVelocity;
		SetFacing(m_body.velocityX < 0.f ? EDirection::Left : EDirection::Right);
	}
} // namespace valle
