#include "SettingsScreen.h"

#include "MainMenuScreen.h"
#include "MenuCommon.h"

namespace
{
	std::vector<std::string> MakeVolumeChoices()
	{
		std::vector<std::string> choices;
		for (int percent = 0; percent <= 100; percent += 10)
		{
			choices.push_back(std::to_string(percent) + "%");
		}
		return choices;
	}

	std::vector<SettingOption> MakeDefaultSettings()
	{
		return {
			{"Music Volume", MakeVolumeChoices(), 8},
			{"Sound Effects", MakeVolumeChoices(), 8},
			{"Fullscreen", {"Off", "On"}, 0},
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
}

SettingsScreen::SettingsScreen(sf::RenderWindow& renderWindow, const sf::Font& menuFont, ScreenChanger screenChanger)
	: window(renderWindow), font(menuFont), changeScreen(std::move(screenChanger)), settings(MakeDefaultSettings()),
	  menuList(menuFont, CollectLabels(settings), {MenuContentLeft, 330.f}, MenuPanelWidth - 2.f * MenuContentLeft)
{
	for (std::size_t index = 0; index < settings.size(); ++index)
	{
		menuList.SetValue(index, settings[index].choices[settings[index].selectedChoice]);
	}
}

void SettingsScreen::HandleEvent(const sf::Event& event)
{
	if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
	{
		if (keyPressed->code == sf::Keyboard::Key::Escape)
		{
			ReturnToMainMenu();
			return;
		}
		if (keyPressed->code == sf::Keyboard::Key::Left || keyPressed->code == sf::Keyboard::Key::Right)
		{
			CycleSetting(menuList.GetSelectedIndex(), keyPressed->code == sf::Keyboard::Key::Right);
			return;
		}
	}

	if (const auto activatedIndex = menuList.HandleEvent(event, window))
	{
		if (*activatedIndex == settings.size())
		{
			ReturnToMainMenu();
		}
		else
		{
			CycleSetting(*activatedIndex, true);
		}
	}
}

void SettingsScreen::Update(float deltaSeconds)
{
	menuList.Update(deltaSeconds);
}

void SettingsScreen::Draw(sf::RenderWindow& target)
{
	const sf::Vector2f viewSize = target.getView().getSize();

	DrawMenuBackground(target);

	sf::Text title(font, "Settings", 64);
	title.setPosition({MenuContentLeft, 110.f});
	target.draw(title);

	sf::Text subtitle(font, "Preview only, changes are not applied yet", 20);
	subtitle.setPosition({MenuContentLeft + 4.f, 200.f});
	subtitle.setFillColor(sf::Color(255, 255, 255, 170));
	target.draw(subtitle);

	menuList.Draw(target);

	sf::Text hint(font, "Left / Right to change, Esc to go back", 18);
	hint.setPosition({MenuContentLeft, viewSize.y - 60.f});
	hint.setFillColor(sf::Color(255, 255, 255, 170));
	target.draw(hint);
}

void SettingsScreen::CycleSetting(std::size_t index, bool forward)
{
	if (index >= settings.size())
	{
		return;
	}

	SettingOption& setting = settings[index];
	const std::size_t choiceCount = setting.choices.size();
	setting.selectedChoice = (setting.selectedChoice + (forward ? 1 : choiceCount - 1)) % choiceCount;
	menuList.SetValue(index, setting.choices[setting.selectedChoice]);
}

void SettingsScreen::ReturnToMainMenu()
{
	changeScreen(std::make_unique<MainMenuScreen>(window, font, changeScreen));
}
