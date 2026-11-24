#include "Preferences.h"

#include <algorithm>
#include <charconv>
#include <string>
#include <utility>

#include "KeyValueFile.h"

namespace valle
{
	namespace
	{
		const std::string MusicVolumeKey = "musicVolume";
		const std::string EffectsVolumeKey = "effectsVolume";
		const std::string FullscreenKey = "fullscreen";
		const std::string ShowFpsKey = "showFps";
		const std::string KeyBindingPrefix = "keys.";

		// The names written to the file; they must never change, or saved bindings are lost.
		const std::pair<EInputAction, const char*> ActionNames[] = {
		    {EInputAction::MoveLeft, "MoveLeft"}, {EInputAction::MoveRight, "MoveRight"}, {EInputAction::Jump, "Jump"},
		    {EInputAction::Run, "Run"},           {EInputAction::Crouch, "Crouch"},       {EInputAction::Fire, "Fire"},
		    {EInputAction::Pause, "Pause"},
		};

		int ClampVolume(int volume)
		{
			return std::clamp(volume, 0, IPreferences::MaxVolume);
		}

		// "57,25" -> {57, 25}; entries that are not numbers are skipped.
		std::vector<int> ParseKeyCodes(const std::string& text)
		{
			std::vector<int> keyCodes;
			std::size_t start = 0;
			while (start <= text.size())
			{
				const std::size_t comma = std::min(text.find(',', start), text.size());
				int keyCode = 0;
				const auto [end, error] = std::from_chars(text.data() + start, text.data() + comma, keyCode);
				if (error == std::errc() && end == text.data() + comma)
				{
					keyCodes.push_back(keyCode);
				}
				start = comma + 1;
			}
			return keyCodes;
		}

		std::string JoinKeyCodes(const std::vector<int>& keyCodes)
		{
			std::string text;
			for (const int keyCode : keyCodes)
			{
				text += (text.empty() ? "" : ",") + std::to_string(keyCode);
			}
			return text;
		}
	} // namespace

	std::unique_ptr<IPreferences> IPreferences::Produce(const std::filesystem::path& filePath)
	{
		return std::make_unique<Preferences>(filePath);
	}

	Preferences::Preferences(std::filesystem::path filePath) : m_filePath(std::move(filePath))
	{
		const KeyValueFile file = KeyValueFile::Load(m_filePath);
		m_musicVolume = ClampVolume(file.GetInt(MusicVolumeKey, DefaultVolume));
		m_effectsVolume = ClampVolume(file.GetInt(EffectsVolumeKey, DefaultVolume));
		m_isFullscreen = file.GetBool(FullscreenKey, false);
		m_isFpsCounterVisible = file.GetBool(ShowFpsKey, false);
		for (const auto& [action, name] : ActionNames)
		{
			if (const std::optional<std::string> keys = file.Get(KeyBindingPrefix + name))
			{
				SetKeyBindings(action, ParseKeyCodes(*keys));
			}
		}
	}

	int Preferences::GetMusicVolume() const
	{
		return m_musicVolume;
	}

	void Preferences::SetMusicVolume(int volume)
	{
		m_musicVolume = ClampVolume(volume);
	}

	int Preferences::GetEffectsVolume() const
	{
		return m_effectsVolume;
	}

	void Preferences::SetEffectsVolume(int volume)
	{
		m_effectsVolume = ClampVolume(volume);
	}

	bool Preferences::IsFullscreen() const
	{
		return m_isFullscreen;
	}

	void Preferences::SetFullscreen(bool isFullscreen)
	{
		m_isFullscreen = isFullscreen;
	}

	bool Preferences::IsFpsCounterVisible() const
	{
		return m_isFpsCounterVisible;
	}

	void Preferences::SetFpsCounterVisible(bool isVisible)
	{
		m_isFpsCounterVisible = isVisible;
	}

	std::vector<int> Preferences::GetKeyBindings(EInputAction action) const
	{
		const auto found = m_keyBindings.find(action);
		return found == m_keyBindings.end() ? std::vector<int>{} : found->second;
	}

	void Preferences::SetKeyBindings(EInputAction action, const std::vector<int>& keyCodes)
	{
		if (keyCodes.empty())
		{
			m_keyBindings.erase(action);
			return;
		}
		m_keyBindings[action] = keyCodes;
	}

	void Preferences::ResetKeyBindings()
	{
		m_keyBindings.clear();
	}

	void Preferences::Save() const
	{
		KeyValueFile file;
		file.SetInt(MusicVolumeKey, m_musicVolume);
		file.SetInt(EffectsVolumeKey, m_effectsVolume);
		file.SetBool(FullscreenKey, m_isFullscreen);
		file.SetBool(ShowFpsKey, m_isFpsCounterVisible);
		for (const auto& [action, name] : ActionNames)
		{
			if (const auto found = m_keyBindings.find(action); found != m_keyBindings.end())
			{
				file.Set(KeyBindingPrefix + name, JoinKeyCodes(found->second));
			}
		}
		file.Save(m_filePath);
	}
} // namespace valle
