#pragma once

// Command interface: a menu action encapsulated as an object. The invoker executes it without knowing
// which receiver operation it triggers.
class IMenuCommand
{
public:
	virtual ~IMenuCommand() = default;

	// Runs the action. Implementations must not keep UI state that the scene does not own.
	virtual void Execute() = 0;
};
