#include "Scenes/GameScene.h"

#include <algorithm>
#include <cmath>

#include "Assets/AssetManager.h"
#include "Display/DisplayManager.h"
#include "Scenes/MainMenuScene.h"
#include "Scenes/PauseScene.h"
#include "Scenes/SceneManager.h"
#include "Widgets/MenuCommon.h"

namespace
{
	const sf::Color MessageBandColor(0, 0, 0, 150);
} // namespace

GameScene::GameScene(SceneContext& sceneContext)
    : context(sceneContext),
      game(valle::IGame::Produce({sceneContext.assets.Resolve(AssetManager::FirstLevelPath).string()})),
      statusLabel(sceneContext.font, "", 40, EAnchor::Center)
{
	game->AddObserver(this);
}

GameScene::~GameScene()
{
	game->RemoveObserver(this);
}

void GameScene::HandleEvent(const sf::Event& event)
{
	const valle::EGameStatus status = game->GetStatus();
	if (status == valle::EGameStatus::LevelCompleted || status == valle::EGameStatus::GameOver)
	{
		HandleEndOfLevelKey(event);
		return;
	}
	if (event.is<sf::Event::FocusLost>())
	{
		ReleaseAllInput();
		return;
	}
	if (const std::optional<InputChange> change = context.input.HandleEvent(event))
	{
		ForwardInput(*change);
	}
}

void GameScene::Update(float deltaSeconds)
{
	game->Update(deltaSeconds);
	const valle::IEntity& player = game->GetPlayer().AsEntity();
	const valle::ILevel& level = game->GetLevel();
	camera.Follow(player.GetX() + player.GetWidth() / 2.f, static_cast<float>(level.GetWidth()),
	              static_cast<float>(level.GetHeight()), context.display.GetLayout());
}

void GameScene::Draw(sf::RenderTarget& target)
{
	DrawWorld(target);
	target.setView(context.display.MakeUiView());
	DrawStatusMessage(target);
}

void GameScene::OnCovered()
{
	ReleaseAllInput();
}

void GameScene::OnStatusChanged(valle::EGameStatus newStatus)
{
	switch (newStatus)
	{
	case valle::EGameStatus::Paused:
		context.scenes.Push(std::make_unique<PauseScene>(context, *game));
		break;
	case valle::EGameStatus::Running:
		// A restart or the next level brings new tiles.
		areTilesStale = true;
		break;
	case valle::EGameStatus::LevelCompleted:
	case valle::EGameStatus::GameOver:
		ReleaseAllInput();
		break;
	}
}

void GameScene::HandleEndOfLevelKey(const sf::Event& event)
{
	const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
	if (keyPressed == nullptr)
	{
		return;
	}
	if (keyPressed->code == sf::Keyboard::Key::Escape)
	{
		ReturnToMainMenu();
	}
	else if (keyPressed->code == sf::Keyboard::Key::Enter)
	{
		if (game->GetStatus() == valle::EGameStatus::GameOver)
		{
			game->Restart();
		}
		else if (game->HasNextLevel())
		{
			game->StartNextLevel();
		}
		else
		{
			ReturnToMainMenu();
		}
	}
}

void GameScene::ForwardInput(const InputChange& change)
{
	if (change.isPressed)
	{
		game->PressAction(change.action);
	}
	else
	{
		game->ReleaseAction(change.action);
	}
}

void GameScene::ReleaseAllInput()
{
	for (const InputChange& release : context.input.ReleaseAll())
	{
		ForwardInput(release);
	}
}

void GameScene::RebuildTilesIfNeeded()
{
	const unsigned int tileSize =
	    std::max(1u, static_cast<unsigned int>(std::lround(context.display.GetLayout().GetPixelsPerTile())));
	if (!tileAtlas || tileAtlas->GetTileSize() != tileSize)
	{
		tileMap.reset();
		tileAtlas = std::make_unique<TileAtlas>(tileSize);
		areTilesStale = true;
	}
	if (areTilesStale)
	{
		tileMap.emplace(TileMapRenderer::FromLevel(*tileAtlas, game->GetLevel()));
		// The map is built in atlas pixels; scale it back to one unit per tile.
		const float scale = 1.f / static_cast<float>(tileSize);
		tileMap->setScale({scale, scale});
		areTilesStale = false;
	}
}

void GameScene::DrawWorld(sf::RenderTarget& target)
{
	RebuildTilesIfNeeded();
	const sf::View worldView = context.display.MakeWorldView(camera.GetLeft(), camera.GetTop());
	target.setView(worldView);

	sf::RectangleShape sky(worldView.getSize());
	sky.setPosition({camera.GetLeft(), camera.GetTop()});
	sky.setFillColor(SkyColor);
	target.draw(sky);

	target.draw(*tileMap);
	for (const valle::IEntity* entity : game->GetEntities())
	{
		entityRenderer.Draw(target, *entity, *tileAtlas);
	}
}

void GameScene::DrawStatusMessage(sf::RenderTarget& target)
{
	switch (game->GetStatus())
	{
	case valle::EGameStatus::LevelCompleted:
		statusLabel.SetText(game->HasNextLevel() ? "Level complete!  Enter: next level   Esc: main menu"
		                                         : "Level complete!  Enter: main menu");
		break;
	case valle::EGameStatus::GameOver:
		statusLabel.SetText("Game over.  Enter: try again   Esc: main menu");
		break;
	default:
		return;
	}

	const sf::Vector2f canvasSize = target.getView().getSize();
	sf::RectangleShape band({canvasSize.x, 140.f});
	band.setPosition({0.f, (canvasSize.y - band.getSize().y) / 2.f});
	band.setFillColor(MessageBandColor);
	target.draw(band);
	statusLabel.Draw(target);
}

void GameScene::ReturnToMainMenu()
{
	context.scenes.ResetTo(std::make_unique<MainMenuScene>(context));
}
