#include "App/Application.h"

#include <memory>

#include "Scenes/MainMenuScene.h"

Application::Application()
    : m_display("Vall-E - Super Mario Bros"), m_context{m_display, m_assets, m_input, m_scenes, m_assets.GetMenuFont()}
{
	m_scenes.Push(std::make_unique<MainMenuScene>(m_context));
	m_scenes.ApplyPendingChanges();
}

void Application::Run()
{
	sf::RenderWindow& window = m_display.GetWindow();
	sf::Clock frameClock;

	while (window.isOpen() && !m_scenes.IsEmpty())
	{
		// Events are handled in UI canvas units, whatever view the last scene drew with.
		window.setView(m_display.MakeUiView());
		while (const std::optional event = window.pollEvent())
		{
			m_display.HandleEvent(*event);
			m_scenes.HandleEvent(*event);
			m_scenes.ApplyPendingChanges();
		}

		m_scenes.Update(frameClock.restart().asSeconds());
		m_scenes.ApplyPendingChanges();
		if (m_scenes.IsEmpty())
		{
			break;
		}

		// The clear colour only shows in the black bars outside the viewport.
		window.clear(sf::Color::Black);
		m_scenes.Draw(window);
		window.display();
	}
}
