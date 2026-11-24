#pragma once

#include <SFML/Graphics.hpp>

#include <functional>
#include <string>
#include <vector>

#include "Scenes/IScene.h"
#include "Scenes/SceneContext.h"
#include "Widgets/Label.h"
#include "Widgets/MenuList.h"

// Shared layout and behaviour of the pages opened from the main menu (settings, controls, profiles, level select,
// about): the menu background, a title, a status line under it, a menu list and a key hint at the bottom.
// Escape closes the page. Subclasses react to the rows and may take events first.
class MenuPageScene : public IScene
{
public:
	void HandleEvent(const sf::Event& event) override;
	void Update(float deltaSeconds) override;
	void Draw(sf::RenderTarget& target) override;

protected:
	static constexpr float DefaultListTop = 330.f;

	MenuPageScene(SceneContext& sceneContext, const std::string& title, std::vector<std::string> rowLabels,
	              const std::string& hint, float listTop = DefaultListTop);

	virtual void OnRowActivated(std::size_t index) = 0;
	// Sees every event before Escape and the menu list do; returns true when it used the event.
	virtual bool HandlePageEvent(const sf::Event& event);
	// Drawn after the list, in the UI view.
	virtual void DrawPage(sf::RenderTarget& target);

	void Close();
	// The line under the title: a description of the page, or the result of the last action.
	void SetStatus(const std::string& status, bool isError = false);
	// Runs the save; on failure the status line shows why. Returns whether it worked.
	bool TrySave(const std::function<void()>& save);

	SceneContext& context;
	MenuList menuList;

private:
	std::string m_title;
	sf::Text m_status;
	Label m_hint;
};
