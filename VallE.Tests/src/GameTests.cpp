#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <stdexcept>

#include "Game.h"
#include "LevelParser.h"
#include "MockGameObserver.h"
#include "PhysicsConfig.h"
#include "TestLevels.h"
#include "VallE/IGame.h"

namespace
{
	using valle::EGameStatus;
	using valle::EInputAction;

	const std::vector<std::string> TwoLevels = {"1-1.txt", "1-2.txt"};

	valle::Game MakeFlatGame(const std::vector<std::string>& levelPaths = {"1-1.txt"})
	{
		return valle::Game(levelPaths, testlevels::LoaderFor(testlevels::FlatGround()));
	}

	// Runs the game for the given time in frames of a 60 Hz monitor.
	void RunFor(valle::Game& game, float seconds)
	{
		const int frames = static_cast<int>(seconds * 60.f + 0.5f);
		for (int frame = 0; frame < frames; ++frame)
		{
			game.Update(1.f / 60.f);
		}
	}

	float GetFeetY(const valle::IGame& game)
	{
		return game.GetPlayer().AsEntity().GetY() + game.GetPlayer().AsEntity().GetHeight();
	}
} // namespace

TEST(GameTest, ProducedGameLoadsTheShippedFirstLevel)
{
	const std::string firstLevel = (testlevels::FindShippedLevelsDirectory() / "1-1.txt").string();
	const std::unique_ptr<valle::IGame> game = valle::IGame::Produce({firstLevel});

	EXPECT_EQ(game->GetStatus(), EGameStatus::Running);
	EXPECT_EQ(game->GetScore(), 0);
	EXPECT_EQ(game->GetCoins(), 0);
	EXPECT_EQ(game->GetLives(), valle::Game::StartingLives);
	EXPECT_GE(game->GetLevel().GetWidth(), valle::LevelParser::MinimumLevelWidth);
	EXPECT_EQ(game->GetPlayer().GetForm(), valle::EPlayerForm::Small);
}

TEST(GameTest, ProduceRejectsAnEmptyLevelList)
{
	EXPECT_THROW(valle::IGame::Produce({}), std::invalid_argument);
}

TEST(GameTest, ProduceReportsALevelFileThatCannotBeRead)
{
	EXPECT_THROW(valle::IGame::Produce({"no-such-level.txt"}), valle::LevelFormatError);
}

TEST(GameTest, ThePlayerStartsOnTheLevelSpawn)
{
	const valle::Game game = MakeFlatGame();

	EXPECT_FLOAT_EQ(game.GetPlayer().AsEntity().GetX() + game.GetPlayer().AsEntity().GetWidth() / 2.f, 2.5f);
	EXPECT_FLOAT_EQ(GetFeetY(game), 13.f);
}

TEST(GameTest, EntitiesListTheBlocksAndThePlayerLast)
{
	const valle::Game game(
	    {"1-1.txt"}, testlevels::LoaderFor({"B?", "", "", "..M...G.|", std::string(40, '#'), std::string(40, '#')}));

	const std::vector<const valle::IEntity*> entities = game.GetEntities();

	// The Goomba spawn is parsed but not created until enemies exist (Phase 3).
	ASSERT_EQ(entities.size(), 3u);
	EXPECT_EQ(entities[0]->GetType(), valle::EEntityType::BrickBlock);
	EXPECT_EQ(entities[1]->GetType(), valle::EEntityType::QuestionBlock);
	EXPECT_EQ(entities[2]->GetType(), valle::EEntityType::Player);
	EXPECT_NE(entities[0]->GetId(), entities[1]->GetId());
	EXPECT_NE(entities[1]->GetId(), entities[2]->GetId());
}

TEST(GameTest, UpdateRunsWholeFixedStepsAndKeepsTheRemainder)
{
	valle::Game game = MakeFlatGame();

	game.Update(0.02f);
	EXPECT_EQ(game.GetStepCount(), 2u);

	game.Update(0.004f);
	EXPECT_EQ(game.GetStepCount(), 2u);

	game.Update(0.002f);
	EXPECT_EQ(game.GetStepCount(), 3u);
}

TEST(GameTest, ALongFrameIsClampedSoItDoesNotCauseABurstOfSteps)
{
	valle::Game longFrame = MakeFlatGame();
	valle::Game maximumFrame = MakeFlatGame();

	longFrame.Update(2.f);
	maximumFrame.Update(valle::PhysicsConfig::MaxFrameDuration);

	EXPECT_EQ(longFrame.GetStepCount(), maximumFrame.GetStepCount());
	EXPECT_LE(longFrame.GetStepCount(), 12u);
}

