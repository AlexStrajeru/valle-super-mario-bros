// Teste de verificare a infrastructurii: confirma ca GoogleTest, GoogleMock si
// legatura cu VallE.Logic functioneaza. Se inlocuiesc cu testele reale ale logicii.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <string>

#include "VallE/Version.h"

TEST(InfrastructureSmokeTest, LogicLibraryIsLinked)
{
	EXPECT_EQ(std::string(valle::GetVersion()), "0.1.0");
}

namespace
{
	// Interfata folosita doar ca sa verificam ca GoogleMock poate genera mock-uri.
	class INotificationReceiver
	{
	public:
		virtual ~INotificationReceiver() = default;
		virtual void OnNotified(int value) = 0;
	};

	class MockNotificationReceiver : public INotificationReceiver
	{
	public:
		MOCK_METHOD(void, OnNotified, (int value), (override));
	};
} // namespace

TEST(InfrastructureSmokeTest, GoogleMockVerifiesCalls)
{
	MockNotificationReceiver receiver;
	EXPECT_CALL(receiver, OnNotified(42)).Times(1);

	INotificationReceiver& asInterface = receiver;
	asInterface.OnNotified(42);
}
