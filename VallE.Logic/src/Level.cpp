#include "Level.h"

#include <utility>

namespace valle
{
	Level::Level(LevelInfo info, TileMap tileMap, TileCell playerSpawn, std::vector<EntitySpawn> entitySpawns)
	    : m_info(std::move(info)), m_tileMap(std::move(tileMap)), m_playerSpawn(playerSpawn),
	      m_entitySpawns(std::move(entitySpawns))
	{
	}

	int Level::GetWidth() const
	{
		return m_tileMap.GetWidth();
	}

	int Level::GetHeight() const
	{
		return m_tileMap.GetHeight();
	}

	ETileType Level::GetTile(int column, int row) const
	{
		return m_tileMap.GetTile({column, row});
	}

	const LevelInfo& Level::GetInfo() const
	{
		return m_info;
	}

	TileMap& Level::GetTileMap()
	{
		return m_tileMap;
	}

	const TileMap& Level::GetTileMap() const
	{
		return m_tileMap;
	}

	TileCell Level::GetPlayerSpawn() const
	{
		return m_playerSpawn;
	}

	const std::vector<EntitySpawn>& Level::GetEntitySpawns() const
	{
		return m_entitySpawns;
	}
} // namespace valle
