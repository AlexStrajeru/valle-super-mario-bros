#include <gtest/gtest.h>

#include <stdexcept>

#include "TileMap.h"

TEST(TileMapTest, StartsEmpty)
{
	const valle::TileMap map(3, 2);

	EXPECT_EQ(map.GetTile({2, 1}), valle::ETileType::Empty);
	EXPECT_FALSE(map.IsSolid({2, 1}));
}

TEST(TileMapTest, RejectsAnEmptySize)
{
	EXPECT_THROW(valle::TileMap(0, 15), std::invalid_argument);
	EXPECT_THROW(valle::TileMap(40, -1), std::invalid_argument);
}

TEST(TileMapTest, EveryTileExceptEmptyIsSolid)
{
	valle::TileMap map(5, 1);
	map.SetTile({0, 0}, valle::ETileType::Ground);
	map.SetTile({1, 0}, valle::ETileType::HardBlock);
	map.SetTile({2, 0}, valle::ETileType::Pipe);
	map.SetTile({3, 0}, valle::ETileType::FlagPole);

	for (int column = 0; column < 4; ++column)
	{
		EXPECT_TRUE(map.IsSolid({column, 0})) << "column " << column;
	}
	EXPECT_FALSE(map.IsSolid({4, 0}));
}

TEST(TileMapTest, CellsOutsideAreEmptyAndIgnored)
{
	valle::TileMap map(2, 2);
	map.SetTile({5, 5}, valle::ETileType::Ground);
	map.SetBlock({-1, 0}, 7);

	EXPECT_EQ(map.GetTile({5, 5}), valle::ETileType::Empty);
	EXPECT_FALSE(map.IsSolid({-1, 0}));
	EXPECT_FALSE(map.GetBlockAt({-1, 0}).has_value());
}

TEST(TileMapTest, ABlockIsSolidUntilCleared)
{
	valle::TileMap map(4, 4);
	map.SetBlock({1, 2}, 42);

	EXPECT_EQ(map.GetBlockAt({1, 2}), 42);
	EXPECT_TRUE(map.IsSolid({1, 2}));
	EXPECT_EQ(map.GetTile({1, 2}), valle::ETileType::Empty);

	map.ClearBlock({1, 2});

	EXPECT_FALSE(map.IsSolid({1, 2}));
}
