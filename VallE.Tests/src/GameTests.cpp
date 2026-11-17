#include <gtest/gtest.h>

#include "Game.h"
#include "VallE/IGame.h"

TEST(GameTest, ProducedGameStartsRunningWithInitialCounters)
{
	const std::unique_ptr<valle::IGame> game = valle::IGame::Produce("level.txt");

	EXPECT_EQ(game->GetStatus(), valle::EGameStatus::Running);
	EXPECT_EQ(game->GetScore(), 0);
	EXPECT_EQ(game->GetCoins(), 0);
	EXPECT_EQ(game->GetLives(), valle::Game::StartingLives);
}

TEST(GameTest, ProducedGameHasNoEntitiesYet)
{
	const std::unique_ptr<valle::IGame> game = valle::IGame::Produce("level.txt");

	EXPECT_TRUE(game->GetEntities().empty());
}
