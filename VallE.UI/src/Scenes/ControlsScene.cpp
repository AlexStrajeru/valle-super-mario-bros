#include "Scenes/ControlsScene.h"

#include <iterator>

#include "Display/DisplayManager.h"
#include "Input/InputMapper.h"

namespace
{
	constexpr std::size_t ActionCount = std::size(InputMapper::AllActions);
	// Nine rows: the list starts higher than on the other pages to fit above the ground.
	constexpr float ListTop = 250.f;
	// Room for two key names in a row; the rest are counted.
	constexpr std::size_t ShownKeyCount = 2;
	const std::string Description = "Enter, then press the new key";

	std::vector<std::string> MakeRowLabels()
	{
		std::vector<std::string> labels;
		for (const valle::EInputAction action : InputMapper::AllActions)
		{
			labels.push_back(InputMapper::GetActionName(action));
		}
		labels.push_back("Reset to Defaults");
		labels.push_back("Back");
		return labels;
	}

	std::string DescribeKeys(const std::vector<sf::Keyboard::Key>& keys)
	{
		if (keys.empty())
		{
			return "None";
		}
		std::string text;
		for (std::size_t index = 0; index < keys.size() && index < ShownKeyCount; ++index)
		{
			text += (index == 0 ? "" : " / ") + InputMapper::GetKeyName(keys[index]);
		}
		if (keys.size() > ShownKeyCount)
		{
			text += " +" + std::to_string(keys.size() - ShownKeyCount);
		}
		return text;
	}
} // namespace

ControlsScene::ControlsScene(SceneContext& sceneContext)
    : MenuPageScene(sceneContext, "Controls", MakeRowLabels(), "Enter to rebind, Esc to go back", ListTop)
{
	SetStatus(Description);
	ShowBindings();
}

void ControlsScene::OnRowActivated(std::size_t index)
{
	if (index < ActionCount)
	{
		m_capturingIndex = index;
		menuList.SetValue(index, "Press a key...");
		SetStatus("Press the new key for " + InputMapper::GetActionName(InputMapper::AllActions[index]) +
		          ", Esc to cancel");
	}
	else if (index == ActionCount)
	{
		context.input.ResetToDefaults();
		SaveBindings("Default keys restored");
	}
	else
	{
		Close();
	}
}

bool ControlsScene::HandlePageEvent(const sf::Event& event)
{
	if (!m_capturingIndex)
	{
		return false;
	}
	if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
	{
		if (keyPressed->code == sf::Keyboard::Key::Escape)
		{
			m_capturingIndex.reset();
			ShowBindings();
			SetStatus(Description);
		}
		else if (keyPressed->code == DisplayManager::FullscreenKey)
		{
			SetStatus(InputMapper::GetKeyName(keyPressed->code) + " is kept for fullscreen; press another key", true);
		}
		else if (keyPressed->code != sf::Keyboard::Key::Unknown)
		{
			Rebind(keyPressed->code);
		}
	}
	// Mouse and other events are swallowed so the list stays on the row being rebound.
	return true;
}

void ControlsScene::Rebind(sf::Keyboard::Key key)
{
	const valle::EInputAction action = InputMapper::AllActions[*m_capturingIndex];
	m_capturingIndex.reset();
	context.input.SetKeys(action, {key});
	SaveBindings(InputMapper::GetActionName(action) + ": " + InputMapper::GetKeyName(key));
}

void ControlsScene::SaveBindings(const std::string& status)
{
	ShowBindings();
	SetStatus(status);
	context.input.SaveTo(context.preferences);
	TrySave([this] { context.preferences.Save(); });
}

void ControlsScene::ShowBindings()
{
	for (std::size_t index = 0; index < ActionCount; ++index)
	{
		menuList.SetValue(index, DescribeKeys(context.input.GetKeys(InputMapper::AllActions[index])));
	}
}
