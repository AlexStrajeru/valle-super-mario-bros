#include "Input/InputMapper.h"

#include <algorithm>
#include <utility>

using valle::EInputAction;

InputMapper::InputMapper()
{
	using Key = sf::Keyboard::Key;
	const std::pair<Key, EInputAction> defaults[] = {
	    {Key::Left, EInputAction::MoveLeft}, {Key::A, EInputAction::MoveLeft},    {Key::Right, EInputAction::MoveRight},
	    {Key::D, EInputAction::MoveRight},   {Key::Space, EInputAction::Jump},    {Key::Z, EInputAction::Jump},
	    {Key::W, EInputAction::Jump},        {Key::Up, EInputAction::Jump},       {Key::LShift, EInputAction::Run},
	    {Key::RShift, EInputAction::Run},    {Key::X, EInputAction::Run},         {Key::Down, EInputAction::Crouch},
	    {Key::S, EInputAction::Crouch},      {Key::LControl, EInputAction::Fire}, {Key::C, EInputAction::Fire},
	    {Key::Escape, EInputAction::Pause},  {Key::P, EInputAction::Pause},
	};
	for (const auto& [key, action] : defaults)
	{
		Bind(key, action);
	}
}

void InputMapper::Bind(sf::Keyboard::Key key, EInputAction action)
{
	m_bindings[key] = action;
}

void InputMapper::Unbind(sf::Keyboard::Key key)
{
	m_bindings.erase(key);
}

std::optional<EInputAction> InputMapper::FindAction(sf::Keyboard::Key key) const
{
	const auto binding = m_bindings.find(key);
	return binding == m_bindings.end() ? std::nullopt : std::optional<EInputAction>(binding->second);
}

std::optional<InputChange> InputMapper::HandleEvent(const sf::Event& event)
{
	if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
	{
		const std::optional<EInputAction> action = FindAction(keyPressed->code);
		if (!action || !m_heldKeys.insert(keyPressed->code).second)
		{
			// Unbound key, or the keyboard's auto-repeat of a key that is already held.
			return std::nullopt;
		}
		if (CountHeldKeys(*action) == 1)
		{
			return InputChange{*action, true};
		}
	}
	else if (const auto* keyReleased = event.getIf<sf::Event::KeyReleased>())
	{
		const std::optional<EInputAction> action = FindAction(keyReleased->code);
		if (!action || m_heldKeys.erase(keyReleased->code) == 0)
		{
			return std::nullopt;
		}
		if (CountHeldKeys(*action) == 0)
		{
			return InputChange{*action, false};
		}
	}
	return std::nullopt;
}

std::vector<InputChange> InputMapper::ReleaseAll()
{
	std::set<EInputAction> heldActions;
	for (const sf::Keyboard::Key key : m_heldKeys)
	{
		if (const std::optional<EInputAction> action = FindAction(key))
		{
			heldActions.insert(*action);
		}
	}
	m_heldKeys.clear();

	std::vector<InputChange> releases;
	for (const EInputAction action : heldActions)
	{
		releases.push_back({action, false});
	}
	return releases;
}

int InputMapper::CountHeldKeys(EInputAction action) const
{
	return static_cast<int>(
	    std::ranges::count_if(m_heldKeys, [this, action](sf::Keyboard::Key key) { return FindAction(key) == action; }));
}
