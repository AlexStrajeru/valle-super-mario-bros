#pragma once

#include "Assets/AssetManager.h"
#include "Display/DisplayManager.h"
#include "Input/InputMapper.h"
#include "Scenes/SceneContext.h"
#include "Scenes/SceneManager.h"

// Owns the window, the scene stack and the shared services, and runs the frame loop
// (implementation plan, section 4.4):
//
//   poll events -> DisplayManager (close, resize, fullscreen), then the top scene
//   update      -> the top scene (the game scene advances the logic in fixed steps)
//   draw        -> world view, then UI view; vsync paces the loop
class Application
{
public:
	Application();

	// Returns when the window is closed or the last scene is gone.
	void Run();

private:
	// Declaration order is construction order: the context refers to everything above it.
	AssetManager m_assets;
	DisplayManager m_display;
	InputMapper m_input;
	SceneManager m_scenes;
	SceneContext m_context;
};
