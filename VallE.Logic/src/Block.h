#pragma once

#include <optional>

#include "Entity.h"
#include "TileMap.h"

namespace valle
{
	// Brick or question block: one solid cell that the tile collisions treat like a tile (see TileMap).
	// Being hit from below is reported to the observers (OnBlockHit); breaking bricks and releasing the
	// contents are Phase 3 rules.
	class Block : public Entity
	{
	public:
		Block(int id, EEntityType type, TileCell cell, std::optional<EEntityType> contents);

		TileCell GetCell() const;
		// The item a question block releases when hit; empty for a brick.
		std::optional<EEntityType> GetContents() const;

	private:
		TileCell m_cell;
		std::optional<EEntityType> m_contents;
	};
} // namespace valle
