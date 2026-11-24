#include <gtest/gtest.h>

#include <filesystem>
#include <string>

#include "LevelParser.h"
#include "TestLevels.h"

namespace
{
	// Runs the parser and returns the error message, or an empty string if the text parsed.
	std::string GetParseError(const std::string& text)
	{
		try
		{
			valle::LevelParser::Parse(text);
		}
		catch (const valle::LevelFormatError& error)
		{
			return error.what();
		}
		return {};
	}

	std::string ReplaceRow(std::string text, int row, const std::string& newRow)
	{
		// Row 0 of the grid is line 3 of the text (after the header and the separator).
		std::size_t lineStart = 0;
		for (int line = 0; line < row + 2; ++line)
		{
			lineStart = text.find('\n', lineStart) + 1;
		}
		const std::size_t lineEnd = text.find('\n', lineStart);
		return text.replace(lineStart, lineEnd - lineStart, newRow);
	}
} // namespace

TEST(LevelParserTest, ReadsTheHeader)
{
	const valle::Level level = valle::LevelParser::Parse(
	    "name=World 1-1\ntime=400\nbackground=underground\n" +
	    testlevels::MakeLevelText(testlevels::FlatGround()).substr(std::string("name=Test level\n").size()));

	EXPECT_EQ(level.GetInfo().name, "World 1-1");
	EXPECT_EQ(level.GetInfo().timeLimit, 400);
	EXPECT_EQ(level.GetInfo().background, "underground");
}

TEST(LevelParserTest, UsesDefaultsForOptionalHeaderKeys)
{
	const valle::Level level = testlevels::MakeLevel(testlevels::FlatGround());

	EXPECT_EQ(level.GetInfo().timeLimit, 300);
	EXPECT_EQ(level.GetInfo().background, "overworld");
}

TEST(LevelParserTest, ReadsTilesWithTheTopLeftAsOrigin)
{
	const valle::Level level = testlevels::MakeLevel({"H..P..|...M", std::string(40, '#')});

	EXPECT_EQ(level.GetWidth(), 40);
	EXPECT_EQ(level.GetHeight(), 15);
	EXPECT_EQ(level.GetTile(0, 13), valle::ETileType::HardBlock);
	EXPECT_EQ(level.GetTile(3, 13), valle::ETileType::Pipe);
	EXPECT_EQ(level.GetTile(6, 13), valle::ETileType::FlagPole);
	EXPECT_EQ(level.GetTile(39, 14), valle::ETileType::Ground);
	EXPECT_EQ(level.GetTile(1, 13), valle::ETileType::Empty);
	EXPECT_EQ(level.GetTile(0, 0), valle::ETileType::Empty);
}

TEST(LevelParserTest, CellsOutsideTheLevelAreEmpty)
{
	const valle::Level level = testlevels::MakeLevel(testlevels::FlatGround());

	EXPECT_EQ(level.GetTile(-1, 14), valle::ETileType::Empty);
	EXPECT_EQ(level.GetTile(40, 14), valle::ETileType::Empty);
	EXPECT_EQ(level.GetTile(5, 15), valle::ETileType::Empty);
}

TEST(LevelParserTest, ReadsThePlayerStartAndLeavesItsTileEmpty)
{
	const valle::Level level = testlevels::MakeLevel(testlevels::FlatGround());

	EXPECT_EQ(level.GetPlayerSpawn(), (valle::TileCell{2, 12}));
	EXPECT_EQ(level.GetTile(2, 12), valle::ETileType::Empty);
}

TEST(LevelParserTest, ReadsEntitiesAndBlockContents)
{
	const valle::Level level = testlevels::MakeLevel({"B?*", "GKC.M.|", std::string(40, '#')});

	const std::vector<valle::EntitySpawn>& spawns = level.GetEntitySpawns();
	ASSERT_EQ(spawns.size(), 6u);
	EXPECT_EQ(spawns[0].type, valle::EEntityType::BrickBlock);
	EXPECT_EQ(spawns[0].cell, (valle::TileCell{0, 12}));
	EXPECT_FALSE(spawns[0].contents.has_value());
	EXPECT_EQ(spawns[1].type, valle::EEntityType::QuestionBlock);
	EXPECT_EQ(spawns[1].contents, valle::EEntityType::Coin);
	EXPECT_EQ(spawns[2].contents, valle::EEntityType::Mushroom);
	EXPECT_EQ(spawns[3].type, valle::EEntityType::Goomba);
	EXPECT_EQ(spawns[3].cell, (valle::TileCell{0, 13}));
	EXPECT_EQ(spawns[4].type, valle::EEntityType::Koopa);
	EXPECT_EQ(spawns[5].type, valle::EEntityType::Coin);
	EXPECT_EQ(level.GetTile(0, 12), valle::ETileType::Empty);
}

