#include "Widgets/UiCanvas.h"

namespace
{
	// Share of the free space on each axis: 0 at the start, 0.5 in the middle, 1 at the end.
	sf::Vector2f GetAlignment(EAnchor anchor)
	{
		switch (anchor)
		{
		case EAnchor::TopLeft:
			return {0.f, 0.f};
		case EAnchor::TopCenter:
			return {0.5f, 0.f};
		case EAnchor::TopRight:
			return {1.f, 0.f};
		case EAnchor::CenterLeft:
			return {0.f, 0.5f};
		case EAnchor::Center:
			return {0.5f, 0.5f};
		case EAnchor::CenterRight:
			return {1.f, 0.5f};
		case EAnchor::BottomLeft:
			return {0.f, 1.f};
		case EAnchor::BottomCenter:
			return {0.5f, 1.f};
		case EAnchor::BottomRight:
			return {1.f, 1.f};
		}
		return {0.f, 0.f};
	}
} // namespace

UiCanvas::UiCanvas(sf::Vector2f size) : m_size(size) {}

UiCanvas UiCanvas::FromTarget(const sf::RenderTarget& target)
{
	return UiCanvas(target.getView().getSize());
}

sf::Vector2f UiCanvas::GetSize() const
{
	return m_size;
}

sf::Vector2f UiCanvas::Place(EAnchor anchor, sf::Vector2f elementSize, sf::Vector2f offset) const
{
	const sf::Vector2f margin(SafeMargin, SafeMargin);
	const sf::Vector2f freeSpace = m_size - 2.f * margin - elementSize;
	const sf::Vector2f alignment = GetAlignment(anchor);
	return margin + sf::Vector2f(freeSpace.x * alignment.x, freeSpace.y * alignment.y) + offset;
}
