#include "Display/ViewportLayout.h"

#include <algorithm>

ViewportLayout::ViewportLayout(unsigned int windowWidth, unsigned int windowHeight)
    : m_windowWidth(static_cast<float>(std::max(1u, windowWidth))),
      m_windowHeight(static_cast<float>(std::max(1u, windowHeight))),
      m_aspectRatio(std::clamp(m_windowWidth / m_windowHeight, MinAspectRatio, MaxAspectRatio))
{
	const float windowAspectRatio = m_windowWidth / m_windowHeight;
	if (windowAspectRatio > m_aspectRatio)
	{
		m_viewport.width = m_aspectRatio / windowAspectRatio;
		m_viewport.left = (1.f - m_viewport.width) / 2.f;
	}
	else if (windowAspectRatio < m_aspectRatio)
	{
		m_viewport.height = windowAspectRatio / m_aspectRatio;
		m_viewport.top = (1.f - m_viewport.height) / 2.f;
	}
}

const ViewportRect& ViewportLayout::GetViewport() const
{
	return m_viewport;
}

float ViewportLayout::GetVisibleWorldWidth() const
{
	return WorldHeightInTiles * m_aspectRatio;
}

float ViewportLayout::GetVisibleWorldHeight() const
{
	return WorldHeightInTiles;
}

float ViewportLayout::GetUiCanvasWidth() const
{
	return UiCanvasHeight * m_aspectRatio;
}

float ViewportLayout::GetPixelsPerTile() const
{
	return m_windowHeight * m_viewport.height / WorldHeightInTiles;
}

float ViewportLayout::GetPillarboxWidth() const
{
	return m_windowWidth * m_viewport.left;
}

float ViewportLayout::GetLetterboxHeight() const
{
	return m_windowHeight * m_viewport.top;
}

WorldPoint ViewportLayout::ScreenToWorld(float pixelX, float pixelY, float viewLeft, float viewTop) const
{
	const float shareX = (pixelX / m_windowWidth - m_viewport.left) / m_viewport.width;
	const float shareY = (pixelY / m_windowHeight - m_viewport.top) / m_viewport.height;
	return {viewLeft + shareX * GetVisibleWorldWidth(), viewTop + shareY * GetVisibleWorldHeight()};
}
