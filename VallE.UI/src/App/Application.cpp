#include "App/Application.h"

#include <cstdlib>
#include <filesystem>
#include <memory>
#include <stdexcept>
#include <string>

#include "Scenes/MainMenuScene.h"

namespace
{
	constexpr const char* DefaultProfileName = "Player 1";
	// The FPS counter shows the average over this many seconds, so it is readable.
	constexpr float FpsSampleDuration = 0.5f;

	// %APPDATA%\VallE: never inside the repository or next to the executable (implementation plan, section 9.5).
	std::filesystem::path GetSaveDirectory()
	{
		wchar_t* appData = nullptr;
		std::size_t length = 0;
		std::filesystem::path directory = std::filesystem::current_path();
		if (_wdupenv_s(&appData, &length, L"APPDATA") == 0 && appData != nullptr)
		{
			directory = appData;
		}
		std::free(appData);
		return directory / "VallE";
	}

	// A first start gets one profile, so progress is recorded from the first level on.
	void EnsureActiveProfile(valle::IProfileManager& profiles)
	{
		if (profiles.GetProfileCount() == 0)
		{
			profiles.CreateProfile(DefaultProfileName);
			try
			{
				profiles.Save();
			}
			catch (const std::runtime_error&)
			{
				// Kept in memory; the profiles page reports the failure on the player's next change.
			}
		}
		else if (!profiles.GetActiveProfileIndex())
		{
			profiles.SelectProfile(0);
		}
	}
} // namespace

Application::Application()
    : m_preferences(valle::IPreferences::Produce(GetSaveDirectory() / "preferences.txt")),
      m_profiles(valle::IProfileManager::Produce(GetSaveDirectory() / "profiles.txt")),
      m_levels(valle::ILevelCatalog::Produce(m_assets.Resolve(AssetManager::LevelsDirectory))),
      m_display("Vall-E - Super Mario Bros", m_preferences->IsFullscreen()),
      m_audio(m_preferences->GetMusicVolume(), m_preferences->GetEffectsVolume()),
      m_context{m_display,   m_assets,  m_input,
                m_scenes,    m_audio,   *m_preferences,
                *m_profiles, *m_levels, m_assets.GetMenuFont()},
      m_fpsLabel(m_context.font, "", 22, EAnchor::BottomRight)
{
	m_input.LoadFrom(*m_preferences);
	EnsureActiveProfile(*m_profiles);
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
		SaveFullscreenIfChanged();

		const float frameSeconds = frameClock.restart().asSeconds();
		m_scenes.Update(frameSeconds);
		m_scenes.ApplyPendingChanges();
		if (m_scenes.IsEmpty())
		{
			break;
		}

		// The clear colour only shows in the black bars outside the viewport.
		window.clear(sf::Color::Black);
		m_scenes.Draw(window);
		UpdateFpsCounter(frameSeconds);
		if (m_preferences->IsFpsCounterVisible())
		{
			window.setView(m_display.MakeUiView());
			m_fpsLabel.Draw(window);
		}
		window.display();
	}
}

void Application::SaveFullscreenIfChanged()
{
	if (m_display.IsFullscreen() == m_preferences->IsFullscreen())
	{
		return;
	}
	m_preferences->SetFullscreen(m_display.IsFullscreen());
	try
	{
		m_preferences->Save();
	}
	catch (const std::runtime_error&)
	{
		// The settings page reports save failures; the window mode itself already changed.
	}
}

void Application::UpdateFpsCounter(float frameSeconds)
{
	m_fpsSampleSeconds += frameSeconds;
	++m_fpsSampleFrames;
	if (m_fpsSampleSeconds >= FpsSampleDuration)
	{
		m_fpsLabel.SetText(
		    std::to_string(static_cast<int>(static_cast<float>(m_fpsSampleFrames) / m_fpsSampleSeconds + 0.5f)) +
		    " FPS");
		m_fpsSampleSeconds = 0.f;
		m_fpsSampleFrames = 0;
	}
}
