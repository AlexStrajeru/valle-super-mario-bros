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
		// Game calls it on both entities of a pair (stomps, pickups, damage).
		virtual void OnCollision(Entity& other, ECollisionSide side, IGameContext& context);

		void SetActive(bool isActive);
		PhysicsBody& GetBody();
		const PhysicsBody& GetBody() const;

		// Game removes the entity at the end of the current step and notifies the observers.
		void MarkForRemoval();
		bool IsMarkedForRemoval() const;

	protected:
		// A hitbox centred horizontally in the cell, resting on the bottom of the cell.
		static PhysicsBody MakeBodyInCell(TileCell cell, float width, float height);

		void SetState(EEntityState state);
		void SetFacing(EDirection facing);
		// Shared by walking enemies and items: falls, moves at a constant speed and turns around at walls and at
		// the level edges.
		void Walk(float duration, const TileMap& tileMap);

	private:
		int m_id;
		EEntityType m_type;
		EEntityState m_state = EEntityState::Normal;
		EDirection m_facing = EDirection::Right;
		bool m_isActive = true;
		bool m_isMarkedForRemoval = false;
		PhysicsBody m_body;
	};
} // namespace valle
