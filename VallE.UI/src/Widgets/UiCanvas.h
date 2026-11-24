#pragma once

#include <SFML/Graphics.hpp>

enum class EAnchor
{
	TopLeft,
	TopCenter,
	TopRight,
	CenterLeft,
	Center,
	CenterRight,
	BottomLeft,
	BottomCenter,
	BottomRight
};

// Resolution-independent layout for menus and the HUD (implementation plan, section 5.4).
// The canvas is the UI view: 1080 units tall, as wide as the aspect ratio allows. Widgets are placed by anchor
// plus an offset in canvas units, never in pixels, so a 48-unit title is the same share of every screen.
class UiCanvas
{
public:
	// Distance kept from the canvas edges by every anchored element.
	static constexpr float SafeMargin = 40.f;

	explicit UiCanvas(sf::Vector2f size);
	// The canvas of the view currently set on the target.
	static UiCanvas FromTarget(const sf::RenderTarget& target);

	sf::Vector2f GetSize() const;
	// Top-left corner for an element of the given size at the anchor (inside the safe margin), moved by offset.
	sf::Vector2f Place(EAnchor anchor, sf::Vector2f elementSize, sf::Vector2f offset = {}) const;

private:
	sf::Vector2f m_size;
};
