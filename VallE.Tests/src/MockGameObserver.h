#pragma once

#include <gmock/gmock.h>

#include "VallE/IGameObserver.h"

class MockGameObserver : public valle::IGameObserver
{
public:
	MOCK_METHOD(void, OnEntitySpawned, (const valle::IEntity& entity), (override));
	MOCK_METHOD(void, OnEntityRemoved, (const valle::IEntity& entity), (override));
	MOCK_METHOD(void, OnPlayerJumped, (), (override));
	MOCK_METHOD(void, OnPlayerFormChanged, (valle::EPlayerForm newForm), (override));
	MOCK_METHOD(void, OnCoinCollected, (int totalCoins), (override));
	MOCK_METHOD(void, OnScoreChanged, (int newScore), (override));
	MOCK_METHOD(void, OnPointsAwarded, (int points, float x, float y), (override));
	MOCK_METHOD(void, OnEnemyDefeated, (valle::EEntityType enemyType), (override));
	MOCK_METHOD(void, OnBlockHit, (const valle::IEntity& block), (override));
	MOCK_METHOD(void, OnPlayerDied, (int livesLeft), (override));
	MOCK_METHOD(void, OnStatusChanged, (valle::EGameStatus newStatus), (override));
	MOCK_METHOD(void, OnTimeChanged, (int secondsLeft), (override));
	MOCK_METHOD(void, OnLevelStarted, (), (override));
};
