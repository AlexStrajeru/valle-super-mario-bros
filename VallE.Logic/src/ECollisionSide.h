#pragma once

namespace valle
{
	// Side of an entity that was touched in an entity-entity collision, seen from the entity that reacts.
	// A player landing on a Goomba is a Top collision for the Goomba and a Bottom collision for the player.
	enum class ECollisionSide
	{
		Top,
		Bottom,
		Left,
		Right
	};
} // namespace valle
