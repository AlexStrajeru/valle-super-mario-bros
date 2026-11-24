#include "Scenes/PauseScene.h"

#include <memory>

#include "Display/DisplayManager.h"
#include "Input/InputMapper.h"
#include "Scenes/MainMenuScene.h"
#include "Scenes/SceneManager.h"

namespace
{
	constexpr float MenuWidth = 460.f;
	const sf::Color DimColor(0, 0, 0, 140);

	// Order must match the labels passed to the menu list.
	enum class PauseOption
	{
		Resume,
		Restart,
		MainMenu
	};

	sf::Vector2f GetMenuTopLeft(const DisplayManager& display)
	{
		return {(display.GetLayout().GetUiCanvasWidth() - MenuWidth) / 2.f, 440.f};
	}
} // namespace

PauseScene::PauseScene(SceneContext& sceneContext, valle::IGame& pausedGame)
    : context(sceneContext), game(pausedGame),
      menuList(sceneContext.font, {"Resume", "Restart", "Main Menu"}, GetMenuTopLeft(sceneContext.display), MenuWidth),
      title(sceneContext.font, "Paused", 64, EAnchor::TopCenter, {0.f, 240.f})
{
}

void PauseScene::HandleEvent(const sf::Event& event)
{
	if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
	{
		if (context.input.FindAction(keyPressed->code) == valle::EInputAction::Pause)
		{
			Resume();
			return;
		}
	}
	if (const auto activatedIndex = menuList.HandleEvent(event, context.display.GetWindow()))
	{
		ActivateOption(*activatedIndex);
	}
}

void PauseScene::Update(float deltaSeconds)
{
	menuList.Update(deltaSeconds);
}

void PauseScene::Draw(sf::RenderTarget& target)
{
	target.setView(context.display.MakeUiView());
	sf::RectangleShape dim(target.getView().getSize());
	dim.setFillColor(DimColor);
	target.draw(dim);

	title.Draw(target);
	menuList.Draw(target);
}

bool PauseScene::IsOverlay() const
{
	return true;
}

void PauseScene::ActivateOption(std::size_t index)
{
	switch (static_cast<PauseOption>(index))
	{
	case PauseOption::Resume:
		Resume();
		break;
	case PauseOption::Restart:
		game.Restart();
		context.scenes.Pop();
		break;
	case PauseOption::MainMenu:
		context.scenes.ResetTo(std::make_unique<MainMenuScene>(context));
		break;
	}
}

void PauseScene::Resume()
{
	game.PressAction(valle::EInputAction::Pause);
	context.scenes.Pop();
}
