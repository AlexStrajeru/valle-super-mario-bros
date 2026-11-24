#pragma once

#include <SFML/Graphics.hpp>

#include <string>
#include <vector>

#include "Scenes/MenuPageScene.h"

struct SettingOption
{
	std::string label;
	std::vector<std::string> choices;
	std::size_t selectedChoice;
};

// Settings page (UC-04 to UC-06), pushed over the main menu. Every change applies at once and is saved in the
// preferences; Controls opens the key bindings page (UC-07).
class SettingsScene : public MenuPageScene
{
public:
	explicit SettingsScene(SceneContext& sceneContext);

	void Update(float deltaSeconds) override;

private:
	void OnRowActivated(std::size_t index) override;
	bool HandlePageEvent(const sf::Event& event) override;

	void CycleSetting(std::size_t index, bool forward);
	void ApplySetting(std::size_t index);
	void ShowChoice(std::size_t index);

	std::vector<SettingOption> settings;
};