TEST(GameTest, TheSameTimeGivesTheSameResultAtAnyFrameRate)
{
	valle::Game at60Hz = MakeFlatGame();
	valle::Game at144Hz = MakeFlatGame();
	at60Hz.PressAction(EInputAction::MoveRight);
	at144Hz.PressAction(EInputAction::MoveRight);

	for (int frame = 0; frame < 60; ++frame)
	{
		at60Hz.Update(1.f / 60.f);
	}
	for (int frame = 0; frame < 144; ++frame)
	{
		at144Hz.Update(1.f / 144.f);
	}

	EXPECT_NEAR(static_cast<float>(at60Hz.GetStepCount()), static_cast<float>(at144Hz.GetStepCount()), 1.f);
	EXPECT_NEAR(at60Hz.GetPlayer().AsEntity().GetX(), at144Hz.GetPlayer().AsEntity().GetX(), 0.06f);
}

TEST(GameTest, PausePressTogglesBetweenRunningAndPaused)
{
	valle::Game game = MakeFlatGame();
	testing::NiceMock<MockGameObserver> observer;
	game.AddObserver(&observer);

	const testing::InSequence inOrder;
	EXPECT_CALL(observer, OnStatusChanged(EGameStatus::Paused));
	EXPECT_CALL(observer, OnStatusChanged(EGameStatus::Running));

	game.PressAction(EInputAction::Pause);
	EXPECT_EQ(game.GetStatus(), EGameStatus::Paused);
	game.PressAction(EInputAction::Pause);
	EXPECT_EQ(game.GetStatus(), EGameStatus::Running);

	game.RemoveObserver(&observer);
}

TEST(GameTest, APausedGameDoesNotMove)
{
	valle::Game game = MakeFlatGame();
	game.PressAction(EInputAction::MoveRight);
	game.PressAction(EInputAction::Pause);
	const float pausedX = game.GetPlayer().AsEntity().GetX();

	RunFor(game, 1.f);

	EXPECT_EQ(game.GetStepCount(), 0u);
	EXPECT_FLOAT_EQ(game.GetPlayer().AsEntity().GetX(), pausedX);
}

TEST(GameTest, MovementPressedWhilePausedIsIgnored)
{
	valle::Game game = MakeFlatGame();
	game.PressAction(EInputAction::Pause);
	game.PressAction(EInputAction::MoveRight);
	game.PressAction(EInputAction::Pause);
	const float startX = game.GetPlayer().AsEntity().GetX();

	RunFor(game, 0.5f);

	EXPECT_FLOAT_EQ(game.GetPlayer().AsEntity().GetX(), startX);
}

TEST(GameTest, PressingMoveRightMovesThePlayerRight)
{
	valle::Game game = MakeFlatGame();
	const float startX = game.GetPlayer().AsEntity().GetX();

	game.PressAction(EInputAction::MoveRight);
	RunFor(game, 0.5f);

	EXPECT_GT(game.GetPlayer().AsEntity().GetX(), startX + 1.f);
	EXPECT_EQ(game.GetPlayer().AsEntity().GetFacing(), valle::EDirection::Right);
	EXPECT_EQ(game.GetPlayer().GetAction(), valle::EPlayerAction::Walking);
}

TEST(GameTest, AJumpNotifiesTheObservers)
{
	valle::Game game = MakeFlatGame();
	RunFor(game, 0.1f);
	testing::NiceMock<MockGameObserver> observer;
	game.AddObserver(&observer);

	EXPECT_CALL(observer, OnPlayerJumped()).Times(1);
	game.PressAction(EInputAction::Jump);
	RunFor(game, 0.1f);

	EXPECT_FALSE(game.GetPlayer().IsGrounded());
	game.RemoveObserver(&observer);
}

TEST(GameTest, HittingABlockFromBelowNotifiesTheObservers)
{
	// A brick on row 9, above the player start on row 12.
	valle::Game game({"1-1.txt"},
	                 testlevels::LoaderFor({"..B", "", "", "..M...|", std::string(40, '#'), std::string(40, '#')}));
	RunFor(game, 0.1f);
	testing::NiceMock<MockGameObserver> observer;
	game.AddObserver(&observer);

	EXPECT_CALL(observer, OnBlockHit(testing::Property(&valle::IEntity::GetType, valle::EEntityType::BrickBlock)))
	    .Times(1);
	game.PressAction(EInputAction::Jump);
	RunFor(game, 0.5f);

	game.RemoveObserver(&observer);
}

TEST(GameTest, BlocksAreSolidForThePlayer)
{
	// The player starts on top of a question block standing alone in the air.
	valle::Game game({"1-1.txt"}, testlevels::LoaderFor({"..M", "..?", "", "", "", "......|", std::string(40, '#')}));

	RunFor(game, 0.5f);

	EXPECT_TRUE(game.GetPlayer().IsGrounded());
	EXPECT_FLOAT_EQ(GetFeetY(game), 9.f);
}

