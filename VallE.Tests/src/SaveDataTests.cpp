// Saved data (implementation plan, section 13): preferences, profiles and the level catalog, saved and loaded
// through a temporary folder that each test creates and removes.

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

#include "KeyValueFile.h"
#include "TestLevels.h"
#include "VallE/ILevelCatalog.h"
#include "VallE/IPreferences.h"
#include "VallE/IProfileManager.h"

namespace
{
	using valle::EInputAction;
	using valle::IPreferences;
	using valle::IProfileManager;

	class SaveDataTest : public testing::Test
	{
	protected:
		SaveDataTest()
		    : folder(std::filesystem::temp_directory_path() / "VallE.Tests" /
		             testing::UnitTest::GetInstance()->current_test_info()->name())
		{
			std::filesystem::remove_all(folder);
		}

		~SaveDataTest() override
		{
			std::error_code error;
			std::filesystem::remove_all(folder, error);
		}

		void WriteFile(const std::filesystem::path& path, const std::string& text) const
		{
			std::filesystem::create_directories(path.parent_path());
			std::ofstream(path) << text;
		}

		std::filesystem::path folder;
	};
} // namespace

TEST_F(SaveDataTest, KeyValueFileRoundTripsValuesAndWritesTheVersion)
{
	valle::KeyValueFile file;
	file.Set("name", "Level one");
	file.SetInt("count", -42);
	file.SetBool("enabled", true);
	file.Save(folder / "nested" / "data.txt");

	const valle::KeyValueFile loaded = valle::KeyValueFile::Load(folder / "nested" / "data.txt");

	EXPECT_EQ(loaded.GetVersion(), valle::KeyValueFile::CurrentVersion);
	EXPECT_EQ(loaded.GetString("name", ""), "Level one");
	EXPECT_EQ(loaded.GetInt("count", 0), -42);
	EXPECT_TRUE(loaded.GetBool("enabled", false));
	EXPECT_FALSE(std::filesystem::exists(folder / "nested" / "data.txt.tmp"));
}

TEST_F(SaveDataTest, KeyValueFileIsLenientWithMissingAndDamagedData)
{
	WriteFile(folder / "data.txt", "no equals sign here\r\ncount=twelve\r\n=nokey\r\nflag=maybe\r\nkept=yes\r\n");

	const valle::KeyValueFile loaded = valle::KeyValueFile::Load(folder / "data.txt");

	EXPECT_EQ(loaded.GetVersion(), 0);
	EXPECT_EQ(loaded.GetInt("count", 7), 7);
	EXPECT_TRUE(loaded.GetBool("flag", true));
	EXPECT_EQ(loaded.GetString("kept", ""), "yes");
	EXPECT_EQ(valle::KeyValueFile::Load(folder / "missing.txt").GetVersion(), 0);
}

TEST_F(SaveDataTest, KeyValueFileKeepsEveryValueOnOneLine)
{
	valle::KeyValueFile file;
	file.Set("text", "two\nlines");
	file.Set("other", "value");
	file.Save(folder / "data.txt");

	const valle::KeyValueFile loaded = valle::KeyValueFile::Load(folder / "data.txt");

	EXPECT_EQ(loaded.GetString("text", ""), "two lines");
	EXPECT_EQ(loaded.GetString("other", ""), "value");
}

TEST_F(SaveDataTest, KeyValueFileSaveFailsWithoutLosingTheOldFile)
{
	WriteFile(folder / "data.txt", "version=1\nkept=yes\n");
	// A folder where the temporary file should go makes the write fail.
	std::filesystem::create_directories(folder / "data.txt.tmp");
	valle::KeyValueFile file;
	file.Set("kept", "no");

	EXPECT_THROW(file.Save(folder / "data.txt"), std::runtime_error);
	EXPECT_EQ(valle::KeyValueFile::Load(folder / "data.txt").GetString("kept", ""), "yes");
}

TEST_F(SaveDataTest, PreferencesStartFromTheDefaultsWithoutAFile)
{
	const std::unique_ptr<IPreferences> preferences = IPreferences::Produce(folder / "preferences.txt");

	EXPECT_EQ(preferences->GetMusicVolume(), IPreferences::DefaultVolume);
	EXPECT_EQ(preferences->GetEffectsVolume(), IPreferences::DefaultVolume);
	EXPECT_FALSE(preferences->IsFullscreen());
	EXPECT_FALSE(preferences->IsFpsCounterVisible());
	EXPECT_TRUE(preferences->GetKeyBindings(EInputAction::Jump).empty());
	EXPECT_FALSE(std::filesystem::exists(folder / "preferences.txt"));
}

