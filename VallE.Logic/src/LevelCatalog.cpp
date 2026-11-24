#include "LevelCatalog.h"

#include <algorithm>
#include <system_error>

#include "LevelParser.h"

namespace valle
{
	std::unique_ptr<ILevelCatalog> ILevelCatalog::Produce(const std::filesystem::path& levelsDirectory)
	{
		return std::make_unique<LevelCatalog>(levelsDirectory);
	}

	LevelCatalog::LevelCatalog(const std::filesystem::path& levelsDirectory)
	{
		std::error_code error;
		std::vector<std::filesystem::path> files;
		for (const std::filesystem::directory_entry& entry :
		     std::filesystem::directory_iterator(levelsDirectory, error))
		{
			if (entry.is_regular_file() && entry.path().extension() == ".txt")
			{
				files.push_back(entry.path());
			}
		}
		std::ranges::sort(files, [](const std::filesystem::path& first, const std::filesystem::path& second) {
			return first.filename() < second.filename();
		});

		for (const std::filesystem::path& file : files)
		{
			try
			{
				m_entries.push_back({LevelParser::ParseFile(file.string()).GetInfo().name, file.string()});
			}
			catch (const LevelFormatError&)
			{
				// Not a playable level: left out of the catalog.
			}
		}
	}

	std::size_t LevelCatalog::GetLevelCount() const
	{
		return m_entries.size();
	}

	const std::string& LevelCatalog::GetLevelName(std::size_t index) const
	{
		return m_entries.at(index).name;
	}

	const std::string& LevelCatalog::GetLevelPath(std::size_t index) const
	{
		return m_entries.at(index).path;
	}
} // namespace valle
