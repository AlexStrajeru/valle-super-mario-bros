#include <SFML/Graphics.hpp>

#include <algorithm>
#include <memory>
#include <string>
#include <utility>

#include "MainMenuScreen.h"
#include "MenuCommon.h"
#include "VallE/Version.h"

namespace
{
	// Screens are laid out for a view 1080 units tall; its width follows the window's aspect ratio.
	constexpr float ViewHeight = 1080.f;
	// Outside this range the layout would be cramped or stretched, so black bars fill the rest of the window.
	constexpr float MinAspectRatio = 4.f / 3.f;
	constexpr float MaxAspectRatio = 21.f / 9.f;

	sf::View MakeView(sf::Vector2u windowSize)
	{
		const float windowAspect = static_cast<float>(windowSize.x) / static_cast<float>(std::max(1u, windowSize.y));
		const float viewAspect = std::clamp(windowAspect, MinAspectRatio, MaxAspectRatio);
		sf::View view(sf::FloatRect({0.f, 0.f}, {ViewHeight * viewAspect, ViewHeight}));

		// Share of the window the view covers, centred; the uncovered part becomes the black bars.
		const sf::Vector2f viewportSize = windowAspect > viewAspect ? sf::Vector2f(viewAspect / windowAspect, 1.f)
		                                                            : sf::Vector2f(1.f, windowAspect / viewAspect);
		view.setViewport(sf::FloatRect((sf::Vector2f(1.f, 1.f) - viewportSize) / 2.f, viewportSize));
		return view;
	}

	// 16:9 window at three quarters of the desktop height, so it fits on any monitor.
	sf::VideoMode MakeWindowedVideoMode()
	{
		const sf::Vector2u desktopSize = sf::VideoMode::getDesktopMode().size;
		const unsigned int height = desktopSize.y * 3 / 4;
		const unsigned int width = std::min(height * 16 / 9, desktopSize.x * 9 / 10);
		return sf::VideoMode({width, height});
	}
} // namespace

int main()
{
	const std::string windowTitle = std::string("Vall-E - Super Mario Bros v") + valle::GetVersion();

	const sf::VideoMode windowedVideoMode = MakeWindowedVideoMode();
	bool isFullscreen = false;

	sf::RenderWindow window(windowedVideoMode, windowTitle);
	window.setFramerateLimit(60);
	window.setView(MakeView(window.getSize()));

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

			if (const auto* resized = event->getIf<sf::Event::Resized>())
			{
				window.setView(MakeView(resized->size));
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
					window.create(isFullscreen ? sf::VideoMode::getDesktopMode() : windowedVideoMode, windowTitle,
						isFullscreen ? sf::State::Fullscreen : sf::State::Windowed);
					window.setFramerateLimit(60);
					window.setView(MakeView(window.getSize()));
				}
			}
		}

		currentScreen->Update(frameClock.restart().asSeconds());

		// The clear colour shows only in the bars; the sky covers exactly the view.
		window.clear(sf::Color::Black);
		sf::RectangleShape sky(window.getView().getSize());
		sky.setFillColor(skyBlue);
		window.draw(sky);
		currentScreen->Draw(window);
		window.display();
	}

	return 0;
}