TEST_F(SaveDataTest, PreferencesAreSavedAndLoadedBack)
{
	const std::unique_ptr<IPreferences> saved = IPreferences::Produce(folder / "preferences.txt");
	saved->SetMusicVolume(30);
	saved->SetEffectsVolume(0);
	saved->SetFullscreen(true);
	saved->SetFpsCounterVisible(true);
	saved->SetKeyBindings(EInputAction::Jump, {57, 25});
	saved->Save();

	const std::unique_ptr<IPreferences> loaded = IPreferences::Produce(folder / "preferences.txt");

	EXPECT_EQ(loaded->GetMusicVolume(), 30);
	EXPECT_EQ(loaded->GetEffectsVolume(), 0);
	EXPECT_TRUE(loaded->IsFullscreen());
	EXPECT_TRUE(loaded->IsFpsCounterVisible());
	EXPECT_EQ(loaded->GetKeyBindings(EInputAction::Jump), (std::vector<int>{57, 25}));
	EXPECT_TRUE(loaded->GetKeyBindings(EInputAction::Run).empty());
}

TEST_F(SaveDataTest, PreferenceVolumesAreClampedWhenSetAndWhenRead)
{
	WriteFile(folder / "preferences.txt", "version=1\nmusicVolume=250\neffectsVolume=-5\nkeys.Run=4,x,,23\n");
	const std::unique_ptr<IPreferences> preferences = IPreferences::Produce(folder / "preferences.txt");

	EXPECT_EQ(preferences->GetMusicVolume(), IPreferences::MaxVolume);
	EXPECT_EQ(preferences->GetEffectsVolume(), 0);
	EXPECT_EQ(preferences->GetKeyBindings(EInputAction::Run), (std::vector<int>{4, 23}));

	preferences->SetMusicVolume(-1);
	EXPECT_EQ(preferences->GetMusicVolume(), 0);
}

TEST_F(SaveDataTest, ResettingKeyBindingsForgetsEveryRebinding)
{
	const std::unique_ptr<IPreferences> preferences = IPreferences::Produce(folder / "preferences.txt");
	preferences->SetKeyBindings(EInputAction::Jump, {57});
	preferences->SetKeyBindings(EInputAction::Pause, {15});

	preferences->ResetKeyBindings();
	preferences->Save();

	const std::unique_ptr<IPreferences> loaded = IPreferences::Produce(folder / "preferences.txt");
	EXPECT_TRUE(loaded->GetKeyBindings(EInputAction::Jump).empty());
	EXPECT_TRUE(loaded->GetKeyBindings(EInputAction::Pause).empty());
}

TEST(ProfileNameTest, AcceptsShortPlainNamesOnly)
{
	EXPECT_TRUE(IProfileManager::IsValidName("Luca"));
	EXPECT_TRUE(IProfileManager::IsValidName("Player 2_x-y"));
	EXPECT_TRUE(IProfileManager::IsValidName(std::string(IProfileManager::MaxNameLength, 'a')));

	EXPECT_FALSE(IProfileManager::IsValidName(""));
	EXPECT_FALSE(IProfileManager::IsValidName(" Luca"));
	EXPECT_FALSE(IProfileManager::IsValidName("Luca "));
	EXPECT_FALSE(IProfileManager::IsValidName("a=b"));
	EXPECT_FALSE(IProfileManager::IsValidName(std::string(IProfileManager::MaxNameLength + 1, 'a')));
	EXPECT_FALSE(IProfileManager::IsValidName("Ana\xc8\x99"));
}

TEST_F(SaveDataTest, ANewProfileBecomesActiveAndStartsAtTheFirstLevel)
{
	const std::unique_ptr<IProfileManager> profiles = IProfileManager::Produce(folder / "profiles.txt");
	EXPECT_EQ(profiles->GetProfileCount(), 0u);
	EXPECT_FALSE(profiles->GetActiveProfileIndex());

	profiles->CreateProfile("Luca");
	const std::size_t second = profiles->CreateProfile("Rares");

	EXPECT_EQ(profiles->GetActiveProfileIndex(), second);
	EXPECT_EQ(profiles->GetProfile(second).GetName(), "Rares");
	EXPECT_EQ(profiles->GetProfile(second).GetUnlockedLevelCount(), 1);
	EXPECT_EQ(profiles->GetProfile(second).GetBestScore(), 0);
	EXPECT_EQ(profiles->GetProfile(second).GetCharacterIndex(), 0);
}

