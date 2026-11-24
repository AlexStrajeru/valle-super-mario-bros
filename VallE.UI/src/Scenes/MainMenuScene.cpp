#include "Scenes/MainMenuScene.h"

#include <memory>

#include "Audio/AudioPlayer.h"
#include "Display/DisplayManager.h"
#include "Scenes/AboutScene.h"
#include "Scenes/GameScene.h"
#include "Scenes/LevelSelectScene.h"
#include "Scenes/ProfilesScene.h"
#include "Scenes/SceneManager.h"
#include "Scenes/SettingsScene.h"
#include "Widgets/MenuCommon.h"

namespace
{
	const sf::FloatRect LogoBounds({MenuContentLeft, 90.f}, {MenuPanelWidth - 2.f * MenuContentLeft, 160.f});
	const sf::Color HintColor(255, 255, 255, 170);
	// Left of the Profile placeholder in the top-right corner, level with it.
	const sf::Vector2f ProfileLabelOffset(-110.f, -12.f);

	// Order must match the labels passed to the menu list.
	enum class MainMenuOption
	{
		StartGame,
		SelectLevel,
		Profiles,
		Options,
		About,
		Quit
	};

	std::string DescribeActiveProfile(const valle::IProfileManager& profiles)
	{
		const std::optional<std::size_t> active = profiles.GetActiveProfileIndex();
		return active ? profiles.GetProfile(*active).GetName() : "No profile";
	}
} // namespace

MainMenuScene::MainMenuScene(SceneContext& sceneContext)
    : context(sceneContext),
      menuList(sceneContext.font, {"Start Game", "Select Level", "Profiles", "Options", "About", "Quit"},
               {MenuContentLeft, 300.f}, MenuPanelWidth - 2.f * MenuContentLeft),
      logo("VALL-E", LogoBounds), hint(sceneContext.font, "Arrow keys or mouse to navigate, Enter to select", 18,
                                       EAnchor::BottomLeft, {MenuContentLeft - UiCanvas::SafeMargin, 0.f}),
      profileLabel(sceneContext.font, "", 24, EAnchor::TopRight, ProfileLabelOffset)
{
	hint.SetColor(HintColor);
	context.audio.PlayMusic();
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
	// The profiles page sits on top of this scene, so the name is read again after it closes.
	profileLabel.SetText(DescribeActiveProfile(context.profiles));
}

void MainMenuScene::Draw(sf::RenderTarget& target)
{
	target.setView(context.display.MakeUiView());
	const sf::Vector2f viewSize = target.getView().getSize();

	DrawMenuBackground(target);
	target.draw(logo);
	DrawSpritePlaceholder(target, context.font, {viewSize.x - 136.f, 16.f}, {120.f, 48.f}, "Profile");
	profileLabel.Draw(target);
	DrawSpritePlaceholder(target, context.font, {viewSize.x * 0.72f, viewSize.y - 300.f}, {120.f, 180.f}, "PLAYER");

	menuList.Draw(target);
	hint.Draw(target);
}

void MainMenuScene::ActivateOption(std::size_t index)
{
	switch (static_cast<MainMenuOption>(index))
	{
	case MainMenuOption::StartGame:
		// Level select explains an empty catalog; here there is nothing to start.
		if (context.levels.GetLevelCount() > 0)
		{
			context.scenes.ReplaceTop(std::make_unique<GameScene>(context, 0));
		}
		break;
	case MainMenuOption::SelectLevel:
		context.scenes.Push(std::make_unique<LevelSelectScene>(context));
		break;
	case MainMenuOption::Profiles:
		context.scenes.Push(std::make_unique<ProfilesScene>(context));
		break;
	case MainMenuOption::Options:
		context.scenes.Push(std::make_unique<SettingsScene>(context));
		break;
	case MainMenuOption::About:
		context.scenes.Push(std::make_unique<AboutScene>(context));
		break;
	case MainMenuOption::Quit:
		context.scenes.Clear();
		break;
	}
}
