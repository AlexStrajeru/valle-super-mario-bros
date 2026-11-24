#include "Game.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

#include "Block.h"
#include "Enemy.h"
#include "Fireball.h"
#include "PhysicsConfig.h"
#include "Points.h"

namespace valle
{
	namespace
	{
		const std::int64_t StepsPerSecond = std::lround(1.f / PhysicsConfig::StepDuration);

		bool Overlaps(const PhysicsBody& first, const PhysicsBody& second)
		{
			return first.x < second.GetRight() && second.x < first.GetRight() && first.y < second.GetBottom() &&
			       second.y < first.GetBottom();
		}

		bool IsBlock(const Entity& entity)
		{
			return entity.GetType() == EEntityType::BrickBlock || entity.GetType() == EEntityType::QuestionBlock;
		}

		// Whole seconds, rounded up, so the timer shows 1 until it really runs out.
		int ToWholeSeconds(std::int64_t steps)
		{
			return static_cast<int>((steps + StepsPerSecond - 1) / StepsPerSecond);
		}
	} // namespace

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

	int Game::GetRemainingTime() const
	{
		return ToWholeSeconds(m_timerSteps);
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
		if (m_status != EGameStatus::Running)
		{
			return;
		}
		const int timeBonus = GetRemainingTime() * Points::TimeBonusPerSecond;
		if (timeBonus > 0)
		{
			ReportPointsAwarded(timeBonus, m_player->GetX(), m_player->GetY());
		}
		SetStatus(EGameStatus::LevelCompleted);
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
		KnockOutEnemiesOn(cell);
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

	void Game::ReportEnemyStomped(EEntityType enemyType, float x, float y)
	{
		ReportEnemyDefeated(enemyType);
		ReportPointsAwarded(Points::StompedEnemy << std::min(m_stompChain, Points::MaxStompChainDoublings), x, y);
		++m_stompChain;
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

	void Game::SpawnFireball(float x, float y, EDirection direction)
	{
		const auto isFlyingFireball = [](const std::unique_ptr<Entity>& entity) {
			return entity->GetType() == EEntityType::Fireball && !entity->IsMarkedForRemoval();
		};
		const auto flying = std::ranges::count_if(m_entities, isFlyingFireball) +
		                    std::ranges::count_if(m_spawnedEntities, isFlyingFireball);
		if (flying < PhysicsConfig::MaxFireballs)
		{
			m_spawnedEntities.push_back(std::make_unique<Fireball>(m_nextEntityId++, x, y, direction));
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

		UpdateTimer();
		if (m_player->GetAction() == EPlayerAction::Dead)
		{
			return;
		}
		UpdateActivation();
		const float previousPlayerBottom = m_player->GetBody().GetBottom();
		m_player->Update(PhysicsConfig::StepDuration, *this);
		// Landing ends the stomp chain; a stomp bounce leaves the ground, so the chain grows while it lasts.
		if (m_player->IsGrounded())
		{
			m_stompChain = 0;
		}
		for (const std::unique_ptr<Entity>& entity : m_entities)
		{
			if (entity->IsActive() && !entity->IsMarkedForRemoval())
			{
				entity->Update(PhysicsConfig::StepDuration, *this);
			}
		}
		ResolvePlayerCollisions(previousPlayerBottom);
		ResolveEntityPairs();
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
			// The run ends with everything it earned, the failed level included (best score, game-over screen).
			SetStatus(EGameStatus::GameOver);
			return;
		}
		// The level is played again from its start, so what was earned in it is lost; earlier levels keep theirs.
		m_score = m_levelStartScore;
		m_coins = m_levelStartCoins;
		LoadLevel(m_levelIndex);
	}

	void Game::UpdateTimer()
	{
		const int secondsBefore = GetRemainingTime();
		m_timerSteps = std::max<std::int64_t>(0, m_timerSteps - 1);
		const int secondsLeft = GetRemainingTime();
		if (secondsLeft != secondsBefore)
		{
			m_observerList.NotifyAll([secondsLeft](IGameObserver& observer) { observer.OnTimeChanged(secondsLeft); });
		}
		if (m_timerSteps == 0)
		{
			KillPlayer();
		}
	}

	void Game::ResolvePlayerCollisions(float previousPlayerBottom)
	{
		const PhysicsBody& playerBody = m_player->GetBody();
		for (const std::unique_ptr<Entity>& entity : m_entities)
		{
			if (m_player->GetAction() == EPlayerAction::Dead)
			{
				return;
			}
			const PhysicsBody& body = entity->GetBody();
			if (!Overlaps(playerBody, body) || !entity->IsActive() || entity->IsMarkedForRemoval())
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

	void Game::ResolveEntityPairs()
	{
		std::vector<Entity*> movers;
		for (const std::unique_ptr<Entity>& entity : m_entities)
		{
			if (entity->IsActive() && !IsBlock(*entity))
			{
				movers.push_back(entity.get());
			}
		}
		for (std::size_t first = 0; first < movers.size(); ++first)
		{
			for (std::size_t second = first + 1; second < movers.size(); ++second)
			{
				Entity& left = *movers[first];
				Entity& right = *movers[second];
				if (left.IsMarkedForRemoval() || right.IsMarkedForRemoval() ||
				    !Overlaps(left.GetBody(), right.GetBody()))
				{
					continue;
				}
				const bool isFirstOnTheLeft = left.GetBody().GetCenterX() < right.GetBody().GetCenterX();
				left.OnCollision(right, isFirstOnTheLeft ? ECollisionSide::Right : ECollisionSide::Left, *this);
				right.OnCollision(left, isFirstOnTheLeft ? ECollisionSide::Left : ECollisionSide::Right, *this);
			}
		}
	}

	void Game::KnockOutEnemiesOn(TileCell cell)
	{
		// Standing on the block: the feet touch its top edge (a small tolerance for the float positions).
		constexpr float StandingTolerance = 0.05f;
		const float blockLeft = static_cast<float>(cell.column);
		const float blockTop = static_cast<float>(cell.row);
		for (const std::unique_ptr<Entity>& entity : m_entities)
		{
			auto* enemy = dynamic_cast<Enemy*>(entity.get());
			if (enemy == nullptr)
			{
				continue;
			}
			const PhysicsBody& body = enemy->GetBody();
			const bool isOnTop = std::abs(body.GetBottom() - blockTop) <= StandingTolerance &&
			                     body.x < blockLeft + 1.f && blockLeft < body.GetRight();
			if (isOnTop)
			{
				enemy->KnockOut(*this);
			}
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
			if (IsBlock(*entity))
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
		m_timerSteps = static_cast<std::int64_t>(m_level->GetInfo().timeLimit) * StepsPerSecond;
		m_levelStartScore = m_score;
		m_levelStartCoins = m_coins;
		m_player = std::make_unique<Player>(m_nextEntityId++, m_level->GetPlayerSpawn(), m_playerForm);
		SpawnEntities();
		m_stompChain = 0;
		m_observerList.NotifyAll([](IGameObserver& observer) { observer.OnLevelStarted(); });
		const int secondsLeft = GetRemainingTime();
		m_observerList.NotifyAll([secondsLeft](IGameObserver& observer) { observer.OnTimeChanged(secondsLeft); });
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
			if (IsBlock(*entity))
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
