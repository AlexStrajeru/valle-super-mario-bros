#pragma once

#include <string>

#include "VallE/IProfile.h"

namespace valle
{
	// One player profile: a name, its progress and its character. Owned and changed by ProfileManager.
	class Profile : public IProfile
	{
	public:
		Profile(std::string name, int unlockedLevelCount, int bestScore, int characterIndex);

		const std::string& GetName() const override;
		int GetUnlockedLevelCount() const override;
		int GetBestScore() const override;
		int GetCharacterIndex() const override;

		// Never lowers the progress.
		void UnlockLevels(int levelCount);
		void RecordScore(int score);
		// Negative values count as 0.
		void SetCharacterIndex(int characterIndex);

	private:
		std::string m_name;
		int m_unlockedLevelCount;
		int m_bestScore;
		int m_characterIndex;
	};
} // namespace valle
