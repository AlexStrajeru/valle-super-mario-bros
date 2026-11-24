#pragma once

#include <SFML/Graphics.hpp>

#include "Scenes/IScene.h"
#include "Scenes/SceneContext.h"
#include "VallE/IGame.h"
#include "Widgets/Label.h"
#include "Widgets/MenuList.h"

// Overlay pushed by GameScene when the game reports Paused (UC-19). The level stays visible underneath.
// Resuming goes through the logic (PressAction(Pause)), so the game decides when it runs again.
class PauseScene : public IScene
{
public:
	// The game belongs to the GameScene below, which outlives this overlay.
	PauseScene(SceneContext& sceneContext, valle::IGame& pausedGame);

	void HandleEvent(const sf::Event& event) override;
	void Update(float deltaSeconds) override;
	void Draw(sf::RenderTarget& target) override;
	bool IsOverlay() const override;

private:
	void ActivateOption(std::size_t index);
	void Resume();

	SceneContext& context;
	valle::IGame& game;
	MenuList menuList;
	Label title;
};
