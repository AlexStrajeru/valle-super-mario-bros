#pragma once

#include <SFML/Window.hpp>

#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "VallE/EInputAction.h"
#include "VallE/IPreferences.h"

// A change of an action's held state, to forward to IGame::PressAction / ReleaseAction.
struct InputChange
{
	valle::EInputAction action;
	bool isPressed;
};

// Turns physical keys into the abstract actions of the logic, with rebindable bindings
// (implementation plan, section 4.3). Several keys may share an action: the action stays held until the last
// of its keys is released, and the keyboard's auto-repeat never presses an action twice.
// A gamepad becomes another input source here later; the logic is unaffected.
class InputMapper
{
public:
	// Every action, in the order the controls page lists them.
	static constexpr valle::EInputAction AllActions[] = {
	    valle::EInputAction::MoveLeft, valle::EInputAction::MoveRight, valle::EInputAction::Jump,
	    valle::EInputAction::Run,      valle::EInputAction::Crouch,    valle::EInputAction::Fire,
	    valle::EInputAction::Pause,
	};

	// Default bindings: arrows or WASD to move, Space / Z / W / Up to jump, Shift / X to run, Down / S to crouch,
	// Ctrl / C to throw a fireball, Escape / P to pause.
	InputMapper();

	static std::string GetActionName(valle::EInputAction action);
	// The keyboard's own name for the key ("Space", "Left"), in the system's keyboard layout.
	static std::string GetKeyName(sf::Keyboard::Key key);

	// The key now triggers the action (replacing what it triggered before).
	void Bind(sf::Keyboard::Key key, valle::EInputAction action);
	void Unbind(sf::Keyboard::Key key);
	std::optional<valle::EInputAction> FindAction(sf::Keyboard::Key key) const;
	std::vector<sf::Keyboard::Key> GetKeys(valle::EInputAction action) const;
	// The action is triggered by exactly these keys; they stop triggering any other action.
	void SetKeys(valle::EInputAction action, const std::vector<sf::Keyboard::Key>& keys);
	void ResetToDefaults();

	// Applies the rebindings stored in the preferences; actions without stored keys keep the defaults.
	// Stored codes that are not keyboard keys are ignored.
	void LoadFrom(const valle::IPreferences& preferences);
	// Stores the actions whose keys differ from the defaults, and forgets the others.
	void SaveTo(valle::IPreferences& preferences) const;

	// Key presses and releases that change the held state of an action.
	std::optional<InputChange> HandleEvent(const sf::Event& event);
	// Releases every held action, e.g. when the window loses focus or another scene takes the input.
	std::vector<InputChange> ReleaseAll();

private:
	static std::vector<sf::Keyboard::Key> GetDefaultKeys(valle::EInputAction action);

	int CountHeldKeys(valle::EInputAction action) const;

	std::map<sf::Keyboard::Key, valle::EInputAction> m_bindings;
	std::set<sf::Keyboard::Key> m_heldKeys;
};
