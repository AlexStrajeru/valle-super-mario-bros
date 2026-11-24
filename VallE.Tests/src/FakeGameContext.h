#pragma once

#include <utility>
#include <vector>

#include "IGameContext.h"
#include "TileMap.h"

// Records what an entity reports, so entity behaviour can be tested without a whole Game.
class FakeGameContext : public valle::IGameContext
{
public:
	explicit FakeGameContext(valle::TileMap map) : tileMap(std::move(map)) {}

	const valle::TileMap& GetTileMap() const override
	{
		return tileMap;
	}

	void ReportPlayerJumped() override
	{
		++jumpCount;
	}

	void ReportCeilingBump(valle::TileCell cell) override
	{
		bumpedCells.push_back(cell);
	}

	void ReportGoalReached() override
	{
		isGoalReached = true;
	}

	valle::TileMap tileMap;
	int jumpCount = 0;
	std::vector<valle::TileCell> bumpedCells;
	bool isGoalReached = false;
};
