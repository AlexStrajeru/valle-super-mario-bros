#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "MockGameObserver.h"
#include "ObserverList.h"

namespace
{
	void NotifyJump(valle::ObserverList& observers)
	{
		observers.NotifyAll([](valle::IGameObserver& observer) { observer.OnPlayerJumped(); });
	}
} // namespace

TEST(ObserverListTest, NotifyAllCallsEveryObserverOnce)
{
	MockGameObserver first;
	MockGameObserver second;
	valle::ObserverList observers;
	observers.Add(&first);
	observers.Add(&second);

	EXPECT_CALL(first, OnPlayerJumped()).Times(1);
	EXPECT_CALL(second, OnPlayerJumped()).Times(1);

	NotifyJump(observers);
}

TEST(ObserverListTest, NotifyAllPassesTheEventArguments)
{
	MockGameObserver observer;
	valle::ObserverList observers;
	observers.Add(&observer);

	EXPECT_CALL(observer, OnScoreChanged(200)).Times(1);

	observers.NotifyAll([](valle::IGameObserver& target) { target.OnScoreChanged(200); });
}

TEST(ObserverListTest, RemovedObserverIsNotNotified)
{
	MockGameObserver kept;
	MockGameObserver removed;
	valle::ObserverList observers;
	observers.Add(&kept);
	observers.Add(&removed);
	observers.Remove(&removed);

	EXPECT_CALL(kept, OnPlayerJumped()).Times(1);
	EXPECT_CALL(removed, OnPlayerJumped()).Times(0);

	NotifyJump(observers);
}

TEST(ObserverListTest, ObserverAddedTwiceIsNotifiedOnce)
{
	MockGameObserver observer;
	valle::ObserverList observers;
	observers.Add(&observer);
	observers.Add(&observer);

	EXPECT_CALL(observer, OnPlayerJumped()).Times(1);

	NotifyJump(observers);
}

TEST(ObserverListTest, NullObserverIsIgnored)
{
	MockGameObserver observer;
	valle::ObserverList observers;
	observers.Add(nullptr);
	observers.Add(&observer);

	EXPECT_CALL(observer, OnPlayerJumped()).Times(1);

	NotifyJump(observers);
}

TEST(ObserverListTest, RemovingAnUnknownObserverHasNoEffect)
{
	MockGameObserver observer;
	MockGameObserver neverAdded;
	valle::ObserverList observers;
	observers.Add(&observer);
	observers.Remove(&neverAdded);

	EXPECT_CALL(observer, OnPlayerJumped()).Times(1);

	NotifyJump(observers);
}
