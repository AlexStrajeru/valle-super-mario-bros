#include "Scenes/MainMenuScene.h"

#include <memory>

#include "Display/DisplayManager.h"
#include "Scenes/GameScene.h"
#include "Scenes/SceneManager.h"
#include "Scenes/SettingsScene.h"
#include "Widgets/MenuCommon.h"

namespace
{
	const sf::FloatRect LogoBounds({MenuContentLeft, 90.f}, {MenuPanelWidth - 2.f * MenuContentLeft, 160.f});
	const sf::Color HintColor(255, 255, 255, 170);

	// Order must match the labels passed to the menu list.
	enum class MainMenuOption
	{
		StartGame,
		Options,
		About,
		Quit
	};
} // namespace

MainMenuScene::MainMenuScene(SceneContext& sceneContext)
    : context(sceneContext), menuList(sceneContext.font, {"Start Game", "Options", "About", "Quit"},
                                      {MenuContentLeft, 330.f}, MenuPanelWidth - 2.f * MenuContentLeft),
      logo("VALL-E", LogoBounds), hint(sceneContext.font, "Arrow keys or mouse to navigate, Enter to select", 18,
                                       EAnchor::BottomLeft, {MenuContentLeft - UiCanvas::SafeMargin, 0.f})
{
	hint.SetColor(HintColor);
}

void MainMenuScene::HandleEvent(const sf::Event& event)
{
	if (const auto activatedIndex = menuList.HandleEvent(event, context.display.GetWindow()))
	{
		ActivateOption(*activatedIndex);
	}
}

void MainMenuScene::Update(float deltaSeconds)
{
	menuList.Update(deltaSeconds);
}

void MainMenuScene::Draw(sf::RenderTarget& target)
{
	target.setView(context.display.MakeUiView());
	const sf::Vector2f viewSize = target.getView().getSize();

	DrawMenuBackground(target);
	target.draw(logo);
	DrawSpritePlaceholder(target, context.font, {viewSize.x - 136.f, 16.f}, {120.f, 48.f}, "Profile");
	DrawSpritePlaceholder(target, context.font, {viewSize.x * 0.72f, viewSize.y - 300.f}, {120.f, 180.f}, "PLAYER");

	menuList.Draw(target);
	hint.Draw(target);
}

void MainMenuScene::ActivateOption(std::size_t index)
{
	// shortcut: About does nothing yet, wire it when its screen exists
	switch (static_cast<MainMenuOption>(index))
	{
	case MainMenuOption::StartGame:
		context.scenes.ReplaceTop(std::make_unique<GameScene>(context));
		break;
	case MainMenuOption::Options:
		context.scenes.Push(std::make_unique<SettingsScene>(context));
		break;
	case MainMenuOption::Quit:
		context.scenes.Clear();
		break;
	default:
		break;
	}
}
