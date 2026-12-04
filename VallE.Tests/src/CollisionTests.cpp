#include <gtest/gtest.h>

#include "CollisionSystem.h"
#include "PhysicsConfig.h"
#include "TestLevels.h"

namespace
{
	constexpr float Step = valle::PhysicsConfig::StepDuration;

	valle::PhysicsBody MakeBody(float x, float y, float velocityX, float velocityY)
	{
		valle::PhysicsBody body;
		body.x = x;
		body.y = y;
		body.width = 0.75f;
		body.height = 0.875f;
		body.velocityX = velocityX;
		body.velocityY = velocityY;
		return body;
	}

	using testlevels::MakeTiles;

	// Ground on rows 13 and 14; the player start and goal are required by the parser only.
	const std::vector<std::string> Floor = {"M" + std::string(38, '.') + "|", std::string(40, '#'),
	                                        std::string(40, '#')};
} // namespace

TEST(CollisionTest, AFallingBodyLandsOnTheGround)
{
	const valle::TileMap tiles = MakeTiles(Floor);
	valle::PhysicsBody body = MakeBody(5.f, 13.f - 0.875f - 0.01f, 0.f, 5.f);

	const valle::TileCollisionResult result = valle::CollisionSystem::MoveAndCollide(body, Step, tiles);

	EXPECT_TRUE(result.landed);
	EXPECT_TRUE(body.isGrounded);
	EXPECT_FLOAT_EQ(body.GetBottom(), 13.f);
	EXPECT_FLOAT_EQ(body.velocityY, 0.f);
}

TEST(CollisionTest, ABodyWithNothingBelowKeepsFalling)
{
	const valle::TileMap tiles = MakeTiles({"M.|"});
	valle::PhysicsBody body = MakeBody(5.f, 14.f, 0.f, 10.f);

	const valle::TileCollisionResult result = valle::CollisionSystem::MoveAndCollide(body, Step, tiles);

	EXPECT_FALSE(result.landed);
	EXPECT_FALSE(body.isGrounded);
	EXPECT_GT(body.y, 14.f);
}

TEST(CollisionTest, AWallStopsABodyMovingRight)
{
	// Hard block at column 8, row 13, standing on the ground of row 14.
	const valle::TileMap tiles = MakeTiles({"M.......H" + std::string(30, '.') + "|", std::string(40, '#')});
	valle::PhysicsBody body = MakeBody(8.f - 0.75f - 0.01f, 14.f - 0.875f, 6.f, 0.f);

	const valle::TileCollisionResult result = valle::CollisionSystem::MoveAndCollide(body, Step, tiles);

	EXPECT_TRUE(result.hitWall);
	EXPECT_FLOAT_EQ(body.GetRight(), 8.f);
	EXPECT_FLOAT_EQ(body.velocityX, 0.f);
}

TEST(CollisionTest, AWallStopsABodyMovingLeft)
{
	const valle::TileMap tiles = MakeTiles({"M..H" + std::string(35, '.') + "|", std::string(40, '#')});
	valle::PhysicsBody body = MakeBody(4.01f, 14.f - 0.875f, -6.f, 0.f);

	const valle::TileCollisionResult result = valle::CollisionSystem::MoveAndCollide(body, Step, tiles);

	EXPECT_TRUE(result.hitWall);
	EXPECT_FLOAT_EQ(body.x, 4.f);
}

TEST(CollisionTest, WalkingAlongTheFloorDoesNotSnagOnTileEdges)
{
	const valle::TileMap tiles = MakeTiles(Floor);
	valle::PhysicsBody body = MakeBody(2.f, 13.f - 0.875f, 6.f, 1.f);

	for (int step = 0; step < 240; ++step)
	{
		const valle::TileCollisionResult result = valle::CollisionSystem::MoveAndCollide(body, Step, tiles);
		ASSERT_FALSE(result.hitWall) << "step " << step;
		body.velocityY = 1.f;
	}
	EXPECT_NEAR(body.x, 2.f + 6.f * 2.f, 0.001f);
	EXPECT_TRUE(body.isGrounded);
}

