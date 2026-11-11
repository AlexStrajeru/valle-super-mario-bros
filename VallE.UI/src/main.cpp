#include <SFML/Graphics.hpp>

#include <string>

#include "VallE/Version.h"

int main()
{
	const std::string windowTitle = std::string("Vall-E - Super Mario Bros v") + valle::GetVersion();

	const sf::VideoMode windowedVideoMode({1920u, 1080u});
	bool isFullscreen = false;

	sf::RenderWindow window(windowedVideoMode, windowTitle);
	window.setFramerateLimit(60);

	const sf::Color skyBlue(92, 148, 252);


	while (window.isOpen())
	{
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window.close();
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

		window.clear(skyBlue);
		window.display();
	}

	return 0;
}
