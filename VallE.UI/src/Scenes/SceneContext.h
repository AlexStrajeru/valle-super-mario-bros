#pragma once

#include <SFML/Graphics.hpp>

class AssetManager;
class DisplayManager;
class InputMapper;
class SceneManager;

// The shared services of the application, handed to every scene. Owned by Application, which outlives
// every scene.
struct SceneContext
{
	DisplayManager& display;
	AssetManager& assets;
	InputMapper& input;
	SceneManager& scenes;
	const sf::Font& font;
};
