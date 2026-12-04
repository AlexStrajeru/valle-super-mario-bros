#include "ProfileManager.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <string>
#include <utility>

#include "KeyValueFile.h"

namespace valle
{
	namespace
	{
		const std::string ProfileCountKey = "profileCount";
		const std::string ActiveProfileKey = "activeProfile";
		constexpr int NoActiveProfile = -1;

		std::string MakeProfileKey(std::size_t index, const char* field)
		{
			return "profile." + std::to_string(index) + "." + field;
		}

		bool IsNameCharacter(char character)
		{
			const auto code = static_cast<unsigned char>(character);
			return code < 128 && (std::isalnum(code) != 0 || character == ' ' || character == '-' || character == '_');
		}

		bool EqualsIgnoringCase(const std::string& first, const std::string& second)
		{
			return std::ranges::equal(first, second, [](char left, char right) {
				return std::tolower(static_cast<unsigned char>(left)) ==
				       std::tolower(static_cast<unsigned char>(right));
			});
		}
	} // namespace

	std::unique_ptr<IProfileManager> IProfileManager::Produce(const std::filesystem::path& filePath)
	{
		return std::make_unique<ProfileManager>(filePath);
	}

	bool IProfileManager::IsValidName(const std::string& name)
	{
		return !name.empty() && name.size() <= MaxNameLength && name.front() != ' ' && name.back() != ' ' &&
		       std::ranges::all_of(name, IsNameCharacter);
	}

	ProfileManager::ProfileManager(std::filesystem::path filePath) : m_filePath(std::move(filePath))
	{
		const KeyValueFile file = KeyValueFile::Load(m_filePath);
		const int storedCount = std::clamp(file.GetInt(ProfileCountKey, 0), 0, static_cast<int>(MaxProfileCount));
		const int storedActive = file.GetInt(ActiveProfileKey, NoActiveProfile);
		for (int stored = 0; stored < storedCount; ++stored)
		{
			const auto index = static_cast<std::size_t>(stored);
			const std::string name = file.GetString(MakeProfileKey(index, "name"), "");
			if (!IsValidName(name) || IsNameTaken(name))
			{
				continue;
			}
			if (stored == storedActive)
			{
				m_activeIndex = m_profiles.size();
			}
			m_profiles.emplace_back(name, file.GetInt(MakeProfileKey(index, "unlockedLevels"), 1),
			                        file.GetInt(MakeProfileKey(index, "bestScore"), 0),
			                        file.GetInt(MakeProfileKey(index, "character"), 0));
		}
	}

	std::size_t ProfileManager::GetProfileCount() const
	{
		return m_profiles.size();
	}

	const IProfile& ProfileManager::GetProfile(std::size_t index) const
	{
		return m_profiles.at(index);
	}

	std::optional<std::size_t> ProfileManager::GetActiveProfileIndex() const
	{
		return m_activeIndex;
	}

	std::size_t ProfileManager::CreateProfile(const std::string& name)
	{
		if (!IsValidName(name))
		{
			throw std::invalid_argument("Invalid profile name: '" + name + "'");
		}
		if (IsNameTaken(name))
		{
			throw std::invalid_argument("A profile named '" + name + "' already exists");
		}
		if (m_profiles.size() >= MaxProfileCount)
		{
			throw std::invalid_argument("There can be at most " + std::to_string(MaxProfileCount) + " profiles");
		}
		m_profiles.emplace_back(name, 1, 0, 0);
		m_activeIndex = m_profiles.size() - 1;
		return *m_activeIndex;
	}

	void ProfileManager::DeleteProfile(std::size_t index)
	{
		if (index >= m_profiles.size())
		{
			return;
		}
		m_profiles.erase(m_profiles.begin() + static_cast<std::ptrdiff_t>(index));
		if (m_profiles.empty())
		{
			m_activeIndex.reset();
		}
		else if (m_activeIndex == index)
		{
			m_activeIndex = 0;
		}
		else if (m_activeIndex && *m_activeIndex > index)
		{
			--*m_activeIndex;
		}
	}

	void ProfileManager::SelectProfile(std::size_t index)
	{
		if (index < m_profiles.size())
		{
			m_activeIndex = index;
		}
	}

	void ProfileManager::RecordLevelCompleted(int levelIndex)
	{
		if (Profile* profile = FindActiveProfile())
		{
			profile->UnlockLevels(levelIndex + 2);
		}
	}

	void ProfileManager::RecordScore(int score)
	{
		if (Profile* profile = FindActiveProfile())
		{
			profile->RecordScore(score);
		}
	}

	void ProfileManager::SetActiveCharacter(int characterIndex)
	{
		if (Profile* profile = FindActiveProfile())
		{
			profile->SetCharacterIndex(characterIndex);
		}
	}

	void ProfileManager::Save() const
	{
		KeyValueFile file;
		file.SetInt(ProfileCountKey, static_cast<int>(m_profiles.size()));
		file.SetInt(ActiveProfileKey, m_activeIndex ? static_cast<int>(*m_activeIndex) : NoActiveProfile);
		for (std::size_t index = 0; index < m_profiles.size(); ++index)
		{
			const Profile& profile = m_profiles[index];
			file.Set(MakeProfileKey(index, "name"), profile.GetName());
			file.SetInt(MakeProfileKey(index, "unlockedLevels"), profile.GetUnlockedLevelCount());
			file.SetInt(MakeProfileKey(index, "bestScore"), profile.GetBestScore());
			file.SetInt(MakeProfileKey(index, "character"), profile.GetCharacterIndex());
		}
		file.Save(m_filePath);
	}

	bool ProfileManager::IsNameTaken(const std::string& name) const
	{
		return std::ranges::any_of(
		    m_profiles, [&name](const Profile& profile) { return EqualsIgnoringCase(profile.GetName(), name); });
	}

	const IProfile* ProfileManager::GetActiveProfile() const
	{
		return m_activeIndex ? &m_profiles[*m_activeIndex] : nullptr;
	}

	Profile* ProfileManager::FindActiveProfile()
	{
		return m_activeIndex ? &m_profiles[*m_activeIndex] : nullptr;
	}
} // namespace valle
