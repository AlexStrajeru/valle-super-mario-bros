#pragma once

#include <SFML/Graphics.hpp>

#include <string>

// Width of the dark side panel that holds the menu content on every menu screen.
constexpr float MenuPanelWidth = 620.f;
constexpr float MenuContentLeft = 80.f;

sf::Font LoadMenuFont();

sf::Text MakeCenteredText(const sf::Font& font, const std::string& string, unsigned int characterSize,
	sf::Vector2f center);

void DrawSpritePlaceholder(sf::RenderTarget& target, const sf::Font& font, sf::Vector2f position, sf::Vector2f size,
	const std::string& label);

// Sky decoration, ground and side panel shared by the main menu and the settings page.
void DrawMenuBackground(sf::RenderTarget& target);
