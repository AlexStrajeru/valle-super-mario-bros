#pragma once

#include <functional>
#include <map>
#include <memory>

#include "Entity.h"
#include "Level.h"

namespace valle
{
	// One registry from entity type to constructor, shared by level loading, block contents and later the
	// level editor (replaces LevelParser::CreateEntity from class diagram v1).
	// The player is not built here: Game owns it separately because it needs the concrete Player.
	class EntityFactory
	{
	public:
		using Creator = std::function<std::unique_ptr<Entity>(int id, const EntitySpawn& spawn)>;

		// Registers every entity type implemented so far.
		EntityFactory();

		// Replaces any creator already registered for the type.
		void Register(EEntityType type, Creator creator);
		bool CanCreate(EEntityType type) const;
		// nullptr when no creator is registered for the type yet.
		std::unique_ptr<Entity> Create(int id, const EntitySpawn& spawn) const;

	private:
		std::map<EEntityType, Creator> m_creators;
	};
} // namespace valle
