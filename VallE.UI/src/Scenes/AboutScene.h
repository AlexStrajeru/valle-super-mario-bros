#pragma once

#include "Scenes/MenuPageScene.h"

// About page: what the game is and who made it.
class AboutScene : public MenuPageScene
{
public:
	explicit AboutScene(SceneContext& sceneContext);

private:
	void OnRowActivated(std::size_t index) override;
	void DrawPage(sf::RenderTarget& target) override;
};
