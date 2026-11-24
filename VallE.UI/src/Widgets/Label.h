#pragma once

#include <SFML/Graphics.hpp>

#include <string>

#include "Widgets/UiCanvas.h"

// A line of text placed on the UI canvas by anchor. The visible glyph box (not the font's line box) is what
// gets anchored, so labels line up with the edges exactly.
class Label
{
public:
	Label(const sf::Font& font, const std::string& text, unsigned int characterSize, EAnchor anchor,
	      sf::Vector2f offset = {});

	void SetText(const std::string& text);
	void SetColor(sf::Color color);
	void Draw(sf::RenderTarget& target) const;

private:
	sf::Text m_text;
	EAnchor m_anchor;
	sf::Vector2f m_offset;
};
