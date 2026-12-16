#pragma once

#include <SFML/Graphics.hpp>

#include "Commands/IMenuReceiver.h"
#include "Commands/MenuCommandInvoker.h"
#include "Scenes/IScene.h"
#include "Scenes/SceneContext.h"
#include "Tiles/TileLogo.h"
#include "Widgets/CharacterSelector.h"
#include "Widgets/Label.h"
#include "Widgets/MenuList.h"

// The first screen (UC-02, UC-08): start the game, or open level select, profiles, settings or about.
// The character selector on the right chooses the active profile's character (Left/Right or the arrows).
// The menu choices are Command objects executed through MenuCommandInvoker; the scene is their receiver.
class MainMenuScene : public IScene, private IMenuReceiver
{
public:
	explicit MainMenuScene(SceneContext& sceneContext);

	void HandleEvent(const sf::Event& event) override;
	void Update(float deltaSeconds) override;
	void Draw(sf::RenderTarget& target) override;

private:
	// IMenuReceiver
	void StartGame() override;
	void OpenLevelSelect() override;
	void OpenProfiles() override;
	void OpenSettings() override;
	void OpenAbout() override;
	void QuitGame() override;

	void ChooseCharacter(std::size_t characterIndex);

	SceneContext& context;
	MenuList menuList;
	TileLogo logo;
	Label hint;
	Label profileLabel;
	CharacterSelector characterSelector;
	MenuCommandInvoker menuCommands;
};
