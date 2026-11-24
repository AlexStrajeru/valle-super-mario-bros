#include "LevelLegend.h"

namespace valle
{
	std::optional<ETileType> LevelLegend::FindTile(char symbol)
	{
		switch (symbol)
		{
		case EmptySymbol:
			return ETileType::Empty;
		case '#':
			return ETileType::Ground;
		case 'H':
			return ETileType::HardBlock;
		case 'P':
			return ETileType::Pipe;
		case '|':
			return ETileType::FlagPole;
		default:
			return std::nullopt;
		}
	}

	std::optional<EntitySymbol> LevelLegend::FindEntity(char symbol)
	{
		switch (symbol)
		{
		case 'G':
			return EntitySymbol{EEntityType::Goomba, std::nullopt};
		case 'K':
			return EntitySymbol{EEntityType::Koopa, std::nullopt};
		case 'C':
			return EntitySymbol{EEntityType::Coin, std::nullopt};
		case 'B':
			return EntitySymbol{EEntityType::BrickBlock, std::nullopt};
		case '?':
			return EntitySymbol{EEntityType::QuestionBlock, EEntityType::Coin};
		case '*':
			return EntitySymbol{EEntityType::QuestionBlock, EEntityType::Mushroom};
		case 'F':
			return EntitySymbol{EEntityType::QuestionBlock, EEntityType::FireFlower};
		default:
			return std::nullopt;
		}
	}
} // namespace valle