TEST_F(SaveDataTest, CreateProfileRejectsBadTakenAndTooManyNames)
{
	const std::unique_ptr<IProfileManager> profiles = IProfileManager::Produce(folder / "profiles.txt");
	profiles->CreateProfile("Luca");

	EXPECT_THROW(profiles->CreateProfile("bad=name"), std::invalid_argument);
	EXPECT_THROW(profiles->CreateProfile("LUCA"), std::invalid_argument);
	for (std::size_t index = 1; index < IProfileManager::MaxProfileCount; ++index)
	{
		profiles->CreateProfile("Player " + std::to_string(index));
	}
	EXPECT_THROW(profiles->CreateProfile("One too many"), std::invalid_argument);
	EXPECT_EQ(profiles->GetProfileCount(), IProfileManager::MaxProfileCount);
}

TEST_F(SaveDataTest, ProgressIsRecordedOnTheActiveProfileOnly)
{
	const std::unique_ptr<IProfileManager> profiles = IProfileManager::Produce(folder / "profiles.txt");
	profiles->CreateProfile("Luca");
	profiles->CreateProfile("Rares");
	profiles->SelectProfile(0);

	profiles->RecordLevelCompleted(0);
	profiles->RecordLevelCompleted(2);
	profiles->RecordLevelCompleted(1);
	profiles->RecordScore(4300);
	profiles->RecordScore(1200);

	EXPECT_EQ(profiles->GetProfile(0).GetUnlockedLevelCount(), 4);
	EXPECT_EQ(profiles->GetProfile(0).GetBestScore(), 4300);
	EXPECT_EQ(profiles->GetProfile(1).GetUnlockedLevelCount(), 1);
	EXPECT_EQ(profiles->GetProfile(1).GetBestScore(), 0);
}

TEST_F(SaveDataTest, ProfilesAreSavedAndLoadedBack)
{
	const std::unique_ptr<IProfileManager> saved = IProfileManager::Produce(folder / "profiles.txt");
	saved->CreateProfile("Luca");
	saved->RecordLevelCompleted(0);
	saved->RecordScore(900);
	saved->CreateProfile("Rares");
	saved->SelectProfile(0);
	saved->Save();

	const std::unique_ptr<IProfileManager> loaded = IProfileManager::Produce(folder / "profiles.txt");

	ASSERT_EQ(loaded->GetProfileCount(), 2u);
	EXPECT_EQ(loaded->GetActiveProfileIndex(), 0u);
	EXPECT_EQ(loaded->GetProfile(0).GetName(), "Luca");
	EXPECT_EQ(loaded->GetProfile(0).GetUnlockedLevelCount(), 2);
	EXPECT_EQ(loaded->GetProfile(0).GetBestScore(), 900);
	EXPECT_EQ(loaded->GetProfile(1).GetName(), "Rares");
}

TEST_F(SaveDataTest, TheCharacterIsChosenOnTheActiveProfileOnly)
{
	const std::unique_ptr<IProfileManager> profiles = IProfileManager::Produce(folder / "profiles.txt");
	profiles->CreateProfile("Luca");
	profiles->CreateProfile("Rares");
	profiles->SelectProfile(0);

	profiles->SetActiveCharacter(2);

	EXPECT_EQ(profiles->GetProfile(0).GetCharacterIndex(), 2);
	EXPECT_EQ(profiles->GetProfile(1).GetCharacterIndex(), 0);
}

TEST_F(SaveDataTest, ANegativeCharacterCountsAsTheFirst)
{
	const std::unique_ptr<IProfileManager> profiles = IProfileManager::Produce(folder / "profiles.txt");
	profiles->CreateProfile("Luca");

	profiles->SetActiveCharacter(-3);

	EXPECT_EQ(profiles->GetProfile(0).GetCharacterIndex(), 0);
}

TEST_F(SaveDataTest, ChoosingACharacterWithoutAnActiveProfileDoesNothing)
{
	const std::unique_ptr<IProfileManager> profiles = IProfileManager::Produce(folder / "profiles.txt");

	profiles->SetActiveCharacter(1);

	EXPECT_EQ(profiles->GetProfileCount(), 0u);
}

