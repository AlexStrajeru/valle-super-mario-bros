#pragma once

#include <filesystem>
#include <memory>
#include <vector>

#include "VallE/EInputAction.h"

namespace valle
{
	// The player's settings (UC-04 to UC-07), shared by every profile and kept in one file between runs.
	// Setters only change the values in memory; Save writes them.
	class IPreferences
	{
	public:
		static constexpr int MaxVolume = 100;
		static constexpr int DefaultVolume = 80;

		virtual ~IPreferences() = default;

		// Factory method: reads the file when it exists, otherwise starts from the defaults.
		// A missing or unreadable value keeps its default; the file is never written here.
		static std::unique_ptr<IPreferences> Produce(const std::filesystem::path& filePath);

		// Volumes go from 0 to MaxVolume; setters clamp to that range.
		virtual int GetMusicVolume() const = 0;
		virtual void SetMusicVolume(int volume) = 0;
		virtual int GetEffectsVolume() const = 0;
		virtual void SetEffectsVolume(int volume) = 0;

		virtual bool IsFullscreen() const = 0;
		virtual void SetFullscreen(bool isFullscreen) = 0;
		virtual bool IsFpsCounterVisible() const = 0;
		virtual void SetFpsCounterVisible(bool isVisible) = 0;

		// Key codes of the UI's own numbering: the logic stores them without interpreting them.
		// Empty when the action uses the UI's default keys.
		virtual std::vector<int> GetKeyBindings(EInputAction action) const = 0;
		virtual void SetKeyBindings(EInputAction action, const std::vector<int>& keyCodes) = 0;
		// Every action goes back to the UI's default keys.
		virtual void ResetKeyBindings() = 0;

		// Writes the file, creating its folder. Throws std::runtime_error when it cannot be written; the previous
		// file is then left as it was.
		virtual void Save() const = 0;
	};
} // namespace valle
