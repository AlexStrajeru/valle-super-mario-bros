#pragma once

#include <functional>
#include <vector>

#include "VallE/IGameObserver.h"

namespace valle
{
	// Keeps the observers of a game and sends them events. Does not own the observers.
	class ObserverList
	{
	public:
		// Ignores nullptr and observers that are already in the list.
		void Add(IGameObserver* observer);
		void Remove(IGameObserver* observer);
		// Calls event on every observer, in the order they were added.
		// Observers must not be added or removed from inside a notification.
		void NotifyAll(const std::function<void(IGameObserver&)>& event) const;

	private:
		std::vector<IGameObserver*> m_observers;
	};
} // namespace valle
