#pragma once

#include "Scenes/MenuPageScene.h"

// Level select (UC-03): every level of the catalog; the ones the active profile has not reached yet are locked.
// Starting a level plays it and the levels after it.
class LevelSelectScene : public MenuPageScene
{
public:
	explicit LevelSelectScene(SceneContext& sceneContext);

private:
	void OnRowActivated(std::size_t index) override;

	// 1 without an active profile: the first level is always open.
	std::size_t GetUnlockedLevelCount() const;
};
