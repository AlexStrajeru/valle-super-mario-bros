#include "Scenes/ProfilesScene.h"

#include <format>
#include <stdexcept>
#include <vector>

namespace
{
	// Printable ASCII; IProfileManager::IsValidName has the final word.
	constexpr char32_t FirstTypedCharacter = U' ';
	constexpr char32_t LastTypedCharacter = U'~';

	std::vector<std::string> MakeRowLabels(const valle::IProfileManager& profiles)
	{
		std::vector<std::string> labels;
		for (std::size_t index = 0; index < profiles.GetProfileCount(); ++index)
		{
			labels.push_back(profiles.GetProfile(index).GetName());
		}
		labels.push_back("New Profile");
		labels.push_back("Back");
		return labels;
	}
} // namespace

ProfilesScene::ProfilesScene(SceneContext& sceneContext)
    : MenuPageScene(sceneContext, "Profiles", MakeRowLabels(sceneContext.profiles),
                    "Enter to select, Delete to remove, Esc to go back")
{
	RebuildRows();
}

void ProfilesScene::Update(float deltaSeconds)
{
	MenuPageScene::Update(deltaSeconds);
	if (menuList.GetSelectedIndex() != m_shownSelection && !m_typedName)
	{
		m_pendingDeleteIndex.reset();
		ShowSelectedProfile();
	}
}

void ProfilesScene::OnRowActivated(std::size_t index)
{
	m_pendingDeleteIndex.reset();
	if (index < context.profiles.GetProfileCount())
	{
		context.profiles.SelectProfile(index);
		SaveProfiles(context.profiles.GetProfile(index).GetName() + " is playing now");
	}
	else if (index == GetNewProfileRow())
	{
		if (context.profiles.GetProfileCount() >= valle::IProfileManager::MaxProfileCount)
		{
			SetStatus(std::format("There can be at most {} profiles", valle::IProfileManager::MaxProfileCount), true);
			return;
		}
		m_typedName = "";
		menuList.SetValue(index, "_");
		SetStatus("Type a name, Enter to create, Esc to cancel");
	}
	else
	{
		Close();
	}
}

bool ProfilesScene::HandlePageEvent(const sf::Event& event)
{
	if (m_typedName)
	{
		return HandleNameInput(event);
	}
	const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
	if (keyPressed != nullptr && keyPressed->code == sf::Keyboard::Key::Delete &&
	    menuList.GetSelectedIndex() < context.profiles.GetProfileCount())
	{
		RequestDelete(menuList.GetSelectedIndex());
		return true;
	}
	return false;
}

bool ProfilesScene::HandleNameInput(const sf::Event& event)
{
	if (const auto* textEntered = event.getIf<sf::Event::TextEntered>())
	{
		const char32_t character = textEntered->unicode;
		if (character >= FirstTypedCharacter && character <= LastTypedCharacter &&
		    m_typedName->size() < valle::IProfileManager::MaxNameLength)
		{
			*m_typedName += static_cast<char>(character);
		}
	}
	else if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
	{
		if (keyPressed->code == sf::Keyboard::Key::Backspace && !m_typedName->empty())
		{
			m_typedName->pop_back();
		}
		else if (keyPressed->code == sf::Keyboard::Key::Enter)
		{
			CreateProfile();
			return true;
		}
		else if (keyPressed->code == sf::Keyboard::Key::Escape)
		{
			m_typedName.reset();
			RebuildRows();
			return true;
		}
	}
	if (m_typedName)
	{
		menuList.SetValue(GetNewProfileRow(), *m_typedName + "_");
	}
	// Everything else is swallowed while typing, so letters do not move the list.
	return true;
}

void ProfilesScene::CreateProfile()
{
	try
	{
		context.profiles.CreateProfile(*m_typedName);
	}
	catch (const std::invalid_argument& error)
	{
		SetStatus(error.what(), true);
		return;
	}
	const std::string name = *m_typedName;
	m_typedName.reset();
	SaveProfiles("Created " + name + ", now playing");
}

void ProfilesScene::RequestDelete(std::size_t index)
{
	const std::string name = context.profiles.GetProfile(index).GetName();
	if (context.profiles.GetProfileCount() == 1)
	{
		SetStatus("Create another profile before removing " + name, true);
		return;
	}
	if (m_pendingDeleteIndex != index)
	{
		m_pendingDeleteIndex = index;
		SetStatus("Press Delete again to remove " + name + " and its progress", true);
		return;
	}
	m_pendingDeleteIndex.reset();
	context.profiles.DeleteProfile(index);
	SaveProfiles("Removed " + name);
}

void ProfilesScene::SaveProfiles(const std::string& status)
{
	RebuildRows();
	SetStatus(status);
	TrySave([this] { context.profiles.Save(); });
}

void ProfilesScene::RebuildRows()
{
	menuList.SetRows(MakeRowLabels(context.profiles));
	if (const std::optional<std::size_t> active = context.profiles.GetActiveProfileIndex())
	{
		menuList.SetValue(*active, "Playing");
	}
	ShowSelectedProfile();
}

void ProfilesScene::ShowSelectedProfile()
{
	m_shownSelection = menuList.GetSelectedIndex();
	if (m_shownSelection < context.profiles.GetProfileCount())
	{
		const valle::IProfile& profile = context.profiles.GetProfile(m_shownSelection);
		SetStatus(std::format("{}: best score {}, {} level(s) unlocked", profile.GetName(), profile.GetBestScore(),
		                      profile.GetUnlockedLevelCount()));
	}
	else
	{
		SetStatus(std::format("{} of {} profiles", context.profiles.GetProfileCount(),
		                      valle::IProfileManager::MaxProfileCount));
	}
}

std::size_t ProfilesScene::GetNewProfileRow() const
{
	return context.profiles.GetProfileCount();
}
