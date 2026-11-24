#pragma once

#include <SFML/Window.hpp>

#include <map>
#include <optional>
#include <set>
#include <vector>

#include "VallE/EInputAction.h"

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
	// Default bindings: arrows or WASD to move, Space / Z / W / Up to jump, Shift / X to run, Down / S to crouch,
	// Ctrl / C to throw a fireball, Escape / P to pause.
	InputMapper();

	// The key now triggers the action (replacing what it triggered before).
	void Bind(sf::Keyboard::Key key, valle::EInputAction action);
	void Unbind(sf::Keyboard::Key key);
	std::optional<valle::EInputAction> FindAction(sf::Keyboard::Key key) const;

	// Key presses and releases that change the held state of an action.
	std::optional<InputChange> HandleEvent(const sf::Event& event);
	// Releases every held action, e.g. when the window loses focus or another scene takes the input.
	std::vector<InputChange> ReleaseAll();

private:
	int CountHeldKeys(valle::EInputAction action) const;

	std::map<sf::Keyboard::Key, valle::EInputAction> m_bindings;
	std::set<sf::Keyboard::Key> m_heldKeys;
};
