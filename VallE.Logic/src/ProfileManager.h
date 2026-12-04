#pragma once

#include <filesystem>
#include <optional>
#include <vector>

#include "Profile.h"
#include "VallE/IProfileManager.h"

namespace valle
{
	// IProfileManager stored in a KeyValueFile:
	//
	//   version=1
	//   profileCount=2
	//   activeProfile=0                  zero-based index, -1 for none
	//   profile.0.name=Luca
	//   profile.0.unlockedLevels=2
	//   profile.0.bestScore=4300
	//   profile.0.character=2           zero-based, in the UI's numbering
	//
	// Profiles with an invalid or repeated name in the file are skipped when loading.
	class ProfileManager : public IProfileManager
	{
	public:
		explicit ProfileManager(std::filesystem::path filePath);

		std::size_t GetProfileCount() const override;
		const IProfile& GetProfile(std::size_t index) const override;
		std::optional<std::size_t> GetActiveProfileIndex() const override;
		const IProfile* GetActiveProfile() const override;
		std::size_t CreateProfile(const std::string& name) override;
		void DeleteProfile(std::size_t index) override;
		void SelectProfile(std::size_t index) override;
		void RecordLevelCompleted(int levelIndex) override;
		void RecordScore(int score) override;
		void SetActiveCharacter(int characterIndex) override;
		void Save() const override;

	private:
		bool IsNameTaken(const std::string& name) const;
		// The active profile, changeable; nullptr when there is none.
		Profile* FindActiveProfile();

		std::filesystem::path m_filePath;
		std::vector<Profile> m_profiles;
		std::optional<std::size_t> m_activeIndex;
	};
} // namespace valle
