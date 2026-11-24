#include <gtest/gtest.h>

#include <cmath>

#include "Display/ViewportLayout.h"
#include "Rendering/Camera.h"

namespace
{
	// 1920x1080: 26.67 x 15 tiles visible, 72 pixels per tile.
	const ViewportLayout FullHd(1920, 1080);
} // namespace

TEST(CameraTest, CentresThePlayerInTheMiddleOfTheLevel)
{
	Camera camera;

	camera.Follow(80.f, 160.f, 15.f, FullHd);

	EXPECT_NEAR(camera.GetLeft() + FullHd.GetVisibleWorldWidth() / 2.f, 80.f, 1.f / 72.f);
	EXPECT_FLOAT_EQ(camera.GetTop(), 0.f);
}

TEST(CameraTest, StopsAtTheLevelStart)
{
	Camera camera;

	camera.Follow(3.f, 160.f, 15.f, FullHd);

	EXPECT_FLOAT_EQ(camera.GetLeft(), 0.f);
}

TEST(CameraTest, StopsAtTheLevelEnd)
{
	Camera camera;

	camera.Follow(159.f, 160.f, 15.f, FullHd);

	EXPECT_NEAR(camera.GetLeft() + FullHd.GetVisibleWorldWidth(), 160.f, 1.f / 72.f);
}

TEST(CameraTest, CentresALevelNarrowerThanTheView)
{
	const ViewportLayout ultrawide(3440, 1440);
	Camera camera;

	camera.Follow(5.f, 30.f, 15.f, ultrawide);

	EXPECT_NEAR(camera.GetLeft(), -2.5f, 1.f / 96.f);
}

TEST(CameraTest, SnapsToTheScreenPixelGrid)
{
	Camera camera;

	camera.Follow(40.003f, 160.f, 15.f, FullHd);

	const float leftInPixels = camera.GetLeft() * FullHd.GetPixelsPerTile();
	EXPECT_NEAR(leftInPixels, std::round(leftInPixels), 1e-3f);
}
