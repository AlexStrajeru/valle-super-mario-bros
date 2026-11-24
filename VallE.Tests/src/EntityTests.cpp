// Entity rules on their own (implementation plan, section 13): stomp vs side hit, damage and invincibility,
// pickups and block contents. Each entity reports to a FakeGameContext instead of a whole Game.

#include <gtest/gtest.h>

#include <cmath>
#include <string>
#include <vector>

#include "Block.h"
#include "Coin.h"
#include "FakeGameContext.h"
#include "Goomba.h"
#include "Mushroom.h"
#include "PhysicsConfig.h"
#include "Player.h"
#include "Points.h"
#include "TestLevels.h"

namespace
{
	using valle::ECollisionSide;
	using valle::EEntityState;
	using valle::EEntityType;
	using valle::EPlayerForm;
	using valle::PhysicsConfig;

	constexpr float Step = PhysicsConfig::StepDuration;

	class EntityTest : public testing::Test
	{
	protected:
		// A hard block on column 0 of row 12, flat ground on rows 13 and 14.
		EntityTest()
		    : context(testlevels::MakeLevel({"H.M.......|", std::string(40, '#'), std::string(40, '#')}).GetTileMap())
		{
		}

		void StepFor(valle::Entity& entity, float seconds)
		{
			const long steps = std::lround(seconds / Step);
			for (long step = 0; step < steps; ++step)
			{
				entity.Update(Step, context);
			}
		}

		FakeGameContext context;
		valle::Player smallPlayer{1, {2, 12}, EPlayerForm::Small};
		valle::Player bigPlayer{2, {2, 12}, EPlayerForm::Big};
		valle::Goomba goomba{3, {3, 12}};
	};
} // namespace

TEST_F(EntityTest, AGoombaWalksLeftAndTurnsAroundAtAWall)
{
	EXPECT_EQ(goomba.GetFacing(), valle::EDirection::Left);

	// From column 3 to the hard block on column 0 takes about one second at the enemy walk speed.
	StepFor(goomba, 1.5f);

	EXPECT_EQ(goomba.GetFacing(), valle::EDirection::Right);
	EXPECT_FLOAT_EQ(goomba.GetBody().velocityX, PhysicsConfig::EnemyWalkSpeed);
	EXPECT_TRUE(goomba.GetBody().isGrounded);
}

TEST_F(EntityTest, AStompFlattensAGoombaAndRemovesItShortlyAfter)
{
	goomba.OnCollision(smallPlayer, ECollisionSide::Top, context);

	EXPECT_EQ(goomba.GetState(), EEntityState::Stomped);
	EXPECT_EQ(context.defeatedEnemies, std::vector<EEntityType>{EEntityType::Goomba});
	EXPECT_EQ(context.score, valle::Points::StompedEnemy);
	EXPECT_FALSE(goomba.IsMarkedForRemoval());

	StepFor(goomba, PhysicsConfig::StompedEnemyDuration + Step);

	EXPECT_TRUE(goomba.IsMarkedForRemoval());
}

TEST_F(EntityTest, ASideContactDoesNotDefeatAGoomba)
{
	goomba.OnCollision(smallPlayer, ECollisionSide::Left, context);

	EXPECT_EQ(goomba.GetState(), EEntityState::Normal);
	EXPECT_TRUE(context.defeatedEnemies.empty());
}

TEST_F(EntityTest, StompingBouncesThePlayerHigherWithJumpHeld)
{
	smallPlayer.OnCollision(goomba, ECollisionSide::Bottom, context);
	EXPECT_FLOAT_EQ(smallPlayer.GetBody().velocityY, -PhysicsConfig::StompBounceSpeed);

	bigPlayer.SetActionHeld(valle::EInputAction::Jump, true);
	bigPlayer.OnCollision(goomba, ECollisionSide::Bottom, context);
	EXPECT_FLOAT_EQ(bigPlayer.GetBody().velocityY, -PhysicsConfig::StompBounceSpeedJumpHeld);

	EXPECT_FALSE(context.isPlayerKilled);
	EXPECT_TRUE(context.formChanges.empty());
}

TEST_F(EntityTest, ASideHitKillsASmallPlayer)
{
	smallPlayer.OnCollision(goomba, ECollisionSide::Right, context);

	EXPECT_TRUE(context.isPlayerKilled);
}

TEST_F(EntityTest, ASideHitShrinksABigPlayerAndMakesItInvincible)
{
	const float bottom = bigPlayer.GetBody().GetBottom();

	bigPlayer.OnCollision(goomba, ECollisionSide::Right, context);

	EXPECT_EQ(bigPlayer.GetForm(), EPlayerForm::Small);
	EXPECT_FLOAT_EQ(bigPlayer.AsEntity().GetHeight(), PhysicsConfig::SmallPlayerHeight);
	EXPECT_FLOAT_EQ(bigPlayer.GetBody().GetBottom(), bottom);
	EXPECT_TRUE(bigPlayer.IsInvincible());
	EXPECT_EQ(context.formChanges, std::vector<EPlayerForm>{EPlayerForm::Small});

	// A second hit during the invincibility window is ignored.
	bigPlayer.OnCollision(goomba, ECollisionSide::Left, context);
	EXPECT_FALSE(context.isPlayerKilled);
}

