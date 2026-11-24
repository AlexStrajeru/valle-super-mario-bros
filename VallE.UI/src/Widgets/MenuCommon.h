#pragma once

#include <SFML/Graphics.hpp>

#include <string>

// Width of the dark side panel that holds the menu content on every menu screen.
constexpr float MenuPanelWidth = 620.f;
constexpr float MenuContentLeft = 80.f;
// Height of the ground strip at the bottom of the menu background.
constexpr float MenuGroundHeight = 120.f;
// Behind the menus and the level.
const sf::Color SkyColor(92, 148, 252);
// Text and arrows under the mouse or the keyboard selection.
const sf::Color MenuHoverColor(255, 206, 60);

// Frame-rate independent easing towards the target value.
float Approach(float current, float target, float speed, float deltaSeconds);
// Linear mix of two colours, channel by channel (amount 0 gives from, 1 gives to).
sf::Color Blend(sf::Color from, sf::Color to, float amount);

sf::Text MakeCenteredText(const sf::Font& font, const std::string& string, unsigned int characterSize,
                          sf::Vector2f center);

void DrawSpritePlaceholder(sf::RenderTarget& target, const sf::Font& font, sf::Vector2f position, sf::Vector2f size,
                           const std::string& label);

// Sky, clouds, hills, ground and side panel shared by the main menu and the settings page.
// Draws in the view currently set on the target (the UI view).
void DrawMenuBackground(sf::RenderTarget& target);
