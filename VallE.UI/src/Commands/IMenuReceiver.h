#pragma once

// Receiver of the main-menu commands. MainMenuScene implements it; tests use a mock.
class IMenuReceiver
{
public:
	virtual ~IMenuReceiver() = default;

	virtual void StartGame() = 0;
	virtual void OpenLevelSelect() = 0;
	virtual void OpenProfiles() = 0;
	virtual void OpenSettings() = 0;
	virtual void OpenAbout() = 0;
	virtual void QuitGame() = 0;
};
