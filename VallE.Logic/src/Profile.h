#pragma once

#include <string>

#include "VallE/IProfile.h"

namespace valle
{
	// One player profile: a name and its progress. Owned and changed by ProfileManager.
	class Profile : public IProfile
	{
	public:
		Profile(std::string name, int unlockedLevelCount, int bestScore);

		const std::string& GetName() const override;
		int GetUnlockedLevelCount() const override;
		int GetBestScore() const override;

		// Never lowers the progress.
		void UnlockLevels(int levelCount);
		void RecordScore(int score);

	private:
		std::string m_name;
		int m_unlockedLevelCount;
		int m_bestScore;
	};
} // namespace valle
