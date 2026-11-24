#include "Scenes/GameScene.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

#include "Display/DisplayManager.h"
#include "Scenes/MainMenuScene.h"
#include "Scenes/PauseScene.h"
#include "Scenes/SceneManager.h"
#include "Sprites/CharacterSkins.h"
#include "Widgets/MenuCommon.h"

namespace
{
	const sf::Color MessageBandColor(0, 0, 0, 150);
	// An invincible player is hidden this many times per second.
	constexpr float InvincibilityBlinkRate = 10.f;

	std::vector<std::string> CollectLevelPaths(const valle::ILevelCatalog& levels, std::size_t firstLevelIndex)
	{
		std::vector<std::string> paths;
		for (std::size_t index = firstLevelIndex; index < levels.GetLevelCount(); ++index)
		{
			paths.push_back(levels.GetLevelPath(index));
		}
		return paths;
	}
} // namespace

GameScene::GameScene(SceneContext& sceneContext, std::size_t firstLevel)
    : context(sceneContext), firstLevelIndex(firstLevel),
      game(valle::IGame::Produce(CollectLevelPaths(sceneContext.levels, firstLevel))),
      entityRenderer(CharacterSkins::GetActiveCharacter(sceneContext.profiles)),
      statusLabel(sceneContext.font, "", 40, EAnchor::Center), hud(sceneContext.font, *game),
      audio(sceneContext.audio, *game), effects(sceneContext.font, *game)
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
	elapsedSeconds += deltaSeconds;
	game->Update(deltaSeconds);
	effects.Update(deltaSeconds);
	const valle::IEntity& player = game->GetPlayer().AsEntity();
	playerAnimation.Update(game->GetPlayer().GetAction(), game->GetPlayer().GetForm(), player.GetX(), deltaSeconds);
	const valle::ILevel& level = game->GetLevel();
	camera.Follow(player.GetX() + player.GetWidth() / 2.f, static_cast<float>(level.GetWidth()),
	              static_cast<float>(level.GetHeight()), context.display.GetLayout());
}

void GameScene::Draw(sf::RenderTarget& target)
{
	DrawWorld(target);
	target.setView(context.display.MakeUiView());
	hud.Draw(target);
	DrawStatusMessage(target);
}

void GameScene::OnCovered()
{
	ReleaseAllInput();
}

void GameScene::OnLevelStarted()
{
	playerAnimation.Reset();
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
		RecordProgress(newStatus == valle::EGameStatus::LevelCompleted);
		break;
	}
}

void GameScene::RecordProgress(bool isLevelCompleted)
{
	if (isLevelCompleted)
	{
		context.profiles.RecordLevelCompleted(static_cast<int>(firstLevelIndex + game->GetLevelIndex()));
	}
	context.profiles.RecordScore(game->GetScore());
	try
	{
		context.profiles.Save();
		hasSaveFailed = false;
	}
	catch (const std::runtime_error&)
	{
		// Shown with the end-of-level message; the progress stays in memory and is saved with the next change.
		hasSaveFailed = true;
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
	const bool isPlayerBlinkedOut =
	    game->GetPlayer().IsInvincible() && static_cast<int>(elapsedSeconds * InvincibilityBlinkRate * 2.f) % 2 == 1;
	for (const valle::IEntity* entity : game->GetEntities())
	{
		if (entity->GetType() != valle::EEntityType::Player)
		{
			entityRenderer.Draw(target, *entity, *tileAtlas);
		}
		else if (!isPlayerBlinkedOut)
		{
			entityRenderer.DrawPlayer(target, game->GetPlayer(), playerAnimation.GetPose());
		}
	}
	effects.Draw(target);
}

void GameScene::DrawStatusMessage(sf::RenderTarget& target)
{
	std::string message;
	switch (game->GetStatus())
	{
	case valle::EGameStatus::LevelCompleted:
		message = game->HasNextLevel() ? "Level complete!  Enter: next level   Esc: main menu"
		                               : "Level complete!  Enter: main menu";
		break;
	case valle::EGameStatus::GameOver:
		message = "Game over.  Enter: try again   Esc: main menu";
		break;
	default:
		return;
	}
	statusLabel.SetText(hasSaveFailed ? message + "   (progress not saved)" : message);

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
