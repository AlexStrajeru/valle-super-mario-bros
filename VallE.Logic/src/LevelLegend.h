#pragma once

#include <optional>

#include "VallE/EEntityType.h"
#include "VallE/ETileType.h"

namespace valle
{
	// What an entity symbol of a level file creates.
	struct EntitySymbol
	{
		EEntityType type;
		std::optional<EEntityType> contents;
	};

	// The one place that defines the characters of a level file (implementation plan, section 9.3).
	// The level editor will write the same symbols.
	//
	//   .  empty            #  ground          H  hard block     P  pipe          |  flagpole (goal)
	//   M  player start     G  Goomba          K  Koopa          C  coin
	//   B  brick block      ?  question block with a coin        *  question block with a mushroom
	//   F  question block with a Fire Flower
	//
	// A cell that holds an entity has an empty tile.
	class LevelLegend
	{
	public:
		static constexpr char EmptySymbol = '.';
		static constexpr char PlayerSpawnSymbol = 'M';

		static std::optional<ETileType> FindTile(char symbol);
		static std::optional<EntitySymbol> FindEntity(char symbol);
	};
} // namespace valle
