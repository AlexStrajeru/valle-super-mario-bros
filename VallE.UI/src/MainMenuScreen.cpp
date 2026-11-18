#include "MainMenuScreen.h"

#include "MenuCommon.h"
#include "SettingsScreen.h"

namespace
{
	const sf::FloatRect LogoBounds({MenuContentLeft, 90.f}, {MenuPanelWidth - 2.f * MenuContentLeft, 160.f});

	// Order must match the labels passed to the menu list.
	enum class MainMenuOption
	{
		StartGame,
		Options,
		About,
		Quit
	};
}

MainMenuScreen::MainMenuScreen(sf::RenderWindow& renderWindow, const sf::Font& menuFont, ScreenChanger screenChanger)
	: window(renderWindow), font(menuFont), changeScreen(std::move(screenChanger)),
	  menuList(menuFont, {"Start Game", "Options", "About", "Quit"}, {MenuContentLeft, 330.f},
		  MenuPanelWidth - 2.f * MenuContentLeft),
	  logo("VALL-E", LogoBounds)
{
}

void MainMenuScreen::HandleEvent(const sf::Event& event)
{
	if (const auto activatedIndex = menuList.HandleEvent(event, window))
	{
		ActivateOption(*activatedIndex);
	}
}

void MainMenuScreen::Update(float deltaSeconds)
{
	menuList.Update(deltaSeconds);
}

void MainMenuScreen::Draw(sf::RenderWindow& target)
{
	const sf::Vector2f viewSize = target.getView().getSize();

	DrawMenuBackground(target);
	target.draw(logo);
	DrawSpritePlaceholder(target, font, {viewSize.x - 136.f, 16.f}, {120.f, 48.f}, "Profile");
	DrawSpritePlaceholder(target, font, {viewSize.x * 0.72f, viewSize.y - 300.f}, {120.f, 180.f}, "PLAYER");

	menuList.Draw(target);

	sf::Text hint(font, "Arrow keys or mouse to navigate, Enter to select", 18);
	hint.setPosition({MenuContentLeft, viewSize.y - 60.f});
	hint.setFillColor(sf::Color(255, 255, 255, 170));
	target.draw(hint);
}

void MainMenuScreen::ActivateOption(std::size_t index)
{
	// shortcut: Start Game and About do nothing yet, wire them when their screens exist
	switch (static_cast<MainMenuOption>(index))
	{
	case MainMenuOption::Options:
		changeScreen(std::make_unique<SettingsScreen>(window, font, changeScreen));
		break;
	case MainMenuOption::Quit:
		window.close();
		break;
	default:
		break;
	}
}
