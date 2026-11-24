#include "Profile.h"

#include <algorithm>
#include <utility>

namespace valle
{
	Profile::Profile(std::string name, int unlockedLevelCount, int bestScore, int characterIndex)
	    : m_name(std::move(name)), m_unlockedLevelCount(std::max(1, unlockedLevelCount)),
	      m_bestScore(std::max(0, bestScore)), m_characterIndex(std::max(0, characterIndex))
	{
	}

	const std::string& Profile::GetName() const
	{
		return m_name;
	}

	int Profile::GetUnlockedLevelCount() const
	{
		return m_unlockedLevelCount;
	}

	int Profile::GetBestScore() const
	{
		return m_bestScore;
	}

	int Profile::GetCharacterIndex() const
	{
		return m_characterIndex;
	}

	void Profile::UnlockLevels(int levelCount)
	{
		m_unlockedLevelCount = std::max(m_unlockedLevelCount, levelCount);
	}

	void Profile::RecordScore(int score)
	{
		m_bestScore = std::max(m_bestScore, score);
	}

	void Profile::SetCharacterIndex(int characterIndex)
	{
		m_characterIndex = std::max(0, characterIndex);
	}
} // namespace valle
