#pragma once

#include <SFML/Graphics.hpp>

#include "VallE/ILevelCatalog.h"
#include "VallE/IPreferences.h"
#include "VallE/IProfileManager.h"

class AssetManager;
class AudioPlayer;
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
	AudioPlayer& audio;
	valle::IPreferences& preferences;
	valle::IProfileManager& profiles;
	const valle::ILevelCatalog& levels;
	const sf::Font& font;
};
