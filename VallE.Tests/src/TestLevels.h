#pragma once

#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

#include "Game.h"
#include "Level.h"
#include "LevelParser.h"

// Small levels written inline as text, so every test shows the exact layout it runs on.
namespace testlevels
{
	constexpr int DefaultWidth = 40;

	// A full 15-row level file. The given rows form the bottom of the grid (the last one is row 14); the rows
	// above are empty and every row is padded with '.' to the width.
	inline std::string MakeLevelText(const std::vector<std::string>& bottomRows, int width = DefaultWidth)
	{
		std::string text = "name=Test level\n---\n";
		const int emptyRows = valle::LevelParser::LevelHeight - static_cast<int>(bottomRows.size());
		for (int row = 0; row < emptyRows; ++row)
		{
			text += std::string(static_cast<std::size_t>(width), '.') + "\n";
		}
		for (const std::string& row : bottomRows)
		{
			text += row + std::string(static_cast<std::size_t>(width) - row.size(), '.') + "\n";
		}
		return text;
	}

	inline valle::Level MakeLevel(const std::vector<std::string>& bottomRows, int width = DefaultWidth)
	{
		return valle::LevelParser::Parse(MakeLevelText(bottomRows, width));
	}

	// Only the collision grid of such a level, for tests that move bodies or entities without a Game.
	inline valle::TileMap MakeTiles(const std::vector<std::string>& bottomRows, int width = DefaultWidth)
	{
		return MakeLevel(bottomRows, width).GetTileMap();
	}

	// The player starts on column 2 of row 12, on two rows of ground; the flagpole is far to the right.
	inline std::vector<std::string> FlatGround()
	{
		return {
		    "..M" + std::string(DefaultWidth - 5, '.') + "|",
		    std::string(DefaultWidth, '#'),
		    std::string(DefaultWidth, '#'),
		};
	}

	// Every path loads the same in-memory level.
	inline valle::LevelLoader LoaderFor(std::vector<std::string> bottomRows)
	{
		return [bottomRows](const std::string& /*path*/) { return MakeLevel(bottomRows); };
	}

	// VallE.UI/assets/levels, found from the working directory or any of its parents
	// (the tests run from the repository root on the command line and from VallE.Tests in Visual Studio).
	inline std::filesystem::path FindShippedLevelsDirectory()
	{
		for (std::filesystem::path directory = std::filesystem::current_path(); !directory.empty();
		     directory = directory.parent_path())
		{
			const std::filesystem::path candidate = directory / "VallE.UI" / "assets" / "levels";
			if (std::filesystem::is_directory(candidate))
			{
				return candidate;
			}
			if (directory == directory.parent_path())
			{
				break;
			}
		}
		throw std::runtime_error("VallE.UI/assets/levels not found above the working directory");
	}
} // namespace testlevels
