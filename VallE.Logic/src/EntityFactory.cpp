#include "EntityFactory.h"

#include <utility>

#include "Block.h"

namespace valle
{
	namespace
	{
		std::unique_ptr<Entity> CreateBlock(int id, const EntitySpawn& spawn)
		{
			return std::make_unique<Block>(id, spawn.type, spawn.cell, spawn.contents);
		}
	} // namespace

	EntityFactory::EntityFactory()
	{
		// shortcut: Goomba, Koopa, Coin and the items arrive in Phase 3; their spawns are parsed but skipped.
		Register(EEntityType::BrickBlock, CreateBlock);
		Register(EEntityType::QuestionBlock, CreateBlock);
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
