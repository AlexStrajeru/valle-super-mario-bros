#include "Entity.h"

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

	void Entity::SetState(EEntityState state)
	{
		m_state = state;
	}

	void Entity::SetFacing(EDirection facing)
	{
		m_facing = facing;
	}
} // namespace valle
