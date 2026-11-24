#include "Block.h"

namespace valle
{
	namespace
	{
		PhysicsBody MakeCellBody(TileCell cell)
		{
			PhysicsBody body;
			body.x = static_cast<float>(cell.column);
			body.y = static_cast<float>(cell.row);
			return body;
		}
	} // namespace

	Block::Block(int id, EEntityType type, TileCell cell, std::optional<EEntityType> contents)
	    : Entity(id, type, MakeCellBody(cell)), m_cell(cell), m_contents(contents)
	{
	}

	TileCell Block::GetCell() const
	{
		return m_cell;
	}

	std::optional<EEntityType> Block::GetContents() const
	{
		return m_contents;
	}
} // namespace valle
