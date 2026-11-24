#pragma once

// No SFML types on purpose: this class is also compiled into VallE.Tests, so the scaling rules are unit-tested.

// Part of the window covered by the views, as fractions of the window size (the rest are the black bars).
struct ViewportRect
{
	float left = 0.f;
	float top = 0.f;
	float width = 1.f;
	float height = 1.f;
};

struct WorldPoint
{
	float x = 0.f;
	float y = 0.f;
};

// From the window size in pixels to the world view, the UI canvas and the black bars
// (implementation plan, section 5.2): the world is always 15 tiles tall and its width follows the aspect ratio,
// clamped to 4:3 .. 21:9. Outside that range bars are added (pillarbox when wider, letterbox when narrower).
// The UI canvas covers the same area, 1080 units tall.
class ViewportLayout
{
public:
	static constexpr float WorldHeightInTiles = 15.f;
	static constexpr float UiCanvasHeight = 1080.f;
	static constexpr float MinAspectRatio = 4.f / 3.f;
	static constexpr float MaxAspectRatio = 21.f / 9.f;

	ViewportLayout(unsigned int windowWidth, unsigned int windowHeight);

	const ViewportRect& GetViewport() const;
	float GetVisibleWorldWidth() const;
	float GetVisibleWorldHeight() const;
	float GetUiCanvasWidth() const;
	float GetPixelsPerTile() const;
	// Width of each bar on the left and right, in pixels; zero when there is no pillarbox.
	float GetPillarboxWidth() const;
	// Height of each bar on the top and bottom, in pixels; zero when there is no letterbox.
	float GetLetterboxHeight() const;

	// A window pixel in world tiles, for a world view whose top-left corner is at (viewLeft, viewTop).
	// Used for mouse input in the level editor.
	WorldPoint ScreenToWorld(float pixelX, float pixelY, float viewLeft, float viewTop) const;

private:
	float m_windowWidth;
	float m_windowHeight;
	float m_aspectRatio;
	ViewportRect m_viewport;
};
