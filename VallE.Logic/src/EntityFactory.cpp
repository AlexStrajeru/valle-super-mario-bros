#include "EntityFactory.h"

#include <utility>

#include "Block.h"
#include "Coin.h"
#include "Goomba.h"
#include "Koopa.h"
#include "Mushroom.h"
#include "PowerUp.h"

namespace valle
{
	namespace
	{
		std::unique_ptr<Entity> CreateBlock(int id, const EntitySpawn& spawn)
		{
			return std::make_unique<Block>(id, spawn.type, spawn.cell, spawn.contents);
		}

		// For the entity types whose constructor only needs the starting cell.
		template <typename EntityType> std::unique_ptr<Entity> CreateInCell(int id, const EntitySpawn& spawn)
		{
			return std::make_unique<EntityType>(id, spawn.cell);
		}
	} // namespace

	EntityFactory::EntityFactory()
	{
		// Fireballs start at a free position, not in a cell, so Game builds them directly.
		Register(EEntityType::BrickBlock, CreateBlock);
		Register(EEntityType::QuestionBlock, CreateBlock);
		Register(EEntityType::Goomba, CreateInCell<Goomba>);
		Register(EEntityType::Koopa, CreateInCell<Koopa>);
		Register(EEntityType::Coin, CreateInCell<Coin>);
		Register(EEntityType::Mushroom, CreateInCell<Mushroom>);
		Register(EEntityType::FireFlower, [](int id, const EntitySpawn& spawn) {
			return std::make_unique<PowerUp>(id, EEntityType::FireFlower, spawn.cell);
		});
	}

	void EntityFactory::Register(EEntityType type, Creator creator)
	{
		m_creators[type] = std::move(creator);
	}

	bool EntityFactory::CanCreate(EEntityType type) const
	{
		return m_creators.contains(type);
	}

	std::unique_ptr<Entity> EntityFactory::Create(int id, const EntitySpawn& spawn) const
	{
		const auto creator = m_creators.find(spawn.type);
		return creator == m_creators.end() ? nullptr : creator->second(id, spawn);
	}
} // namespace valle
