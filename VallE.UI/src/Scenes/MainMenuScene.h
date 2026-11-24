#pragma once

#include <SFML/Graphics.hpp>

#include "Scenes/IScene.h"
#include "Scenes/SceneContext.h"
#include "Tiles/TileLogo.h"
#include "Widgets/CharacterSelector.h"
#include "Widgets/Label.h"
#include "Widgets/MenuList.h"

// The first screen (UC-02, UC-08): start the game, or open level select, profiles, settings or about.
// The character selector on the right chooses the active profile's character (Left/Right or the arrows).
class MainMenuScene : public IScene
{
public:
	explicit MainMenuScene(SceneContext& sceneContext);

	void HandleEvent(const sf::Event& event) override;
	void Update(float deltaSeconds) override;
	void Draw(sf::RenderTarget& target) override;

private:
	void ActivateOption(std::size_t index);
	void ChooseCharacter(std::size_t characterIndex);

	SceneContext& context;
	MenuList menuList;
	TileLogo logo;
	Label hint;
	Label profileLabel;
	CharacterSelector characterSelector;
};