TEST(CollisionTest, TheLevelEdgesAreWalls)
{
	const valle::TileMap tiles = MakeTiles(Floor);
	valle::PhysicsBody leftBody = MakeBody(0.02f, 5.f, -9.f, 0.f);
	valle::PhysicsBody rightBody = MakeBody(40.f - 0.76f, 5.f, 9.f, 0.f);

	valle::CollisionSystem::MoveAndCollide(leftBody, Step, tiles);
	valle::CollisionSystem::MoveAndCollide(rightBody, Step, tiles);

	EXPECT_FLOAT_EQ(leftBody.x, 0.f);
	EXPECT_FLOAT_EQ(leftBody.velocityX, 0.f);
	EXPECT_FLOAT_EQ(rightBody.GetRight(), 40.f);
	EXPECT_FLOAT_EQ(rightBody.velocityX, 0.f);
}

TEST(CollisionTest, ACeilingStopsARisingBodyAndReportsTheCell)
{
	// Ceiling block at column 5, row 9.
	const valle::TileMap tiles = MakeTiles({".....H", "", "", "", "M..|", std::string(40, '#')});
	valle::PhysicsBody body = MakeBody(5.1f, 10.01f, 0.f, -10.f);

	const valle::TileCollisionResult result = valle::CollisionSystem::MoveAndCollide(body, Step, tiles);

	EXPECT_TRUE(result.hitCeiling);
	EXPECT_FLOAT_EQ(body.y, 10.f);
	EXPECT_FLOAT_EQ(body.velocityY, 0.f);
	ASSERT_TRUE(result.bumpedCell.has_value());
	EXPECT_EQ(*result.bumpedCell, (valle::TileCell{5, 9}));
}

TEST(CollisionTest, OnlyTheBlockClosestToTheHeadIsBumped)
{
	// Two ceiling blocks side by side at columns 5 and 6; the body centre is at 6.3.
	const valle::TileMap tiles = MakeTiles({".....HH", "", "", "", "M..|", std::string(40, '#')});
	valle::PhysicsBody body = MakeBody(5.925f, 10.01f, 0.f, -10.f);

	const valle::TileCollisionResult result = valle::CollisionSystem::MoveAndCollide(body, Step, tiles);

	ASSERT_TRUE(result.bumpedCell.has_value());
	EXPECT_EQ(*result.bumpedCell, (valle::TileCell{6, 9}));
}

TEST(CollisionTest, ClippingACornerSlightlyNudgesTheBodyPastIt)
{
	// Block at column 5, row 9; the body overlaps it by 0.2 tiles on its right side.
	const valle::TileMap tiles = MakeTiles({".....H", "", "", "", "M..|", std::string(40, '#')});
	valle::PhysicsBody body = MakeBody(5.f - 0.75f + 0.2f, 10.01f, 0.f, -10.f);

	const valle::TileCollisionResult result = valle::CollisionSystem::MoveAndCollide(body, Step, tiles);

	EXPECT_FALSE(result.hitCeiling);
	EXPECT_NEAR(body.GetRight(), 5.f, 1e-5f);
	EXPECT_LT(body.velocityY, 0.f);
}

TEST(CollisionTest, ClippingACornerByMoreThanTheLimitStopsTheJump)
{
	const valle::TileMap tiles = MakeTiles({".....H", "", "", "", "M..|", std::string(40, '#')});
	valle::PhysicsBody body = MakeBody(5.f - 0.75f + 0.3f, 10.01f, 0.f, -10.f);

	const valle::TileCollisionResult result = valle::CollisionSystem::MoveAndCollide(body, Step, tiles);

	EXPECT_TRUE(result.hitCeiling);
	EXPECT_FLOAT_EQ(body.y, 10.f);
}

TEST(CollisionTest, TouchingTheFlagpoleIsReported)
{
	const valle::TileMap tiles = MakeTiles({"M......|", std::string(40, '#')});
	valle::PhysicsBody body = MakeBody(7.f - 0.75f - 0.01f, 14.f - 0.875f, 6.f, 0.f);

	const valle::TileCollisionResult result = valle::CollisionSystem::MoveAndCollide(body, Step, tiles);

	EXPECT_TRUE(result.touchedFlagPole);
	EXPECT_TRUE(result.hitWall);
}

TEST(CollisionTest, ResizingABodyKeepsItsFeetWhereTheyWere)
{
	const valle::PhysicsBody small = MakeBody(3.f, 12.f, 1.f, -2.f);

	const valle::PhysicsBody big = small.WithHeight(1.75f);

	EXPECT_FLOAT_EQ(big.height, 1.75f);
	EXPECT_FLOAT_EQ(big.GetBottom(), small.GetBottom());
	EXPECT_FLOAT_EQ(big.x, small.x);
	EXPECT_FLOAT_EQ(big.velocityX, small.velocityX);
	EXPECT_FLOAT_EQ(big.velocityY, small.velocityY);
}
