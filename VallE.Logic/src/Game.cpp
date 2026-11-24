#include "Game.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

#include "Block.h"
#include "PhysicsConfig.h"
#include "Points.h"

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

	void Game::KillPlayer()
	{
		if (m_status != EGameStatus::Running || m_player->GetAction() == EPlayerAction::Dead)
		{
			return;
		}
		m_player->Die();
		// The pause lives in Logic because it affects gameplay (implementation plan, section 8.1).
		m_deathTimer = PhysicsConfig::DeathPauseDuration;
		TakeLife();
	}

	void Game::LoseLife()
	{
		if (m_lives == 0)
		{
			return;
		}
		TakeLife();
		FinishDeath();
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
		Entity* entity = FindEntity(*blockId);
		if (entity == nullptr || entity->GetState() == EEntityState::Used)
		{
			return;
		}
		// The block layer of the tile map only ever refers to blocks.
		Block& block = static_cast<Block&>(*entity);
		m_observerList.NotifyAll([&block](IGameObserver& observer) { observer.OnBlockHit(block); });
		block.OnBumped(m_player->GetForm(), *this);
	}

	void Game::ReportGoalReached()
	{
		CompleteLevel();
	}

	void Game::ReportPointsAwarded(int points, float x, float y)
	{
		m_score += points;
		const int score = m_score;
		m_observerList.NotifyAll([points, x, y](IGameObserver& observer) { observer.OnPointsAwarded(points, x, y); });
		m_observerList.NotifyAll([score](IGameObserver& observer) { observer.OnScoreChanged(score); });
	}

	void Game::ReportCoinCollected(float x, float y)
	{
		++m_coins;
		const int coins = m_coins;
		m_observerList.NotifyAll([coins](IGameObserver& observer) { observer.OnCoinCollected(coins); });
		ReportPointsAwarded(Points::Coin, x, y);
	}

	void Game::ReportEnemyDefeated(EEntityType enemyType)
	{
		m_observerList.NotifyAll([enemyType](IGameObserver& observer) { observer.OnEnemyDefeated(enemyType); });
	}

	void Game::ReportPlayerFormChanged(EPlayerForm newForm)
	{
		m_playerForm = newForm;
		m_observerList.NotifyAll([newForm](IGameObserver& observer) { observer.OnPlayerFormChanged(newForm); });
	}

	void Game::ReportPlayerKilled()
	{
		KillPlayer();
	}

	void Game::SpawnEntity(EEntityType type, TileCell cell)
	{
		if (std::unique_ptr<Entity> entity = CreateEntity({type, cell, std::nullopt}))
		{
			m_spawnedEntities.push_back(std::move(entity));
		}
	}

	void Game::Step()
	{
		++m_stepCount;
		if (m_player->GetAction() == EPlayerAction::Dead)
		{
			// The world stands still during the death pause.
			m_deathTimer -= PhysicsConfig::StepDuration;
			if (m_deathTimer <= 0.f)
			{
				FinishDeath();
			}
			return;
		}

		UpdateActivation();
		const float previousPlayerBottom = m_player->GetBody().GetBottom();
		m_player->Update(PhysicsConfig::StepDuration, *this);
		for (const std::unique_ptr<Entity>& entity : m_entities)
		{
			if (entity->IsActive() && !entity->IsMarkedForRemoval())
			{
				entity->Update(PhysicsConfig::StepDuration, *this);
			}
		}
		ResolveEntityCollisions(previousPlayerBottom);
		if (HasFallenIntoPit(m_player->GetBody()))
		{
			KillPlayer();
		}
		FinishStep();
	}

	void Game::TakeLife()
	{
		--m_lives;
		// Power-ups are lost with the life.
		m_playerForm = EPlayerForm::Small;
		const int livesLeft = m_lives;
		m_observerList.NotifyAll([livesLeft](IGameObserver& observer) { observer.OnPlayerDied(livesLeft); });
	}

	void Game::FinishDeath()
	{
		if (m_lives == 0)
		{
			SetStatus(EGameStatus::GameOver);
			return;
		}
		LoadLevel(m_levelIndex);
	}

	void Game::ResolveEntityCollisions(float previousPlayerBottom)
	{
		// shortcut: only player-entity pairs; enemies pass through each other and a bumped block does not knock
		// out the enemy standing on it. Add entity-entity pairs together with Koopa shells.
		const PhysicsBody& playerBody = m_player->GetBody();
		for (const std::unique_ptr<Entity>& entity : m_entities)
		{
			if (m_player->GetAction() == EPlayerAction::Dead)
			{
				return;
			}
			const PhysicsBody& body = entity->GetBody();
			const bool overlaps = playerBody.x < body.GetRight() && body.x < playerBody.GetRight() &&
			                      playerBody.y < body.GetBottom() && body.y < playerBody.GetBottom();
			if (!overlaps || !entity->IsActive() || entity->IsMarkedForRemoval())
			{
				continue;
			}

			// A stomp: falling, with the feet above the entity's middle in the previous step (section 7.2).
			const bool isStomp = playerBody.velocityY > 0.f && previousPlayerBottom <= body.y + body.height / 2.f;
			const bool isPlayerOnTheLeft = playerBody.GetCenterX() < body.GetCenterX();
			const ECollisionSide entitySide =
			    isStomp ? ECollisionSide::Top : (isPlayerOnTheLeft ? ECollisionSide::Left : ECollisionSide::Right);
			const ECollisionSide playerSide =
			    isStomp ? ECollisionSide::Bottom : (isPlayerOnTheLeft ? ECollisionSide::Right : ECollisionSide::Left);
			m_player->OnCollision(*entity, playerSide, *this);
			entity->OnCollision(*m_player, entitySide, *this);
		}
	}

	void Game::FinishStep()
	{
		for (const std::unique_ptr<Entity>& entity : m_entities)
		{
			if (HasFallenIntoPit(entity->GetBody()))
			{
				entity->MarkForRemoval();
			}
			if (!entity->IsMarkedForRemoval())
			{
				continue;
			}
			if (entity->GetType() == EEntityType::BrickBlock || entity->GetType() == EEntityType::QuestionBlock)
			{
				m_level->GetTileMap().ClearBlock(static_cast<const Block&>(*entity).GetCell());
			}
			m_observerList.NotifyAll([&entity](IGameObserver& observer) { observer.OnEntityRemoved(*entity); });
		}
		std::erase_if(m_entities, [](const std::unique_ptr<Entity>& entity) { return entity->IsMarkedForRemoval(); });

		for (std::unique_ptr<Entity>& entity : m_spawnedEntities)
		{
			m_observerList.NotifyAll([&entity](IGameObserver& observer) { observer.OnEntitySpawned(*entity); });
			m_entities.push_back(std::move(entity));
		}
		m_spawnedEntities.clear();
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

	bool Game::HasFallenIntoPit(const PhysicsBody& body) const
	{
		return body.y > static_cast<float>(m_level->GetHeight()) + PhysicsConfig::PitDeathDepth;
	}

	void Game::LoadLevel(std::size_t levelIndex)
	{
		m_level = std::make_unique<Level>(m_levelLoader(m_levelPaths[levelIndex]));
		m_levelIndex = levelIndex;
		m_entities.clear();
		m_spawnedEntities.clear();
		m_unsimulatedTime = 0.f;
		m_deathTimer = 0.f;
		m_player = std::make_unique<Player>(m_nextEntityId++, m_level->GetPlayerSpawn(), m_playerForm);
		SpawnEntities();
	}

	void Game::SpawnEntities()
	{
		for (const EntitySpawn& spawn : m_level->GetEntitySpawns())
		{
			std::unique_ptr<Entity> entity = CreateEntity(spawn);
			if (!entity)
			{
				continue;
			}
			if (spawn.type == EEntityType::BrickBlock || spawn.type == EEntityType::QuestionBlock)
			{
				m_level->GetTileMap().SetBlock(spawn.cell, entity->GetId());
			}
			m_entities.push_back(std::move(entity));
		}
	}

	std::unique_ptr<Entity> Game::CreateEntity(const EntitySpawn& spawn)
	{
		std::unique_ptr<Entity> entity = m_entityFactory.Create(m_nextEntityId, spawn);
		if (entity)
		{
			++m_nextEntityId;
		}
		return entity;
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

	Entity* Game::FindEntity(int id) const
	{
		const auto found = std::ranges::find_if(
		    m_entities, [id](const std::unique_ptr<Entity>& entity) { return entity->GetId() == id; });
		return found == m_entities.end() ? nullptr : found->get();
	}
} // namespace valle
