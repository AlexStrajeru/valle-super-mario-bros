#include "Scenes/SettingsScene.h"

#include "Display/DisplayManager.h"
#include "Scenes/SceneManager.h"
#include "Widgets/MenuCommon.h"

namespace
{
	const sf::Color HintColor(255, 255, 255, 170);

	// Order must match MakeDefaultSettings.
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
		for (int percent = 0; percent <= 100; percent += 10)
		{
			choices.push_back(std::to_string(percent) + "%");
		}
		return choices;
	}

	std::vector<SettingOption> MakeDefaultSettings(bool isFullscreen)
	{
		return {
		    {"Music Volume", MakeVolumeChoices(), 8},
		    {"Sound Effects", MakeVolumeChoices(), 8},
		    {"Fullscreen", {"Off", "On"}, isFullscreen ? 1u : 0u},
		    {"Show FPS", {"Off", "On"}, 0},
		};
	}

	// The last row is always Back.
	std::vector<std::string> CollectLabels(const std::vector<SettingOption>& settings)
	{
		std::vector<std::string> labels;
		for (const SettingOption& setting : settings)
		{
			labels.push_back(setting.label);
		}
		labels.push_back("Back");
		return labels;
	}
} // namespace

SettingsScene::SettingsScene(SceneContext& sceneContext)
    : context(sceneContext), settings(MakeDefaultSettings(sceneContext.display.IsFullscreen())),
      menuList(sceneContext.font, CollectLabels(settings), {MenuContentLeft, 330.f},
               MenuPanelWidth - 2.f * MenuContentLeft),
      hint(sceneContext.font, "Left / Right to change, Esc to go back", 18, EAnchor::BottomLeft,
           {MenuContentLeft - UiCanvas::SafeMargin, 0.f})
{
	hint.SetColor(HintColor);
	for (std::size_t index = 0; index < settings.size(); ++index)
	{
		menuList.SetValue(index, settings[index].choices[settings[index].selectedChoice]);
	}
}

void SettingsScene::HandleEvent(const sf::Event& event)
{
	if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
	{
		if (keyPressed->code == sf::Keyboard::Key::Escape)
		{
			context.scenes.Pop();
			return;
		}
		if (keyPressed->code == sf::Keyboard::Key::Left || keyPressed->code == sf::Keyboard::Key::Right)
		{
			CycleSetting(menuList.GetSelectedIndex(), keyPressed->code == sf::Keyboard::Key::Right);
			return;
		}
	}

	if (const auto activatedIndex = menuList.HandleEvent(event, context.display.GetWindow()))
	{
		if (*activatedIndex == settings.size())
		{
			context.scenes.Pop();
		}
		else
		{
			CycleSetting(*activatedIndex, true);
		}
	}
}

void SettingsScene::Update(float deltaSeconds)
{
	menuList.Update(deltaSeconds);
}

void SettingsScene::Draw(sf::RenderTarget& target)
{
	target.setView(context.display.MakeUiView());
	DrawMenuBackground(target);

	sf::Text title(context.font, "Settings", 64);
	title.setPosition({MenuContentLeft, 110.f});
	target.draw(title);

	sf::Text subtitle(context.font, "Fullscreen applies now; volume and FPS are not applied yet", 20);
	subtitle.setPosition({MenuContentLeft + 4.f, 200.f});
	subtitle.setFillColor(HintColor);
	target.draw(subtitle);

	menuList.Draw(target);
	hint.Draw(target);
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
	menuList.SetValue(index, setting.choices[setting.selectedChoice]);
	ApplySetting(index);
}

void SettingsScene::ApplySetting(std::size_t index)
{
	if (static_cast<ESetting>(index) == ESetting::Fullscreen)
	{
		context.display.SetFullscreen(settings[index].selectedChoice == 1);
	}
}
