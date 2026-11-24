#include "Scenes/SettingsScene.h"

#include <memory>

#include "Audio/AudioPlayer.h"
#include "Display/DisplayManager.h"
#include "Scenes/ControlsScene.h"
#include "Scenes/SceneManager.h"

namespace
{
	constexpr int VolumeStep = 10;
	const std::string Description = "Changes apply at once and are saved";

	// Order must match MakeSettings; Controls and Back follow the settings.
	enum class ESetting
	{
		MusicVolume,
		SoundEffects,
		Fullscreen,
		ShowFps
	};

	std::vector<std::string> MakeVolumeChoices()
	{
		std::vector<std::string> choices;
		for (int percent = 0; percent <= valle::IPreferences::MaxVolume; percent += VolumeStep)
		{
			choices.push_back(std::to_string(percent) + "%");
		}
		return choices;
	}

	std::size_t ToVolumeChoice(int volume)
	{
		return static_cast<std::size_t>((volume + VolumeStep / 2) / VolumeStep);
	}

	std::vector<SettingOption> MakeSettings(const valle::IPreferences& preferences, bool isFullscreen)
	{
		return {
		    {"Music Volume", MakeVolumeChoices(), ToVolumeChoice(preferences.GetMusicVolume())},
		    {"Sound Effects", MakeVolumeChoices(), ToVolumeChoice(preferences.GetEffectsVolume())},
		    {"Fullscreen", {"Off", "On"}, isFullscreen ? 1u : 0u},
		    {"Show FPS", {"Off", "On"}, preferences.IsFpsCounterVisible() ? 1u : 0u},
		};
	}

	std::vector<std::string> CollectLabels(const std::vector<SettingOption>& settings)
	{
		std::vector<std::string> labels;
		for (const SettingOption& setting : settings)
		{
			labels.push_back(setting.label);
		}
		labels.push_back("Controls");
		labels.push_back("Back");
		return labels;
	}
} // namespace

SettingsScene::SettingsScene(SceneContext& sceneContext)
    : MenuPageScene(sceneContext, "Settings",
                    CollectLabels(MakeSettings(sceneContext.preferences, sceneContext.display.IsFullscreen())),
                    "Left / Right to change, Enter to open, Esc to go back"),
      settings(MakeSettings(sceneContext.preferences, sceneContext.display.IsFullscreen()))
{
	SetStatus(Description);
	for (std::size_t index = 0; index < settings.size(); ++index)
	{
		ShowChoice(index);
	}
}

void SettingsScene::Update(float deltaSeconds)
{
	MenuPageScene::Update(deltaSeconds);
	// F11 works on this page too, so the shown value follows the window.
	const std::size_t fullscreen = static_cast<std::size_t>(ESetting::Fullscreen);
	const std::size_t shownChoice = context.display.IsFullscreen() ? 1u : 0u;
	if (settings[fullscreen].selectedChoice != shownChoice)
	{
		settings[fullscreen].selectedChoice = shownChoice;
		ShowChoice(fullscreen);
	}
}

void SettingsScene::OnRowActivated(std::size_t index)
{
	if (index < settings.size())
	{
		CycleSetting(index, true);
	}
	else if (index == settings.size())
	{
		context.scenes.Push(std::make_unique<ControlsScene>(context));
	}
	else
	{
		Close();
	}
}

bool SettingsScene::HandlePageEvent(const sf::Event& event)
{
	const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
	if (keyPressed == nullptr ||
	    (keyPressed->code != sf::Keyboard::Key::Left && keyPressed->code != sf::Keyboard::Key::Right))
	{
		return false;
	}
	CycleSetting(menuList.GetSelectedIndex(), keyPressed->code == sf::Keyboard::Key::Right);
	return true;
}

void SettingsScene::CycleSetting(std::size_t index, bool forward)
{
	if (index >= settings.size())
	{
		return;
	}
	SettingOption& setting = settings[index];
	const std::size_t choiceCount = setting.choices.size();
	setting.selectedChoice = (setting.selectedChoice + (forward ? 1 : choiceCount - 1)) % choiceCount;
	ShowChoice(index);
	ApplySetting(index);
	SetStatus(Description);
	TrySave([this] { context.preferences.Save(); });
}

void SettingsScene::ApplySetting(std::size_t index)
{
	const std::size_t choice = settings[index].selectedChoice;
	const int volume = static_cast<int>(choice) * VolumeStep;
	switch (static_cast<ESetting>(index))
	{
	case ESetting::MusicVolume:
		context.preferences.SetMusicVolume(volume);
		context.audio.SetMusicVolume(volume);
		break;
	case ESetting::SoundEffects:
		context.preferences.SetEffectsVolume(volume);
		context.audio.SetEffectsVolume(volume);
		// A sample, so the new level can be heard.
		context.audio.Play(ESound::Coin);
		break;
	case ESetting::Fullscreen:
		context.preferences.SetFullscreen(choice == 1);
		context.display.SetFullscreen(choice == 1);
		break;
	case ESetting::ShowFps:
		context.preferences.SetFpsCounterVisible(choice == 1);
		break;
	}
}

void SettingsScene::ShowChoice(std::size_t index)
{
	menuList.SetValue(index, settings[index].choices[settings[index].selectedChoice]);
}
