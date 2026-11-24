#pragma once

#include <string>

namespace valle
{
	// Read-only view of one player profile: its name and the progress saved with it.
	class IProfile
	{
	public:
		virtual ~IProfile() = default;

		virtual const std::string& GetName() const = 0;
		// Levels the profile may start from level select: always at least 1, the first level.
		virtual int GetUnlockedLevelCount() const = 0;
		virtual int GetBestScore() const = 0;
	};
} // namespace valle
