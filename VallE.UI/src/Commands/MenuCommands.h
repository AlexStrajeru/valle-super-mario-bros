#pragma once

#include "Commands/IMenuCommand.h"

class IMenuReceiver;

// One concrete command for each main-menu option. Each binds an invoker request to one receiver operation.

class StartGameCommand : public IMenuCommand
{
public:
	explicit StartGameCommand(IMenuReceiver& receiver);

	void Execute() override;

private:
	IMenuReceiver& m_receiver;
};

class OpenLevelSelectCommand : public IMenuCommand
{
public:
	explicit OpenLevelSelectCommand(IMenuReceiver& receiver);

	void Execute() override;

private:
	IMenuReceiver& m_receiver;
};

class OpenProfilesCommand : public IMenuCommand
{
public:
	explicit OpenProfilesCommand(IMenuReceiver& receiver);

	void Execute() override;

private:
	IMenuReceiver& m_receiver;
};

class OpenSettingsCommand : public IMenuCommand
{
public:
	explicit OpenSettingsCommand(IMenuReceiver& receiver);

	void Execute() override;

private:
	IMenuReceiver& m_receiver;
};

class OpenAboutCommand : public IMenuCommand
{
public:
	explicit OpenAboutCommand(IMenuReceiver& receiver);

	void Execute() override;

private:
	IMenuReceiver& m_receiver;
};

class QuitGameCommand : public IMenuCommand
{
public:
	explicit QuitGameCommand(IMenuReceiver& receiver);

	void Execute() override;

private:
	IMenuReceiver& m_receiver;
};
