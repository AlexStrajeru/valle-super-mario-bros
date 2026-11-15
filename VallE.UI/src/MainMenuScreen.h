#pragma once

#include <SFML/Graphics.hpp>

#include <optional>
#include <string>
#include <vector>

#include "IScreen.h"

class MainMenuScreen : public IScreen
{
public:
	MainMenuScreen(sf::RenderWindow& renderWindow);

	void HandleEvent(const sf::Event& event) override;
	void Draw(sf::RenderWindow& target) override;

private:
	void ActivateSelectedOption();
	sf::Text MakeCenteredText(const std::string& string, unsigned int characterSize, sf::Vector2f center) const;
	sf::Text MakeOptionText(std::size_t index) const;
	std::optional<std::size_t> FindOptionAt(sf::Vector2i pixelPosition) const;
	void DrawSpritePlaceholder(sf::RenderWindow& target, sf::Vector2f position, sf::Vector2f size,
		const std::string& label) const;

	sf::RenderWindow& window;
	sf::Font font;
	std::vector<std::string> options;
	std::size_t selectedIndex = 0;
};
