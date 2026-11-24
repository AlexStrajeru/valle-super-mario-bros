#pragma once

#include <memory>

#include "Assets/AssetManager.h"
#include "Audio/AudioPlayer.h"
#include "Display/DisplayManager.h"
#include "Input/InputMapper.h"
#include "Scenes/SceneContext.h"
#include "Scenes/SceneManager.h"
#include "VallE/ILevelCatalog.h"
#include "VallE/IPreferences.h"
#include "VallE/IProfileManager.h"
#include "Widgets/Label.h"

// Owns the window, the scene stack and the shared services, and runs the frame loop
// (implementation plan, section 4.4):
//
//   poll events -> DisplayManager (close, resize, fullscreen), then the top scene
//   update      -> the top scene (the game scene advances the logic in fixed steps)
//   draw        -> world view, then UI view, then the FPS counter; vsync paces the loop
//
// The preferences and profiles are read from %APPDATA%\VallE at start-up (implementation plan, section 9.5).
class Application
{
public:
	Application();

	// Returns when the window is closed or the last scene is gone.
	void Run();

private:
	// F11 changes the window mode outside the settings page; the preferences follow it.
	void SaveFullscreenIfChanged();
	void UpdateFpsCounter(float frameSeconds);

	// Declaration order is construction order: the context refers to everything above it.
	AssetManager m_assets;
	std::unique_ptr<valle::IPreferences> m_preferences;
	std::unique_ptr<valle::IProfileManager> m_profiles;
	std::unique_ptr<valle::ILevelCatalog> m_levels;
	DisplayManager m_display;
	InputMapper m_input;
	AudioPlayer m_audio;
	SceneManager m_scenes;
	SceneContext m_context;

	Label m_fpsLabel;
	float m_fpsSampleSeconds = 0.f;
	int m_fpsSampleFrames = 0;
};
