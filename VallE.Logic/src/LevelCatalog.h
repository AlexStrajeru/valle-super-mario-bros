#pragma once

#include <filesystem>
#include <string>
#include <vector>

#include "VallE/ILevelCatalog.h"

namespace valle
{
	// ILevelCatalog read from a folder of level files with LevelParser, so a broken file never reaches a game.
	class LevelCatalog : public ILevelCatalog
	{
	public:
		explicit LevelCatalog(const std::filesystem::path& levelsDirectory);

		std::size_t GetLevelCount() const override;
		const std::string& GetLevelName(std::size_t index) const override;
		const std::string& GetLevelPath(std::size_t index) const override;

	private:
		struct Entry
		{
			std::string name;
			std::string path;
		};

		std::vector<Entry> m_entries;
	};
} // namespace valle
