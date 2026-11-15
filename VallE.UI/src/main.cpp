// Schelet initial: deschide o fereastra SFML goala, ca sa verificam ca toolchain-ul
// (vcpkg + SFML + legatura cu VallE.Logic) functioneaza. Nu contine logica de joc.

#include <SFML/Graphics.hpp>

#include <string>

#include "MainMenuScreen.h"
#include "VallE/Version.h"

int main()
{
	const std::string windowTitle = std::string("Vall-E - Super Mario Bros v") + valle::GetVersion();

	sf::RenderWindow window(sf::VideoMode({800u, 600u}), windowTitle);
	window.setFramerateLimit(60);

	const sf::Color skyBlue(92, 148, 252);

	MainMenuScreen currentScreen(window);

	while (window.isOpen())
	{
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window.close();
			}

			currentScreen.HandleEvent(*event);
		}

		window.clear(skyBlue);
		currentScreen.Draw(window);
		window.display();
	}

	return 0;
}
