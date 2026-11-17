#pragma once

#include "VallE/EDirection.h"
#include "VallE/EEntityState.h"
#include "VallE/EEntityType.h"

namespace valle
{
	// Read-only view of an entity, polled by the UI every frame.
	// Positions and sizes are in world units (1 unit = 1 tile); the position is the top-left corner of the hitbox.
	class IEntity
	{
	public:
		virtual ~IEntity() = default;

		// Stable for the whole lifetime of the entity and unique within a game,
		// so the UI can attach animations and effects to it.
		virtual int GetId() const = 0;
		virtual EEntityType GetType() const = 0;
		virtual EEntityState GetState() const = 0;
		virtual float GetX() const = 0;
		virtual float GetY() const = 0;
		virtual float GetWidth() const = 0;
		virtual float GetHeight() const = 0;
		virtual EDirection GetFacing() const = 0;
		virtual bool IsActive() const = 0;
	};
} // namespace valle
