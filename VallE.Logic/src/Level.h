#pragma once

#include <optional>
#include <string>
#include <vector>

#include "TileMap.h"
#include "VallE/EEntityType.h"
#include "VallE/ILevel.h"

namespace valle
{
	// Header of a level file (the key=value lines above the grid).
	struct LevelInfo
	{
		std::string name;
		// Seconds; kept for the level timer of the Target tier (decision D7), not used by the MVP rules.
		int timeLimit = 300;
		// Theme name for the UI (sky colour, music); the logic never interprets it.
		std::string background = "overworld";
	};

	// Where an entity starts. Blocks may hold an item that pops out when they are hit.
	struct EntitySpawn
	{
		EEntityType type = EEntityType::Goomba;
		TileCell cell;
		std::optional<EEntityType> contents;
	};

	// One playable level as read from its file: the tile grid, the player start and the entity starts.
	// Per-level state only; run-wide state (score, lives, form) lives in Game.
	class Level : public ILevel
	{
	public:
		Level(LevelInfo info, TileMap tileMap, TileCell playerSpawn, std::vector<EntitySpawn> entitySpawns);

		int GetWidth() const override;
		int GetHeight() const override;
		ETileType GetTile(int column, int row) const override;

		const LevelInfo& GetInfo() const;
		TileMap& GetTileMap();
		const TileMap& GetTileMap() const;
		TileCell GetPlayerSpawn() const;
		const std::vector<EntitySpawn>& GetEntitySpawns() const;

	private:
		LevelInfo m_info;
		TileMap m_tileMap;
		TileCell m_playerSpawn;
		std::vector<EntitySpawn> m_entitySpawns;
	};
} // namespace valle
