#include "Game.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

#include "PhysicsConfig.h"

namespace valle
{
	std::unique_ptr<IGame> IGame::Produce(const std::vector<std::string>& levelPaths)
	{
		return std::make_unique<Game>(levelPaths);
	}

	Game::Game(std::vector<std::string> levelPaths, LevelLoader levelLoader)
	    : m_levelPaths(std::move(levelPaths)), m_levelLoader(std::move(levelLoader))
	{
		if (m_levelPaths.empty())
		{
			throw std::invalid_argument("A game needs at least one level");
		}
		LoadLevel(0);
	}

	void Game::Update(float deltaTime)
	{
		if (m_status != EGameStatus::Running)
		{
			return;
		}
		m_unsimulatedTime += std::clamp(deltaTime, 0.f, PhysicsConfig::MaxFrameDuration);
		while (m_unsimulatedTime >= PhysicsConfig::StepDuration && m_status == EGameStatus::Running)
		{
			Step();
			m_unsimulatedTime -= PhysicsConfig::StepDuration;
		}
	}

	void Game::PressAction(EInputAction action)
	{
		if (action == EInputAction::Pause)
		{
			if (m_status == EGameStatus::Running || m_status == EGameStatus::Paused)
			{
				SetStatus(m_status == EGameStatus::Running ? EGameStatus::Paused : EGameStatus::Running);
			}
			return;
		}
		// Presses while paused or after the level ended are ignored, so a jump cannot be buffered across a pause.
		if (m_status == EGameStatus::Running)
		{
			m_player->SetActionHeld(action, true);
		}
	}

	void Game::ReleaseAction(EInputAction action)
	{
		// Releases always count, so no key stays held after a pause.
		m_player->SetActionHeld(action, false);
	}

	void Game::Restart()
	{
		m_score = 0;
		m_coins = 0;
		m_lives = StartingLives;
		m_playerForm = EPlayerForm::Small;
		LoadLevel(0);
		SetStatus(EGameStatus::Running);
	}

	void Game::StartNextLevel()
	{
		if (m_status != EGameStatus::LevelCompleted || !HasNextLevel())
		{
			return;
		}
		// Score, coins, lives and the player form are run-wide, so they are deliberately left untouched.
		LoadLevel(m_levelIndex + 1);
		SetStatus(EGameStatus::Running);
	}

	EGameStatus Game::GetStatus() const
	{
		return m_status;
	}

	int Game::GetScore() const
	{
		return m_score;
	}

	int Game::GetCoins() const
	{
		return m_coins;
	}

	int Game::GetLives() const
	{
		return m_lives;
	}

	bool Game::HasNextLevel() const
	{
		return m_levelIndex + 1 < m_levelPaths.size();
	}

	const IPlayer& Game::GetPlayer() const
	{
		return *m_player;
	}

	std::vector<const IEntity*> Game::GetEntities() const
	{
		std::vector<const IEntity*> entities;
		entities.reserve(m_entities.size() + 1);
		for (const std::unique_ptr<Entity>& entity : m_entities)
		{
			entities.push_back(entity.get());
		}
		entities.push_back(&m_player->AsEntity());
		return entities;
	}

	const ILevel& Game::GetLevel() const
	{
		return *m_level;
	}

	void Game::AddObserver(IGameObserver* observer)
	{
		m_observerList.Add(observer);
	}

	void Game::RemoveObserver(IGameObserver* observer)
	{
		m_observerList.Remove(observer);
	}

	void Game::CompleteLevel()
	{
		if (m_status == EGameStatus::Running)
		{
			SetStatus(EGameStatus::LevelCompleted);
		}
	}