TEST_F(SaveDataTest, TheCharacterIsSavedAndLoadedBack)
{
	const std::unique_ptr<IProfileManager> saved = IProfileManager::Produce(folder / "profiles.txt");
	saved->CreateProfile("Luca");
	saved->SetActiveCharacter(3);
	saved->CreateProfile("Rares");
	saved->Save();

	const std::unique_ptr<IProfileManager> loaded = IProfileManager::Produce(folder / "profiles.txt");

	ASSERT_EQ(loaded->GetProfileCount(), 2u);
	EXPECT_EQ(loaded->GetProfile(0).GetCharacterIndex(), 3);
	EXPECT_EQ(loaded->GetProfile(1).GetCharacterIndex(), 0);
}

TEST_F(SaveDataTest, DeletingAProfileKeepsTheActiveOneWhenPossible)
{
	const std::unique_ptr<IProfileManager> profiles = IProfileManager::Produce(folder / "profiles.txt");
	profiles->CreateProfile("First");
	profiles->CreateProfile("Second");
	profiles->CreateProfile("Third");

	profiles->DeleteProfile(0);
	EXPECT_EQ(profiles->GetActiveProfileIndex(), 1u);
	EXPECT_EQ(profiles->GetProfile(1).GetName(), "Third");

	profiles->DeleteProfile(1);
	EXPECT_EQ(profiles->GetActiveProfileIndex(), 0u);

	profiles->DeleteProfile(0);
	EXPECT_FALSE(profiles->GetActiveProfileIndex());
	profiles->RecordScore(100);
}

TEST_F(SaveDataTest, GetActiveProfileFollowsTheSelection)
{
	const std::unique_ptr<IProfileManager> profiles = IProfileManager::Produce(folder / "profiles.txt");
	EXPECT_EQ(profiles->GetActiveProfile(), nullptr);

	profiles->CreateProfile("First");
	profiles->CreateProfile("Second");
	ASSERT_NE(profiles->GetActiveProfile(), nullptr);
	EXPECT_EQ(profiles->GetActiveProfile()->GetName(), "Second");

	profiles->SelectProfile(0);
	EXPECT_EQ(profiles->GetActiveProfile(), &profiles->GetProfile(0));
}

TEST_F(SaveDataTest, ProfilesWithDamagedNamesAreSkippedWhenLoading)
{
	WriteFile(folder / "profiles.txt", "version=1\nprofileCount=3\nactiveProfile=2\n"
	                                   "profile.0.name=Luca\nprofile.0.bestScore=oops\n"
	                                   "profile.1.name=bad=name\n"
	                                   "profile.2.name=Rares\nprofile.2.unlockedLevels=0\n");

	const std::unique_ptr<IProfileManager> profiles = IProfileManager::Produce(folder / "profiles.txt");

	ASSERT_EQ(profiles->GetProfileCount(), 2u);
	EXPECT_EQ(profiles->GetProfile(0).GetBestScore(), 0);
	EXPECT_EQ(profiles->GetProfile(1).GetName(), "Rares");
	EXPECT_EQ(profiles->GetProfile(1).GetUnlockedLevelCount(), 1);
	EXPECT_EQ(profiles->GetActiveProfileIndex(), 1u);
}

TEST_F(SaveDataTest, LevelCatalogListsValidLevelsInFileNameOrder)
{
	WriteFile(folder / "1-2.txt", testlevels::MakeLevelText(testlevels::FlatGround()).replace(5, 10, "Second"));
	WriteFile(folder / "1-1.txt", testlevels::MakeLevelText(testlevels::FlatGround()));
	WriteFile(folder / "broken.txt", "name=Broken\n---\n...\n");
	WriteFile(folder / "notes.md", "not a level");

	const std::unique_ptr<valle::ILevelCatalog> catalog = valle::ILevelCatalog::Produce(folder);

	ASSERT_EQ(catalog->GetLevelCount(), 2u);
	EXPECT_EQ(catalog->GetLevelName(0), "Test level");
	EXPECT_EQ(catalog->GetLevelName(1), "Second");
	EXPECT_EQ(std::filesystem::path(catalog->GetLevelPath(1)).filename(), "1-2.txt");
}

TEST_F(SaveDataTest, LevelCatalogOfAMissingFolderIsEmpty)
{
	EXPECT_EQ(valle::ILevelCatalog::Produce(folder / "missing")->GetLevelCount(), 0u);
}

TEST(LevelCatalogTest, TheShippedLevelsStartWithTheFirstLevel)
{
	const std::unique_ptr<valle::ILevelCatalog> catalog =
	    valle::ILevelCatalog::Produce(testlevels::FindShippedLevelsDirectory());

	ASSERT_GE(catalog->GetLevelCount(), 1u);
	EXPECT_EQ(std::filesystem::path(catalog->GetLevelPath(0)).filename(), "1-1.txt");
}
