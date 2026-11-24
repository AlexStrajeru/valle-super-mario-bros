#pragma once

#include <SFML/Graphics.hpp>

// One screen of the game: main menu, settings, the level itself, the pause overlay, ...
// UI-internal interface (not part of the Logic API). Scenes live on the SceneManager's stack; only the top
// scene receives events and updates.
class IScene
{
public:
	virtual ~IScene() = default;

	// Events arrive with the UI view set on the window, so mouse positions map to UI canvas units.
	virtual void HandleEvent(const sf::Event& event) = 0;
	virtual void Update(float deltaSeconds) = 0;
	// Each scene sets the views it draws with (UI view, world view).
	virtual void Draw(sf::RenderTarget& target) = 0;

	// True when the scene below stays visible underneath (the pause overlay over the level).
	virtual bool IsOverlay() const
	{
		return false;
	}

	// Another scene was pushed on top: it now gets the input, so anything held must be let go.
	virtual void OnCovered() {}
};
