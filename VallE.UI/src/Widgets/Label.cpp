#include "Widgets/Label.h"

Label::Label(const sf::Font& font, const std::string& text, unsigned int characterSize, EAnchor anchor,
             sf::Vector2f offset)
    : m_text(font, text, characterSize), m_anchor(anchor), m_offset(offset)
{
}

void Label::SetText(const std::string& text)
{
	m_text.setString(text);
}

void Label::SetColor(sf::Color color)
{
	m_text.setFillColor(color);
}

void Label::Draw(sf::RenderTarget& target) const
{
	sf::Text text = m_text;
	const sf::FloatRect bounds = text.getLocalBounds();
	text.setOrigin(bounds.position);
	text.setPosition(UiCanvas::FromTarget(target).Place(m_anchor, bounds.size, m_offset));
	target.draw(text);
}
