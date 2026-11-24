#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>

#include "Sprites/PixelArt.h"
#include "Sprites/PlayerFrames.h"
#include "Sprites/UiIcons.h"

TEST(PixelArtTest, TakesItsSizeFromTheRows)
{
	const PixelArt art({"ab.", "..c"});

	EXPECT_EQ(art.GetWidth(), 3u);
	EXPECT_EQ(art.GetHeight(), 2u);
}

TEST(PixelArtTest, ReadsColumnThenRow)
{
	const PixelArt art({"ab.", "..c"});

	EXPECT_EQ(art.GetKey(1, 0), 'b');
	EXPECT_EQ(art.GetKey(2, 1), 'c');
}

TEST(PixelArtTest, DotIsTransparent)
{
	const PixelArt art({"a."});

	EXPECT_FALSE(art.IsTransparent(0, 0));
	EXPECT_TRUE(art.IsTransparent(1, 0));
}

TEST(PixelArtTest, RejectsEmptyAndRaggedRows)
{
	EXPECT_THROW(PixelArt(std::vector<std::string>{}), std::invalid_argument);
	EXPECT_THROW(PixelArt({"ab", "a"}), std::invalid_argument);
}

namespace
{
	// Right size, no typos in the colour letters.
	void ExpectFramesAreValid(const PlayerFrames::FrameSet& frames, unsigned int height)
	{
		for (std::size_t index = 0; index < frames.size(); ++index)
		{
			const PixelArt& frame = frames[index];
			ASSERT_EQ(frame.GetWidth(), PlayerFrames::PixelsPerTile) << "frame " << index;
			ASSERT_EQ(frame.GetHeight(), height) << "frame " << index;
			for (unsigned int y = 0; y < frame.GetHeight(); ++y)
			{
				for (unsigned int x = 0; x < frame.GetWidth(); ++x)
				{
					if (!frame.IsTransparent(x, y))
					{
						EXPECT_NE(PlayerFrames::PaletteKeys.find(frame.GetKey(x, y)), std::string_view::npos)
						    << "unknown colour letter in frame " << index << " at column " << x << ", row " << y;
					}
				}
			}
		}
	}
} // namespace

TEST(PlayerFramesTest, SmallFramesAreOneTileSquareAndUseOnlyPaletteKeys)
{
	ExpectFramesAreValid(PlayerFrames::SmallFrames(), PlayerFrames::SmallHeight);
}

TEST(PlayerFramesTest, BigFramesAreTwoTilesTallAndUseOnlyPaletteKeys)
{
	ExpectFramesAreValid(PlayerFrames::BigFrames(), PlayerFrames::BigHeight);
}

// Every frame stands on its bottom row, because the renderer puts that row on the hitbox's feet.
TEST(PlayerFramesTest, EveryFrameTouchesItsBottomRow)
{
	for (const PlayerFrames::FrameSet* frames : {&PlayerFrames::SmallFrames(), &PlayerFrames::BigFrames()})
	{
		for (std::size_t index = 0; index < frames->size(); ++index)
		{
			const PixelArt& frame = (*frames)[index];
			bool isBottomRowUsed = false;
			for (unsigned int x = 0; x < frame.GetWidth(); ++x)
			{
				isBottomRowUsed = isBottomRowUsed || !frame.IsTransparent(x, frame.GetHeight() - 1);
			}
			EXPECT_TRUE(isBottomRowUsed) << "frame " << index << " floats above the ground";
		}
	}
}

TEST(UiIconsTest, RightArrowUsesOnlyItsPaletteKeys)
{
	const PixelArt& arrow = UiIcons::RightArrow();

	for (unsigned int y = 0; y < arrow.GetHeight(); ++y)
	{
		for (unsigned int x = 0; x < arrow.GetWidth(); ++x)
		{
			if (!arrow.IsTransparent(x, y))
			{
				EXPECT_NE(UiIcons::PaletteKeys.find(arrow.GetKey(x, y)), std::string_view::npos)
				    << "unknown colour letter at column " << x << ", row " << y;
			}
		}
	}
}