	void Game::LoseLife()
	{
		if (m_lives == 0)
		{
			return;
		}
		--m_lives;
		const int livesLeft = m_lives;
		m_observerList.NotifyAll([livesLeft](IGameObserver& observer) { observer.OnPlayerDied(livesLeft); });
		if (m_lives == 0)
		{
			SetStatus(EGameStatus::GameOver);
			return;
		}
		// shortcut: the level restarts at once; the short pause with the death animation comes in Phase 3,
		// with its timer here in Logic (implementation plan, section 8.1).
		LoadLevel(m_levelIndex);
	}

	std::size_t Game::GetLevelIndex() const
	{
		return m_levelIndex;
	}

	std::uint64_t Game::GetStepCount() const
	{
		return m_stepCount;
	}

	const TileMap& Game::GetTileMap() const
	{
		return m_level->GetTileMap();
	}

	void Game::ReportPlayerJumped()
	{
		m_observerList.NotifyAll([](IGameObserver& observer) { observer.OnPlayerJumped(); });
	}

	void Game::ReportCeilingBump(TileCell cell)
	{
		const std::optional<int> blockId = m_level->GetTileMap().GetBlockAt(cell);
		if (!blockId)
		{
			return;
		}
		// shortcut: the block only reports the hit; breaking bricks and releasing contents come in Phase 3.
		if (const Entity* block = FindEntity(*blockId))
		{
			m_observerList.NotifyAll([block](IGameObserver& observer) { observer.OnBlockHit(*block); });
		}
	}

	void Game::ReportGoalReached()
	{
		CompleteLevel();
	}

	void Game::Step()
	{
		++m_stepCount;
		UpdateActivation();
		m_player->Update(PhysicsConfig::StepDuration, *this);
		for (const std::unique_ptr<Entity>& entity : m_entities)
		{
			if (entity->IsActive())
			{
				entity->Update(PhysicsConfig::StepDuration, *this);
			}
		}
		if (HasFallenIntoPit())
		{
			LoseLife();
		}
	}

	void Game::UpdateActivation()
	{
		const float playerCenterX = m_player->GetBody().GetCenterX();
		for (const std::unique_ptr<Entity>& entity : m_entities)
		{
			const float distance = std::abs(entity->GetBody().GetCenterX() - playerCenterX);
			entity->SetActive(distance <= PhysicsConfig::ActivationDistance);
		}
	}

	bool Game::HasFallenIntoPit() const
	{
		return m_player->GetBody().y > static_cast<float>(m_level->GetHeight()) + PhysicsConfig::PitDeathDepth;
	}

	void Game::LoadLevel(std::size_t levelIndex)
	{
		m_level = std::make_unique<Level>(m_levelLoader(m_levelPaths[levelIndex]));
		m_levelIndex = levelIndex;
		m_entities.clear();
		m_unsimulatedTime = 0.f;
		m_player = std::make_unique<Player>(m_nextEntityId++, m_level->GetPlayerSpawn(), m_playerForm);
		SpawnEntities();
	}

	void Game::SpawnEntities()
	{
		for (const EntitySpawn& spawn : m_level->GetEntitySpawns())
		{
			std::unique_ptr<Entity> entity = m_entityFactory.Create(m_nextEntityId, spawn);
			if (!entity)
			{
				continue;
			}
			++m_nextEntityId;
			if (spawn.type == EEntityType::BrickBlock || spawn.type == EEntityType::QuestionBlock)
			{
				m_level->GetTileMap().SetBlock(spawn.cell, entity->GetId());
			}
			m_entities.push_back(std::move(entity));
		}
	}

	void Game::SetStatus(EGameStatus newStatus)
	{
		if (m_status == newStatus)
		{
			return;
		}
		m_status = newStatus;
		m_observerList.NotifyAll([newStatus](IGameObserver& observer) { observer.OnStatusChanged(newStatus); });
	}

	const Entity* Game::FindEntity(int id) const
	{
		const auto found = std::ranges::find_if(
		    m_entities, [id](const std::unique_ptr<Entity>& entity) { return entity->GetId() == id; });
		return found == m_entities.end() ? nullptr : found->get();
	}
} // namespace valle
