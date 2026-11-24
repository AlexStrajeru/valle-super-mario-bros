#pragma once

#include "Display/ViewportLayout.h"

// Which part of the level the world view shows, in tiles. No SFML types: also compiled into VallE.Tests.
// The camera is a UI concept only; the logic never knows what is visible.
class Camera
{
public:
	// Centres the target horizontally and keeps the view inside the level; a level narrower than the view is
	// centred. The view rests on the bottom of the level. The top-left corner snaps to the screen pixel grid,
	// so tiles do not shimmer while scrolling.
	void Follow(float targetCenterX, float levelWidth, float levelHeight, const ViewportLayout& layout);

	float GetLeft() const;
	float GetTop() const;

private:
	float m_left = 0.f;
	float m_top = 0.f;
};
