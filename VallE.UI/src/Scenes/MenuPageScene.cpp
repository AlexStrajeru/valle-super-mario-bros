#include "Scenes/MenuPageScene.h"

#include <stdexcept>

#include "Display/DisplayManager.h"
#include "Scenes/SceneManager.h"
#include "Widgets/MenuCommon.h"

namespace
{
	const sf::Color HintColor(255, 255, 255, 170);
	const sf::Color ErrorColor(255, 120, 100);
	constexpr unsigned int TitleSize = 64;
	constexpr unsigned int StatusSize = 20;
} // namespace

MenuPageScene::MenuPageScene(SceneContext& sceneContext, const std::string& title, std::vector<std::string> rowLabels,
                             const std::string& hint, float listTop)
    : context(sceneContext), menuList(sceneContext.font, std::move(rowLabels), {MenuContentLeft, listTop},
                                      MenuPanelWidth - 2.f * MenuContentLeft),
      m_title(title), m_status(sceneContext.font, "", StatusSize),
      m_hint(sceneContext.font, hint, 18, EAnchor::BottomLeft, {MenuContentLeft - UiCanvas::SafeMargin, 0.f})
{
	m_status.setPosition({MenuContentLeft + 4.f, 200.f});
	m_status.setFillColor(HintColor);
	m_hint.SetColor(HintColor);
}

void MenuPageScene::HandleEvent(const sf::Event& event)
{
	if (HandlePageEvent(event))
	{
		return;
	}
	if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
	    keyPressed && keyPressed->code == sf::Keyboard::Key::Escape)
	{
		Close();
		return;
	}
	if (const auto activatedIndex = menuList.HandleEvent(event, context.display.GetWindow()))
	{
		OnRowActivated(*activatedIndex);
	}
}

void MenuPageScene::Update(float deltaSeconds)
{
	menuList.Update(deltaSeconds);
}

void MenuPageScene::Draw(sf::RenderTarget& target)
{
	target.setView(context.display.MakeUiView());
	DrawMenuBackground(target);

	sf::Text title(context.font, m_title, TitleSize);
	title.setPosition({MenuContentLeft, 110.f});
	target.draw(title);
	target.draw(m_status);

	menuList.Draw(target);
	m_hint.Draw(target);
	DrawPage(target);
}

bool MenuPageScene::HandlePageEvent(const sf::Event& /*event*/)
{
	return false;
}

void MenuPageScene::DrawPage(sf::RenderTarget& /*target*/) {}

void MenuPageScene::Close()
{
	context.scenes.Pop();
}

void MenuPageScene::SetStatus(const std::string& status, bool isError)
{
	m_status.setString(status);
	m_status.setFillColor(isError ? ErrorColor : HintColor);
}

bool MenuPageScene::TrySave(const std::function<void()>& save)
{
	try
	{
		save();
		return true;
	}
	catch (const std::runtime_error& error)
	{
		SetStatus(std::string("Could not save: ") + error.what(), true);
		return false;
	}
}
