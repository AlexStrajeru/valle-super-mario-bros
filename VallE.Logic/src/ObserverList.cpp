#include "ObserverList.h"

#include <algorithm>

namespace valle
{
	void ObserverList::Add(IGameObserver* observer)
	{
		if (observer == nullptr || std::ranges::find(m_observers, observer) != m_observers.end())
		{
			return;
		}
		m_observers.push_back(observer);
	}

	void ObserverList::Remove(IGameObserver* observer)
	{
		std::erase(m_observers, observer);
	}

	void ObserverList::NotifyAll(const std::function<void(IGameObserver&)>& event) const
	{
		for (IGameObserver* observer : m_observers)
		{
			event(*observer);
		}
	}
} // namespace valle
