// The window-size table of the implementation plan (section 5.2), checked row by row.

#include <gtest/gtest.h>

#include "Display/ViewportLayout.h"

namespace
{
	struct WindowCase
	{
		unsigned int width;
		unsigned int height;
		float visibleWorldWidth;
		float pixelsPerTile;
		float pillarboxWidth;
		float letterboxHeight;
	};

	class ViewportLayoutTableTest : public testing::TestWithParam<WindowCase>
	{
	};
} // namespace

TEST_P(ViewportLayoutTableTest, MatchesThePlanTable)
{
	const WindowCase& window = GetParam();
	const ViewportLayout layout(window.width, window.height);

	EXPECT_NEAR(layout.GetVisibleWorldWidth(), window.visibleWorldWidth, 0.05f);
	EXPECT_FLOAT_EQ(layout.GetVisibleWorldHeight(), 15.f);
	EXPECT_NEAR(layout.GetPixelsPerTile(), window.pixelsPerTile, 0.01f);
	EXPECT_NEAR(layout.GetPillarboxWidth(), window.pillarboxWidth, 0.5f);
	EXPECT_NEAR(layout.GetLetterboxHeight(), window.letterboxHeight, 0.5f);
}

INSTANTIATE_TEST_SUITE_P(
    PlanWindowSizes, ViewportLayoutTableTest,
    testing::Values(WindowCase{1280, 720, 26.67f, 48.f, 0.f, 0.f}, WindowCase{1366, 768, 26.67f, 51.2f, 0.f, 0.f},
                    WindowCase{1920, 1080, 26.67f, 72.f, 0.f, 0.f}, WindowCase{2560, 1440, 26.67f, 96.f, 0.f, 0.f},
                    WindowCase{3840, 2160, 26.67f, 144.f, 0.f, 0.f}, WindowCase{1920, 1200, 24.f, 80.f, 0.f, 0.f},
                    WindowCase{1024, 768, 20.f, 51.2f, 0.f, 0.f}, WindowCase{1280, 1024, 20.f, 64.f, 0.f, 32.f},
                    WindowCase{2560, 1080, 35.f, 72.f, 20.f, 0.f}, WindowCase{3440, 1440, 35.f, 96.f, 40.f, 0.f},
                    WindowCase{5120, 1440, 35.f, 96.f, 880.f, 0.f}));

TEST(ViewportLayoutTest, TheUiCanvasIs1080UnitsTallWithTheSameAspectRatio)
{
	const ViewportLayout layout(1920, 1200);

	EXPECT_FLOAT_EQ(layout.GetUiCanvasWidth(), 1728.f);
}

TEST(ViewportLayoutTest, ViewportIsCentredBetweenTheBars)
{
	const ViewportLayout layout(5120, 1440);

	EXPECT_NEAR(layout.GetViewport().left, 880.f / 5120.f, 1e-5f);
	EXPECT_NEAR(layout.GetViewport().width, 3360.f / 5120.f, 1e-5f);
	EXPECT_FLOAT_EQ(layout.GetViewport().top, 0.f);
	EXPECT_FLOAT_EQ(layout.GetViewport().height, 1.f);
}

TEST(ViewportLayoutTest, AZeroSizedWindowDoesNotDivideByZero)
{
	const ViewportLayout layout(0, 0);

	EXPECT_GT(layout.GetPixelsPerTile(), 0.f);
}

TEST(ViewportLayoutTest, ScreenToWorldSkipsTheBars)
{
	const ViewportLayout layout(2560, 1080);

	const WorldPoint firstVisiblePixel = layout.ScreenToWorld(20.f, 0.f, 10.f, 0.f);
	const WorldPoint centre = layout.ScreenToWorld(1280.f, 540.f, 10.f, 0.f);

	EXPECT_NEAR(firstVisiblePixel.x, 10.f, 1e-3f);
	EXPECT_NEAR(firstVisiblePixel.y, 0.f, 1e-3f);
	EXPECT_NEAR(centre.x, 10.f + 17.5f, 1e-3f);
	EXPECT_NEAR(centre.y, 7.5f, 1e-3f);
}
