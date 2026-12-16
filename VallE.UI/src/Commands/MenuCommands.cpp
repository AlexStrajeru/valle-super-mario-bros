#include "Commands/MenuCommands.h"

#include "Commands/IMenuReceiver.h"

StartGameCommand::StartGameCommand(IMenuReceiver& receiver) : m_receiver(receiver)
{
}

void StartGameCommand::Execute()
{
	m_receiver.StartGame();
}

OpenLevelSelectCommand::OpenLevelSelectCommand(IMenuReceiver& receiver) : m_receiver(receiver)
{
}

void OpenLevelSelectCommand::Execute()
{
	m_receiver.OpenLevelSelect();
}

OpenProfilesCommand::OpenProfilesCommand(IMenuReceiver& receiver) : m_receiver(receiver)
{
}

void OpenProfilesCommand::Execute()
{
	m_receiver.OpenProfiles();
}

OpenSettingsCommand::OpenSettingsCommand(IMenuReceiver& receiver) : m_receiver(receiver)
{
}

void OpenSettingsCommand::Execute()
{
	m_receiver.OpenSettings();
}

OpenAboutCommand::OpenAboutCommand(IMenuReceiver& receiver) : m_receiver(receiver)
{
}

void OpenAboutCommand::Execute()
{
	m_receiver.OpenAbout();
}

QuitGameCommand::QuitGameCommand(IMenuReceiver& receiver) : m_receiver(receiver)
{
}

void QuitGameCommand::Execute()
{
	m_receiver.QuitGame();
}
