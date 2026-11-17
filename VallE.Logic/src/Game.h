#pragma once

#include "ObserverList.h"
#include "VallE/IGame.h"

namespace valle
{
	// Skeleton: implements the public API so the UI and the tests can be built against it.
	// The fixed-step loop, the level, the player and the entities are added in Phase 2.
	class Game : public IGame
	{
	public:
		static constexpr int StartingLives = 3;

		void Update(float deltaTime) override;
		void PressAction(EInputAction action) override;
		void ReleaseAction(EInputAction action) override;
		void Restart() override;

		EGameStatus GetStatus() const override;
		int GetScore() const override;
		int GetCoins() const override;
		int GetLives() const override;
		const IPlayer& GetPlayer() const override;
		std::vector<const IEntity*> GetEntities() const override;
		const ILevel& GetLevel() const override;

		void AddObserver(IGameObserver* observer) override;
		void RemoveObserver(IGameObserver* observer) override;

	private:
		ObserverList m_observerList;
		EGameStatus m_status = EGameStatus::Running;
		int m_score = 0;
		int m_coins = 0;
		int m_lives = StartingLives;
	};
} // namespace valle
