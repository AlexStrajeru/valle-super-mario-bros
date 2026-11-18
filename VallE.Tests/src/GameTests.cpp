#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <stdexcept>

#include "Game.h"
#include "MockGameObserver.h"
#include "VallE/IGame.h"

namespace
{
	const std::vector<std::string> TwoLevels = {"1-1.txt", "1-2.txt"};
} // namespace

TEST(GameTest, ProducedGameStartsRunningWithInitialCounters)
{
	const std::unique_ptr<valle::IGame> game = valle::IGame::Produce({"1-1.txt"});

	EXPECT_EQ(game->GetStatus(), valle::EGameStatus::Running);
	EXPECT_EQ(game->GetScore(), 0);
	EXPECT_EQ(game->GetCoins(), 0);
	EXPECT_EQ(game->GetLives(), valle::Game::StartingLives);
}

TEST(GameTest, ProducedGameHasNoEntitiesYet)
{
	const std::unique_ptr<valle::IGame> game = valle::IGame::Produce({"1-1.txt"});

	EXPECT_TRUE(game->GetEntities().empty());
}

TEST(GameTest, ProduceRejectsAnEmptyLevelList)
{
	EXPECT_THROW(valle::IGame::Produce({}), std::invalid_argument);
}

TEST(GameTest, HasNextLevelIsFalseOnTheLastLevel)
{
	EXPECT_TRUE(valle::Game(TwoLevels).HasNextLevel());
	EXPECT_FALSE(valle::Game({"1-1.txt"}).HasNextLevel());
}

TEST(GameTest, StartNextLevelKeepsLivesAndMovesToTheNextLevel)
{
	valle::Game game(TwoLevels);
	game.LoseLife();
	game.CompleteLevel();

	game.StartNextLevel();

	EXPECT_EQ(game.GetLevelIndex(), 1u);
	EXPECT_EQ(game.GetStatus(), valle::EGameStatus::Running);
	EXPECT_EQ(game.GetLives(), valle::Game::StartingLives - 1);
}

TEST(GameTest, StartNextLevelDoesNothingWhileTheLevelIsRunning)
{
	valle::Game game(TwoLevels);

	game.StartNextLevel();

	EXPECT_EQ(game.GetLevelIndex(), 0u);
}

TEST(GameTest, StartNextLevelDoesNothingAfterTheLastLevel)
{
	valle::Game game({"1-1.txt"});
	game.CompleteLevel();

	game.StartNextLevel();

	EXPECT_EQ(game.GetLevelIndex(), 0u);
	EXPECT_EQ(game.GetStatus(), valle::EGameStatus::LevelCompleted);
}

TEST(GameTest, LosingTheLastLifeEndsTheGame)
{
	valle::Game game({"1-1.txt"});
	testing::NiceMock<MockGameObserver> observer;
	game.AddObserver(&observer);

	const testing::InSequence inOrder;
	EXPECT_CALL(observer, OnPlayerDied(2));
	EXPECT_CALL(observer, OnPlayerDied(1));
	EXPECT_CALL(observer, OnPlayerDied(0));
	EXPECT_CALL(observer, OnStatusChanged(valle::EGameStatus::GameOver));
	for (int life = 0; life < valle::Game::StartingLives; ++life)
	{
		game.LoseLife();
	}

	EXPECT_EQ(game.GetStatus(), valle::EGameStatus::GameOver);
	game.RemoveObserver(&observer);
}

TEST(GameTest, RestartBeginsANewRunFromTheFirstLevel)
{
	valle::Game game(TwoLevels);
	game.CompleteLevel();
	game.StartNextLevel();
	for (int life = 0; life < valle::Game::StartingLives; ++life)
	{
		game.LoseLife();
	}

	game.Restart();

	EXPECT_EQ(game.GetLevelIndex(), 0u);
	EXPECT_EQ(game.GetStatus(), valle::EGameStatus::Running);
	EXPECT_EQ(game.GetLives(), valle::Game::StartingLives);
	EXPECT_EQ(game.GetScore(), 0);
	EXPECT_EQ(game.GetCoins(), 0);
}

TEST(GameTest, StartNextLevelNotifiesRunning)
{
	valle::Game game(TwoLevels);
	game.CompleteLevel();
	testing::NiceMock<MockGameObserver> observer;
	game.AddObserver(&observer);

	EXPECT_CALL(observer, OnStatusChanged(valle::EGameStatus::Running)).Times(1);
	game.StartNextLevel();

	game.RemoveObserver(&observer);
}
