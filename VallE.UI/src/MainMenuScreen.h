#pragma once

#include <SFML/Graphics.hpp>

#include "IScreen.h"
#include "MenuList.h"
#include "Tiles/TileLogo.h"

class MainMenuScreen : public IScreen
{
public:
	MainMenuScreen(sf::RenderWindow& renderWindow, const sf::Font& menuFont, ScreenChanger screenChanger);

	void HandleEvent(const sf::Event& event) override;
	void Update(float deltaSeconds) override;
	void Draw(sf::RenderWindow& target) override;

private:
	void ActivateOption(std::size_t index);

	sf::RenderWindow& window;
	const sf::Font& font;
	ScreenChanger changeScreen;
	MenuList menuList;
	TileLogo logo;
};
