#pragma once

#include <SFML/Graphics.hpp>

#include <memory>
#include <optional>

#include "Input/InputMapper.h"
#include "Rendering/Camera.h"
#include "Rendering/EntityRenderer.h"
#include "Scenes/IScene.h"
#include "Scenes/SceneContext.h"
#include "Tiles/TileAtlas.h"
#include "Tiles/TileMapRenderer.h"
#include "VallE/IGame.h"
#include "VallE/IGameObserver.h"
#include "Widgets/Label.h"

// The level being played. Owns the IGame, forwards the mapped input to it, follows the player with the camera
// and draws the tiles and the entities from the Logic queries. Observes the game for status changes: pausing
// pushes the pause overlay, the end of a level or of the run shows a message.
class GameScene : public IScene, private valle::IGameObserver
{
public:
	explicit GameScene(SceneContext& sceneContext);
	~GameScene() override;

	GameScene(const GameScene&) = delete;
	GameScene& operator=(const GameScene&) = delete;

	void HandleEvent(const sf::Event& event) override;
	void Update(float deltaSeconds) override;
	void Draw(sf::RenderTarget& target) override;
	void OnCovered() override;

private:
	// IGameObserver
	void OnStatusChanged(valle::EGameStatus newStatus) override;

	void HandleEndOfLevelKey(const sf::Event& event);
	void ForwardInput(const InputChange& change);
	void ReleaseAllInput();
	void RebuildTilesIfNeeded();
	void DrawWorld(sf::RenderTarget& target);
	void DrawStatusMessage(sf::RenderTarget& target);
	void ReturnToMainMenu();

	SceneContext& context;
	std::unique_ptr<valle::IGame> game;
	Camera camera;
	EntityRenderer entityRenderer;
	// Generated at the on-screen tile size; rebuilt when that size changes (resize, fullscreen).
	std::unique_ptr<TileAtlas> tileAtlas;
	std::optional<TileMapRenderer> tileMap;
	bool areTilesStale = true;
	Label statusLabel;
};