TEST(GameTest, TouchingTheFlagpoleCompletesTheLevel)
{
	valle::Game game({"1-1.txt"}, testlevels::LoaderFor({"..M...|", std::string(40, '#'), std::string(40, '#')}));
	testing::NiceMock<MockGameObserver> observer;
	game.AddObserver(&observer);

	EXPECT_CALL(observer, OnStatusChanged(EGameStatus::LevelCompleted)).Times(1);
	game.PressAction(EInputAction::MoveRight);
	RunFor(game, 2.f);

	EXPECT_EQ(game.GetStatus(), EGameStatus::LevelCompleted);
	game.RemoveObserver(&observer);
}

TEST(GameTest, FallingIntoAPitCostsALifeAndRestartsTheLevel)
{
	// The player starts above a pit: no ground under columns 0 to 9.
	const std::string groundAfterPit = std::string(10, '.') + std::string(30, '#');
	valle::Game game({"1-1.txt"}, testlevels::LoaderFor({"..M.........|", groundAfterPit, groundAfterPit}));
	testing::NiceMock<MockGameObserver> observer;
	game.AddObserver(&observer);

	EXPECT_CALL(observer, OnPlayerDied(valle::Game::StartingLives - 1)).Times(1);
	RunFor(game, 0.6f);

	EXPECT_EQ(game.GetLives(), valle::Game::StartingLives - 1);
	EXPECT_EQ(game.GetStatus(), EGameStatus::Running);
	EXPECT_LT(game.GetPlayer().AsEntity().GetY(), 15.f);
	game.RemoveObserver(&observer);
}

TEST(GameTest, HasNextLevelIsFalseOnTheLastLevel)
{
	EXPECT_TRUE(MakeFlatGame(TwoLevels).HasNextLevel());
	EXPECT_FALSE(MakeFlatGame().HasNextLevel());
}

TEST(GameTest, StartNextLevelKeepsLivesAndMovesToTheNextLevel)
{
	valle::Game game = MakeFlatGame(TwoLevels);
	game.LoseLife();
	game.CompleteLevel();

	game.StartNextLevel();

	EXPECT_EQ(game.GetLevelIndex(), 1u);
	EXPECT_EQ(game.GetStatus(), EGameStatus::Running);
	EXPECT_EQ(game.GetLives(), valle::Game::StartingLives - 1);
}

TEST(GameTest, StartNextLevelDoesNothingWhileTheLevelIsRunning)
{
	valle::Game game = MakeFlatGame(TwoLevels);

	game.StartNextLevel();

	EXPECT_EQ(game.GetLevelIndex(), 0u);
}

TEST(GameTest, StartNextLevelDoesNothingAfterTheLastLevel)
{
	valle::Game game = MakeFlatGame();
	game.CompleteLevel();

	game.StartNextLevel();

	EXPECT_EQ(game.GetLevelIndex(), 0u);
	EXPECT_EQ(game.GetStatus(), EGameStatus::LevelCompleted);
}

TEST(GameTest, LosingTheLastLifeEndsTheGame)
{
	valle::Game game = MakeFlatGame();
	testing::NiceMock<MockGameObserver> observer;
	game.AddObserver(&observer);

	const testing::InSequence inOrder;
	EXPECT_CALL(observer, OnPlayerDied(2));
	EXPECT_CALL(observer, OnPlayerDied(1));
	EXPECT_CALL(observer, OnPlayerDied(0));
	EXPECT_CALL(observer, OnStatusChanged(EGameStatus::GameOver));
	for (int life = 0; life < valle::Game::StartingLives; ++life)
	{
		game.LoseLife();
	}

	EXPECT_EQ(game.GetStatus(), EGameStatus::GameOver);
	game.RemoveObserver(&observer);
}

TEST(GameTest, RestartBeginsANewRunFromTheFirstLevel)
{
	valle::Game game = MakeFlatGame(TwoLevels);
	game.CompleteLevel();
	game.StartNextLevel();
	for (int life = 0; life < valle::Game::StartingLives; ++life)
	{
		game.LoseLife();
	}

	game.Restart();

	EXPECT_EQ(game.GetLevelIndex(), 0u);
	EXPECT_EQ(game.GetStatus(), EGameStatus::Running);
	EXPECT_EQ(game.GetLives(), valle::Game::StartingLives);
	EXPECT_EQ(game.GetScore(), 0);
	EXPECT_EQ(game.GetCoins(), 0);
	EXPECT_EQ(game.GetPlayer().GetForm(), valle::EPlayerForm::Small);
}

TEST(GameTest, StartNextLevelNotifiesRunning)
{
	valle::Game game = MakeFlatGame(TwoLevels);
	game.CompleteLevel();
	testing::NiceMock<MockGameObserver> observer;
	game.AddObserver(&observer);

	EXPECT_CALL(observer, OnStatusChanged(EGameStatus::Running)).Times(1);
	game.StartNextLevel();

	game.RemoveObserver(&observer);
}
