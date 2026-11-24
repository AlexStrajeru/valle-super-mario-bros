#pragma once

#include <filesystem>
#include <map>
#include <vector>

#include "VallE/IPreferences.h"

namespace valle
{
	// IPreferences stored in a KeyValueFile:
	//
	//   version=1
	//   musicVolume=80          effectsVolume=80
	//   fullscreen=false        showFps=false
	//   keys.Jump=57,25         one line per rebound action: comma-separated key codes
	class Preferences : public IPreferences
	{
	public:
		explicit Preferences(std::filesystem::path filePath);

		int GetMusicVolume() const override;
		void SetMusicVolume(int volume) override;
		int GetEffectsVolume() const override;
		void SetEffectsVolume(int volume) override;
		bool IsFullscreen() const override;
		void SetFullscreen(bool isFullscreen) override;
		bool IsFpsCounterVisible() const override;
		void SetFpsCounterVisible(bool isVisible) override;
		std::vector<int> GetKeyBindings(EInputAction action) const override;
		void SetKeyBindings(EInputAction action, const std::vector<int>& keyCodes) override;
		void ResetKeyBindings() override;
		void Save() const override;

	private:
		std::filesystem::path m_filePath;
		int m_musicVolume = DefaultVolume;
		int m_effectsVolume = DefaultVolume;
		bool m_isFullscreen = false;
		bool m_isFpsCounterVisible = false;
		std::map<EInputAction, std::vector<int>> m_keyBindings;
	};
} // namespace valle
