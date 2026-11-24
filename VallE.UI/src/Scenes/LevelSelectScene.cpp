#include "Scenes/LevelSelectScene.h"

#include <memory>
#include <vector>

#include "Scenes/GameScene.h"
#include "Scenes/SceneManager.h"

namespace
{
	std::vector<std::string> MakeRowLabels(const valle::ILevelCatalog& levels)
	{
		std::vector<std::string> labels;
		for (std::size_t index = 0; index < levels.GetLevelCount(); ++index)
		{
			labels.push_back(levels.GetLevelName(index));
		}
		labels.push_back("Back");
		return labels;
	}
} // namespace

LevelSelectScene::LevelSelectScene(SceneContext& sceneContext)
    : MenuPageScene(sceneContext, "Select Level", MakeRowLabels(sceneContext.levels), "Enter to play, Esc to go back")
{
	const std::size_t unlockedCount = GetUnlockedLevelCount();
	for (std::size_t index = 0; index < context.levels.GetLevelCount(); ++index)
	{
		menuList.SetValue(index, index < unlockedCount ? "" : "Locked");
	}
	SetStatus(context.levels.GetLevelCount() == 0 ? "No levels found in assets/levels"
	                                              : "Finish a level to unlock the next one");
}

void LevelSelectScene::OnRowActivated(std::size_t index)
{
	if (index >= context.levels.GetLevelCount())
	{
		Close();
	}
	else if (index >= GetUnlockedLevelCount())
	{
		SetStatus("Locked: finish " + context.levels.GetLevelName(index - 1) + " first", true);
	}
	else
	{
		context.scenes.ResetTo(std::make_unique<GameScene>(context, index));
	}
}

std::size_t LevelSelectScene::GetUnlockedLevelCount() const
{
	const std::optional<std::size_t> active = context.profiles.GetActiveProfileIndex();
	return active ? static_cast<std::size_t>(context.profiles.GetProfile(*active).GetUnlockedLevelCount()) : 1u;
}
