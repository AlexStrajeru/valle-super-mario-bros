#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "ObserverList.h"
#include "VallE/IGame.h"

namespace valle
{
	// Skeleton: implements the public API so the UI and the tests can be built against it.
	// The fixed-step loop, the level, the player and the entities are added in Phase 2.
	// Run-wide state (score, coins, lives, player form) lives here; per-level state lives in Level.
	class Game : public IGame
	{
	public:
		static constexpr int StartingLives = 3;

		explicit Game(std::vector<std::string> levelPaths);

		void Update(float deltaTime) override;
		void PressAction(EInputAction action) override;
		void ReleaseAction(EInputAction action) override;
		void Restart() override;
		void StartNextLevel() override;

		EGameStatus GetStatus() const override;
		int GetScore() const override;
		int GetCoins() const override;
		int GetLives() const override;
		bool HasNextLevel() const override;
		const IPlayer& GetPlayer() const override;
		std::vector<const IEntity*> GetEntities() const override;
		const ILevel& GetLevel() const override;

		void AddObserver(IGameObserver* observer) override;
		void RemoveObserver(IGameObserver* observer) override;

		// Rule hooks for the flagpole and the damage rules (Phase 2); not part of the public API.
		void CompleteLevel();
		// Ends the game when the last life is lost.
		void LoseLife();
		// Zero-based position in the level list.
		std::size_t GetLevelIndex() const;

	private:
		void LoadLevel(std::size_t levelIndex);
		void SetStatus(EGameStatus newStatus);

		ObserverList m_observerList;
		std::vector<std::string> m_levelPaths;
		std::size_t m_levelIndex = 0;
		EGameStatus m_status = EGameStatus::Running;
		int m_score = 0;
		int m_coins = 0;
		int m_lives = StartingLives;
	};
} // namespace valle