TEST(LevelParserTest, ReadsAQuestionBlockWithAFireFlower)
{
	const valle::Level level = testlevels::MakeLevel({"F", "..M.|", std::string(40, '#')});

	ASSERT_EQ(level.GetEntitySpawns().size(), 1u);
	EXPECT_EQ(level.GetEntitySpawns()[0].type, valle::EEntityType::QuestionBlock);
	EXPECT_EQ(level.GetEntitySpawns()[0].contents, valle::EEntityType::FireFlower);
}

TEST(LevelParserTest, AcceptsWindowsLineEndings)
{
	std::string text = testlevels::MakeLevelText(testlevels::FlatGround());
	for (std::size_t position = text.find('\n'); position != std::string::npos;
	     position = text.find('\n', position + 2))
	{
		text.insert(position, "\r");
	}

	EXPECT_EQ(valle::LevelParser::Parse(text).GetWidth(), 40);
}

TEST(LevelParserTest, RejectsAMissingSeparator)
{
	EXPECT_NE(GetParseError("name=No grid\n").find("missing the '---' line"), std::string::npos);
}

TEST(LevelParserTest, RejectsAMissingName)
{
	const std::string text =
	    "---\n" +
	    testlevels::MakeLevelText(testlevels::FlatGround()).substr(std::string("name=Test level\n---\n").size());

	EXPECT_NE(GetParseError(text).find("no name"), std::string::npos);
}

TEST(LevelParserTest, RejectsAnUnknownHeaderKey)
{
	EXPECT_EQ(GetParseError("name=x\ncolour=red\n---\n"), "line 2: unknown key 'colour'");
}

TEST(LevelParserTest, RejectsATimeThatIsNotAPositiveNumber)
{
	EXPECT_NE(GetParseError("name=x\ntime=soon\n---\n").find("line 2: time must be"), std::string::npos);
	EXPECT_NE(GetParseError("name=x\ntime=0\n---\n").find("line 2: time must be"), std::string::npos);
}

TEST(LevelParserTest, RejectsAGridWithTheWrongNumberOfRows)
{
	const std::string text = testlevels::MakeLevelText(testlevels::FlatGround()) + std::string(40, '.') + "\n";

	EXPECT_EQ(GetParseError(text), "line 2: the grid must have 15 rows, found 16");
}

TEST(LevelParserTest, RejectsAGridNarrowerThanTheWidestView)
{
	const std::string text = testlevels::MakeLevelText({"M.|", std::string(34, '#')}, 34);

	EXPECT_EQ(GetParseError(text), "line 3: the grid must be at least 35 columns wide, found 34");
}

TEST(LevelParserTest, RejectsRowsOfDifferentWidths)
{
	const std::string text = ReplaceRow(testlevels::MakeLevelText(testlevels::FlatGround()), 5, std::string(39, '.'));

	EXPECT_EQ(GetParseError(text), "line 8: every row must be 40 columns wide, found 39");
}

TEST(LevelParserTest, RejectsAnUnknownSymbolWithItsPosition)
{
	const std::string text = ReplaceRow(testlevels::MakeLevelText(testlevels::FlatGround()), 0,
	                                    std::string(11, '.') + "x" + std::string(28, '.'));

	EXPECT_EQ(GetParseError(text), "line 3: unknown symbol 'x' at column 12");
}

TEST(LevelParserTest, RejectsALevelWithoutAPlayerStart)
{
	const std::string text = testlevels::MakeLevelText({"|", std::string(40, '#')});

	EXPECT_NE(GetParseError(text).find("no player start"), std::string::npos);
}

TEST(LevelParserTest, RejectsASecondPlayerStart)
{
	const std::string text = testlevels::MakeLevelText({"M.M.|", std::string(40, '#')});

	EXPECT_EQ(GetParseError(text), "line 16: a second player start 'M' at column 3");
}

TEST(LevelParserTest, RejectsALevelWithoutAGoal)
{
	const std::string text = testlevels::MakeLevelText({"M", std::string(40, '#')});

	EXPECT_NE(GetParseError(text).find("no flagpole"), std::string::npos);
}

TEST(LevelParserTest, ParseFileNamesTheMissingFile)
{
	try
	{
		valle::LevelParser::ParseFile("no-such-level.txt");
		FAIL() << "a missing file must be reported";
	}
	catch (const valle::LevelFormatError& error)
	{
		EXPECT_EQ(std::string(error.what()), "no-such-level.txt: the file cannot be opened");
	}
}

TEST(LevelParserTest, EveryShippedLevelParses)
{
	int levelCount = 0;
	for (const auto& entry : std::filesystem::directory_iterator(testlevels::FindShippedLevelsDirectory()))
	{
		if (entry.path().extension() != ".txt")
		{
			continue;
		}
		++levelCount;
		EXPECT_NO_THROW(valle::LevelParser::ParseFile(entry.path().string())) << entry.path();
	}
	EXPECT_GE(levelCount, 1);
}
