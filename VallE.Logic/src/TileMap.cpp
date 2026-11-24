#include "TileMap.h"

#include <stdexcept>

namespace valle
{
	TileMap::TileMap(int width, int height)
	    : m_width(width), m_height(height),
	      m_tiles(static_cast<std::size_t>(width > 0 && height > 0 ? width * height : 0), ETileType::Empty),
	      m_blockIds(m_tiles.size(), NoBlock)
	{
		if (width <= 0 || height <= 0)
		{
			throw std::invalid_argument("A tile map needs a positive width and height");
		}
	}

	int TileMap::GetWidth() const
	{
		return m_width;
	}

	int TileMap::GetHeight() const
	{
		return m_height;
	}

	ETileType TileMap::GetTile(TileCell cell) const
	{
		return Contains(cell) ? m_tiles[GetIndex(cell)] : ETileType::Empty;
	}

	void TileMap::SetTile(TileCell cell, ETileType tileType)
	{
		if (Contains(cell))
		{
			m_tiles[GetIndex(cell)] = tileType;
		}
	}

	std::optional<int> TileMap::GetBlockAt(TileCell cell) const
	{
		if (!Contains(cell) || m_blockIds[GetIndex(cell)] == NoBlock)
		{
			return std::nullopt;
		}
		return m_blockIds[GetIndex(cell)];
	}

	void TileMap::SetBlock(TileCell cell, int entityId)
	{
		if (Contains(cell))
		{
			m_blockIds[GetIndex(cell)] = entityId;
		}
	}

	void TileMap::ClearBlock(TileCell cell)
	{
		SetBlock(cell, NoBlock);
	}

	bool TileMap::IsSolid(TileCell cell) const
	{
		return GetTile(cell) != ETileType::Empty || GetBlockAt(cell).has_value();
	}

	bool TileMap::Contains(TileCell cell) const
	{
		return cell.column >= 0 && cell.column < m_width && cell.row >= 0 && cell.row < m_height;
	}

	std::size_t TileMap::GetIndex(TileCell cell) const
	{
		return static_cast<std::size_t>(cell.row) * static_cast<std::size_t>(m_width) +
		       static_cast<std::size_t>(cell.column);
	}
} // namespace valle
