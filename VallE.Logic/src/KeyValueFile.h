#pragma once

#include <filesystem>
#include <map>
#include <optional>
#include <string>

namespace valle
{
	// The one reader / writer of the saved data (preferences and profiles, implementation plan, section 9.5):
	// plain "key=value" lines, the first of which is "version=N" so later versions can read older files.
	//
	// Reading is lenient, because the files belong to the player and may be edited by hand: lines without '=' are
	// skipped and a value that does not parse falls back to the caller's default. Writing goes to a temporary file
	// first and then replaces the old one, so a failed save never destroys the previous data.
	class KeyValueFile
	{
	public:
		static constexpr int CurrentVersion = 1;
		static constexpr const char* VersionKey = "version";

		// An empty file when the path does not exist.
		static KeyValueFile Load(const std::filesystem::path& path);
		// Creates the parent folder when needed. Throws std::runtime_error when the file cannot be written.
		void Save(const std::filesystem::path& path) const;

		// Version the file was written with; 0 for a file without a version line (or no file at all).
		int GetVersion() const;

		std::optional<std::string> Get(const std::string& key) const;
		std::string GetString(const std::string& key, const std::string& defaultValue) const;
		int GetInt(const std::string& key, int defaultValue) const;
		bool GetBool(const std::string& key, bool defaultValue) const;

		// Keys must not contain '=' or line breaks; line breaks in a value are replaced by spaces.
		void Set(const std::string& key, const std::string& value);
		void SetInt(const std::string& key, int value);
		void SetBool(const std::string& key, bool value);

	private:
		std::map<std::string, std::string> m_values;
	};
} // namespace valle
