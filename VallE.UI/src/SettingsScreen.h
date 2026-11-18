#pragma once

#include <SFML/Graphics.hpp>

#include <string>
#include <vector>

#include "IScreen.h"
#include "MenuList.h"

struct SettingOption
{
	std::string label;
	std::vector<std::string> choices;
	std::size_t selectedChoice;
};

// Settings page drawn over the menu background; values are only displayed, not applied yet.
class SettingsScreen : public IScreen
{
public:
	SettingsScreen(sf::RenderWindow& renderWindow, const sf::Font& menuFont, ScreenChanger screenChanger);

	void HandleEvent(const sf::Event& event) override;
	void Update(float deltaSeconds) override;
	void Draw(sf::RenderWindow& target) override;

private:
	void CycleSetting(std::size_t index, bool forward);
	void ReturnToMainMenu();

	sf::RenderWindow& window;
	const sf::Font& font;
	ScreenChanger changeScreen;
	std::vector<SettingOption> settings;
	MenuList menuList;
};
