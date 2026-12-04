#pragma once

#include <cstddef>
#include <filesystem>
#include <memory>
#include <optional>
#include <string>

#include "VallE/IProfile.h"

namespace valle
{
	// The player profiles (UC-01) and the progress saved with them, kept in one file between runs.
	// At most one profile is active; progress is recorded on the active one. Changes stay in memory until Save.
	class IProfileManager
	{
	public:
		static constexpr std::size_t MaxProfileCount = 5;
		static constexpr std::size_t MaxNameLength = 16;

		virtual ~IProfileManager() = default;

		// Factory method: reads the file when it exists, otherwise starts with no profiles.
		// The file is never written here.
		static std::unique_ptr<IProfileManager> Produce(const std::filesystem::path& filePath);

		// 1 to MaxNameLength characters: English letters, digits, spaces, '-' and '_'; no space at either end.
		static bool IsValidName(const std::string& name);

		virtual std::size_t GetProfileCount() const = 0;
		// The reference stays valid until the next CreateProfile or DeleteProfile.
		virtual const IProfile& GetProfile(std::size_t index) const = 0;
		virtual std::optional<std::size_t> GetActiveProfileIndex() const = 0;
		// The active profile, or nullptr when there is none. Valid until the next CreateProfile or DeleteProfile.
		virtual const IProfile* GetActiveProfile() const = 0;

		// Adds a profile and makes it active; returns its index. Throws std::invalid_argument for an invalid name,
		// a name already taken (ignoring case) or when MaxProfileCount profiles exist.
		virtual std::size_t CreateProfile(const std::string& name) = 0;
		// The active profile becomes the first remaining one, or none. Out-of-range indexes are ignored.
		virtual void DeleteProfile(std::size_t index) = 0;
		// Out-of-range indexes are ignored.
		virtual void SelectProfile(std::size_t index) = 0;

		// The active profile finished the level at this zero-based index: the next one becomes available.
		// Does nothing without an active profile.
		virtual void RecordLevelCompleted(int levelIndex) = 0;
		// Keeps the score if it beats the active profile's best. Does nothing without an active profile.
		virtual void RecordScore(int score) = 0;

		// Remembers the character chosen on the active profile; negative values count as 0.
		// Does nothing without an active profile.
		virtual void SetActiveCharacter(int characterIndex) = 0;

		// Writes the file, creating its folder. Throws std::runtime_error when it cannot be written; the previous
		// file is then left as it was.
		virtual void Save() const = 0;
	};
} // namespace valle
