#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "Commands/IMenuReceiver.h"
#include "Commands/MenuCommandInvoker.h"
#include "Commands/MenuCommands.h"

namespace
{
	class MockMenuReceiver : public IMenuReceiver
	{
	public:
		MOCK_METHOD(void, StartGame, (), (override));
		MOCK_METHOD(void, OpenLevelSelect, (), (override));
		MOCK_METHOD(void, OpenProfiles, (), (override));
		MOCK_METHOD(void, OpenSettings, (), (override));
		MOCK_METHOD(void, OpenAbout, (), (override));
		MOCK_METHOD(void, QuitGame, (), (override));
	};
} // namespace

TEST(MenuCommandTest, StartGameCommandCallsTheReceiver)
{
	MockMenuReceiver receiver;
	StartGameCommand command(receiver);

	EXPECT_CALL(receiver, StartGame()).Times(1);

	command.Execute();
}

TEST(MenuCommandTest, OpenLevelSelectCommandCallsTheReceiver)
{
	MockMenuReceiver receiver;
	OpenLevelSelectCommand command(receiver);

	EXPECT_CALL(receiver, OpenLevelSelect()).Times(1);

	command.Execute();
}

TEST(MenuCommandTest, OpenProfilesCommandCallsTheReceiver)
{
	MockMenuReceiver receiver;
	OpenProfilesCommand command(receiver);

	EXPECT_CALL(receiver, OpenProfiles()).Times(1);

	command.Execute();
}

TEST(MenuCommandTest, OpenSettingsCommandCallsTheReceiver)
{
	MockMenuReceiver receiver;
	OpenSettingsCommand command(receiver);

	EXPECT_CALL(receiver, OpenSettings()).Times(1);

	command.Execute();
}

TEST(MenuCommandTest, OpenAboutCommandCallsTheReceiver)
{
	MockMenuReceiver receiver;
	OpenAboutCommand command(receiver);

	EXPECT_CALL(receiver, OpenAbout()).Times(1);

	command.Execute();
}

TEST(MenuCommandTest, QuitGameCommandCallsTheReceiver)
{
	MockMenuReceiver receiver;
	QuitGameCommand command(receiver);

	EXPECT_CALL(receiver, QuitGame()).Times(1);

	command.Execute();
}

TEST(MenuCommandInvokerTest, HasOneCommandForEachMainMenuOption)
{
	MockMenuReceiver receiver;
	MenuCommandInvoker invoker(receiver);

	EXPECT_EQ(invoker.GetCommandCount(), 6u);
}

TEST(MenuCommandInvokerTest, DispatchesEachIndexToTheMatchingMenuCommand)
{
	MockMenuReceiver receiver;
	MenuCommandInvoker invoker(receiver);

	testing::InSequence sequence;
	EXPECT_CALL(receiver, StartGame()).Times(1);
	EXPECT_CALL(receiver, OpenLevelSelect()).Times(1);
	EXPECT_CALL(receiver, OpenProfiles()).Times(1);
	EXPECT_CALL(receiver, OpenSettings()).Times(1);
	EXPECT_CALL(receiver, OpenAbout()).Times(1);
	EXPECT_CALL(receiver, QuitGame()).Times(1);

	invoker.Invoke(0);
	invoker.Invoke(1);
	invoker.Invoke(2);
	invoker.Invoke(3);
	invoker.Invoke(4);
	invoker.Invoke(5);
}

TEST(MenuCommandInvokerTest, InvokesTheSelectedCommandEveryTimeItIsChosen)
{
	MockMenuReceiver receiver;
	MenuCommandInvoker invoker(receiver);

	EXPECT_CALL(receiver, OpenProfiles()).Times(2);

	invoker.Invoke(2);
	invoker.Invoke(2);
}

TEST(MenuCommandInvokerTest, IgnoresIndexesOutsideTheMenu)
{
	testing::StrictMock<MockMenuReceiver> receiver;
	MenuCommandInvoker invoker(receiver);

	EXPECT_CALL(receiver, StartGame()).Times(0);
	EXPECT_CALL(receiver, OpenLevelSelect()).Times(0);
	EXPECT_CALL(receiver, OpenProfiles()).Times(0);
	EXPECT_CALL(receiver, OpenSettings()).Times(0);
	EXPECT_CALL(receiver, OpenAbout()).Times(0);
	EXPECT_CALL(receiver, QuitGame()).Times(0);

	invoker.Invoke(6);
	invoker.Invoke(100);
}
