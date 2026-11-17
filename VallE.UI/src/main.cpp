#include <SFML/Graphics.hpp>

#include <memory>
#include <string>
#include <utility>

#include "MainMenuScreen.h"
#include "MenuCommon.h"
#include "VallE/Version.h"

int main()
{
	const std::string windowTitle = std::string("Vall-E - Super Mario Bros v") + valle::GetVersion();

	const sf::VideoMode windowedVideoMode({1920u, 1080u});
	bool isFullscreen = false;

	sf::RenderWindow window(windowedVideoMode, windowTitle);
	window.setFramerateLimit(60);

	const sf::Color skyBlue(92, 148, 252);

	const sf::Font menuFont = LoadMenuFont();

	std::unique_ptr<IScreen> pendingScreen;
	const ScreenChanger changeScreen = [&pendingScreen](std::unique_ptr<IScreen> nextScreen)
	{ pendingScreen = std::move(nextScreen); };
	std::unique_ptr<IScreen> currentScreen = std::make_unique<MainMenuScreen>(window, menuFont, changeScreen);

	sf::Clock frameClock;

	while (window.isOpen())
	{
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window.close();
			}

			currentScreen->HandleEvent(*event);
			// Swapped only after HandleEvent returns, so a screen is never destroyed while running.
			if (pendingScreen)
			{
				currentScreen = std::move(pendingScreen);
			}

			if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
			{
				if (keyPressed->code == sf::Keyboard::Key::F5)
				{
					isFullscreen = !isFullscreen;
					window.create(isFullscreen ? sf::VideoMode::getDesktopMode() : windowedVideoMode, windowTitle, isFullscreen ? sf::State::Fullscreen : sf::State::Windowed);
					window.setFramerateLimit(60);
				}
			}
		}

		currentScreen->Update(frameClock.restart().asSeconds());

		window.clear(skyBlue);
		currentScreen->Draw(window);
		window.display();
	}

	return 0;
}
