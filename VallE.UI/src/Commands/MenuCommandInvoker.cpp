#include "Commands/MenuCommandInvoker.h"

#include "Commands/IMenuReceiver.h"
#include "Commands/MenuCommands.h"

MenuCommandInvoker::MenuCommandInvoker(IMenuReceiver& receiver)
{
	// Order must match the labels passed to the main-menu MenuList.
	m_commands.push_back(std::make_unique<StartGameCommand>(receiver));
	m_commands.push_back(std::make_unique<OpenLevelSelectCommand>(receiver));
	m_commands.push_back(std::make_unique<OpenProfilesCommand>(receiver));
	m_commands.push_back(std::make_unique<OpenSettingsCommand>(receiver));
	m_commands.push_back(std::make_unique<OpenAboutCommand>(receiver));
	m_commands.push_back(std::make_unique<QuitGameCommand>(receiver));
}

void MenuCommandInvoker::Invoke(std::size_t index)
{
	if (index < m_commands.size())
	{
		m_commands[index]->Execute();
	}
}

std::size_t MenuCommandInvoker::GetCommandCount() const
{
	return m_commands.size();
}
