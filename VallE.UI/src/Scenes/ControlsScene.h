#pragma once

#include <optional>

#include "Scenes/MenuPageScene.h"

// Key bindings page (UC-07), pushed over the settings. Enter on an action waits for the next key, which becomes
// that action's only key (taken away from any other action); the bindings are saved in the preferences.
class ControlsScene : public MenuPageScene
{
public:
	explicit ControlsScene(SceneContext& sceneContext);

private:
	void OnRowActivated(std::size_t index) override;
	// While waiting for a key, every key press goes to the rebinding.
	bool HandlePageEvent(const sf::Event& event) override;

	void Rebind(sf::Keyboard::Key key);
	void SaveBindings(const std::string& status);
	void ShowBindings();

	// Index of the action waiting for its new key.
	std::optional<std::size_t> m_capturingIndex;
};