TEST_F(EntityTest, InvincibilityWearsOffAfterItsDuration)
{
	bigPlayer.TakeDamage(context);

	StepFor(bigPlayer, PhysicsConfig::InvincibilityDuration - 0.1f);
	EXPECT_TRUE(bigPlayer.IsInvincible());

	StepFor(bigPlayer, 0.2f);
	EXPECT_FALSE(bigPlayer.IsInvincible());

	bigPlayer.TakeDamage(context);
	EXPECT_TRUE(context.isPlayerKilled);
}

TEST_F(EntityTest, AStompedGoombaNoLongerHurts)
{
	goomba.OnCollision(smallPlayer, ECollisionSide::Top, context);

	smallPlayer.OnCollision(goomba, ECollisionSide::Right, context);

	EXPECT_FALSE(context.isPlayerKilled);
}

TEST_F(EntityTest, AMushroomMakesASmallPlayerBigAndIsCollected)
{
	valle::Mushroom mushroom(4, {3, 12});
	const float bottom = smallPlayer.GetBody().GetBottom();

	smallPlayer.OnCollision(mushroom, ECollisionSide::Right, context);
	mushroom.OnCollision(smallPlayer, ECollisionSide::Left, context);

	EXPECT_EQ(smallPlayer.GetForm(), EPlayerForm::Big);
	EXPECT_FLOAT_EQ(smallPlayer.AsEntity().GetHeight(), PhysicsConfig::BigPlayerHeight);
	EXPECT_FLOAT_EQ(smallPlayer.GetBody().GetBottom(), bottom);
	EXPECT_EQ(context.formChanges, std::vector<EPlayerForm>{EPlayerForm::Big});
	EXPECT_EQ(context.score, valle::Points::PowerUp);
	EXPECT_TRUE(mushroom.IsMarkedForRemoval());
}

TEST_F(EntityTest, AMushroomWalksRight)
{
	valle::Mushroom mushroom(4, {3, 12});
	const float startX = mushroom.GetX();

	StepFor(mushroom, 0.5f);

	EXPECT_GT(mushroom.GetX(), startX + 1.f);
	EXPECT_EQ(mushroom.GetFacing(), valle::EDirection::Right);
}

TEST_F(EntityTest, TouchingACoinCollectsIt)
{
	valle::Coin coin(4, {3, 12});

	coin.OnCollision(smallPlayer, ECollisionSide::Left, context);

	EXPECT_EQ(context.coins, 1);
	EXPECT_TRUE(coin.IsMarkedForRemoval());
}

TEST_F(EntityTest, AQuestionBlockGivesItsCoinOnceThenIsUsed)
{
	valle::Block block(4, EEntityType::QuestionBlock, {3, 9}, EEntityType::Coin);

	block.OnBumped(EPlayerForm::Small, context);
	block.OnBumped(EPlayerForm::Small, context);

	EXPECT_EQ(context.coins, 1);
	EXPECT_EQ(block.GetState(), EEntityState::Used);
	EXPECT_FALSE(block.IsMarkedForRemoval());
}

TEST_F(EntityTest, AQuestionBlockReleasesAMushroomOnTopOfItself)
{
	valle::Block block(4, EEntityType::QuestionBlock, {3, 9}, EEntityType::Mushroom);

	block.OnBumped(EPlayerForm::Small, context);

	ASSERT_EQ(context.spawns.size(), 1u);
	EXPECT_EQ(context.spawns[0].first, EEntityType::Mushroom);
	EXPECT_EQ(context.spawns[0].second, (valle::TileCell{3, 8}));
	EXPECT_EQ(context.coins, 0);
}

TEST_F(EntityTest, ASmallPlayerOnlyBumpsABrick)
{
	valle::Block brick(4, EEntityType::BrickBlock, {3, 9}, std::nullopt);

	brick.OnBumped(EPlayerForm::Small, context);

	EXPECT_FALSE(brick.IsMarkedForRemoval());
	EXPECT_EQ(brick.GetState(), EEntityState::Normal);
	EXPECT_EQ(context.score, 0);
}

TEST_F(EntityTest, ABigPlayerBreaksABrick)
{
	valle::Block brick(4, EEntityType::BrickBlock, {3, 9}, std::nullopt);

	brick.OnBumped(EPlayerForm::Big, context);

	EXPECT_TRUE(brick.IsMarkedForRemoval());
	EXPECT_EQ(context.score, valle::Points::BrokenBrick);
}
