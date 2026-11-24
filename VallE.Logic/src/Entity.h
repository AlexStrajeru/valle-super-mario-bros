#pragma once

#include "ECollisionSide.h"
#include "IGameContext.h"
#include "PhysicsBody.h"
#include "VallE/IEntity.h"

namespace valle
{
	// Base class of every object in a level: player, enemies, items, blocks.
	// Implements the read-only IEntity view from a PhysicsBody; subclasses add behaviour in Update and
	// OnCollision and report results through IGameContext.
	class Entity : public IEntity
	{
	public:
		Entity(int id, EEntityType type, PhysicsBody body);

		int GetId() const override;
		EEntityType GetType() const override;
		EEntityState GetState() const override;
		float GetX() const override;
		float GetY() const override;
		float GetWidth() const override;
		float GetHeight() const override;
		EDirection GetFacing() const override;
		bool IsActive() const override;

		// One fixed step. Only active entities are updated.
		virtual void Update(float duration, IGameContext& context);
		// Reaction to touching another active entity; side is the side of this entity that was touched.
		// Entity-entity collisions are resolved from Phase 3 on (stomps, pickups, shells).
		virtual void OnCollision(Entity& other, ECollisionSide side, IGameContext& context);

		void SetActive(bool isActive);
		PhysicsBody& GetBody();
		const PhysicsBody& GetBody() const;

	protected:
		void SetState(EEntityState state);
		void SetFacing(EDirection facing);

	private:
		int m_id;
		EEntityType m_type;
		EEntityState m_state = EEntityState::Normal;
		EDirection m_facing = EDirection::Right;
		bool m_isActive = true;
		PhysicsBody m_body;
	};
} // namespace valle
