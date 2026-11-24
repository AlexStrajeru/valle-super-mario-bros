#pragma once

#include <SFML/Graphics.hpp>

#include <string>
#include <vector>

#include "Scenes/IScene.h"
#include "Scenes/SceneContext.h"
#include "Widgets/Label.h"
#include "Widgets/MenuList.h"

struct SettingOption
{
	std::string label;
	std::vector<std::string> choices;
	std::size_t selectedChoice;
};

// Settings page, pushed over the main menu and popped by Back or Escape.
// Fullscreen is applied at once; volume and the FPS counter are only displayed until audio and persistence
// arrive (Phase 3).
class SettingsScene : public IScene
{
public:
	explicit SettingsScene(SceneContext& sceneContext);

	void HandleEvent(const sf::Event& event) override;
	void Update(float deltaSeconds) override;
	void Draw(sf::RenderTarget& target) override;

private:
	void CycleSetting(std::size_t index, bool forward);
	void ApplySetting(std::size_t index);

	SceneContext& context;
	std::vector<SettingOption> settings;
	MenuList menuList;
	Label hint;
};
