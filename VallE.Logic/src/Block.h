#pragma once

#include <optional>

#include "Entity.h"
#include "TileMap.h"
#include "VallE/EPlayerForm.h"

namespace valle
{
	// Brick or question block: one solid cell that the tile collisions treat like a tile (see TileMap).
	// A question block releases its contents once and becomes Used (a mushroom becomes a Fire Flower for a big
	// player); a brick breaks under a big player and only bumps under a small one.
	class Block : public Entity
	{
	public:
		Block(int id, EEntityType type, TileCell cell, std::optional<EEntityType> contents);

		TileCell GetCell() const;
		// The item a question block releases when hit; empty for a brick.
		std::optional<EEntityType> GetContents() const;

		// The player's head hit the block from below. A Used block ignores the hit.
		void OnBumped(EPlayerForm bumperForm, IGameContext& context);

	private:
		TileCell m_cell;
		std::optional<EEntityType> m_contents;
	};
} // namespace valle
