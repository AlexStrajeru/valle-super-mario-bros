#include "Rendering/Camera.h"

#include <algorithm>
#include <cmath>

namespace
{
	float SnapToPixels(float tiles, float pixelsPerTile)
	{
		return pixelsPerTile > 0.f ? std::round(tiles * pixelsPerTile) / pixelsPerTile : tiles;
	}
} // namespace

void Camera::Follow(float targetCenterX, float levelWidth, float levelHeight, const ViewportLayout& layout)
{
	const float viewWidth = layout.GetVisibleWorldWidth();
	const float left = levelWidth <= viewWidth
	                       ? (levelWidth - viewWidth) / 2.f
	                       : std::clamp(targetCenterX - viewWidth / 2.f, 0.f, levelWidth - viewWidth);
	const float top = levelHeight - layout.GetVisibleWorldHeight();

	m_left = SnapToPixels(left, layout.GetPixelsPerTile());
	m_top = SnapToPixels(top, layout.GetPixelsPerTile());
}

float Camera::GetLeft() const
{
	return m_left;
}

float Camera::GetTop() const
{
	return m_top;
}
