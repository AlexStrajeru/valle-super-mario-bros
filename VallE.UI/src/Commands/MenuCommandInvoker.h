#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "Commands/IMenuCommand.h"

class IMenuReceiver;

// Invoker: owns the main-menu commands in visual order and executes the one selected by the menu.
// The menu scene deals only with an index; it does not switch on the option or know command details.
class MenuCommandInvoker
{
public:
	explicit MenuCommandInvoker(IMenuReceiver& receiver);

	// Executes the command at index. An out-of-range index is ignored.
	void Invoke(std::size_t index);

	std::size_t GetCommandCount() const;

private:
	std::vector<std::unique_ptr<IMenuCommand>> m_commands;
};
