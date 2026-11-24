#include "Input/InputMapper.h"

#include <algorithm>
#include <utility>

using valle::EInputAction;

namespace
{
	using Key = sf::Keyboard::Key;

	const std::pair<Key, EInputAction> DefaultBindings[] = {
	    {Key::Left, EInputAction::MoveLeft}, {Key::A, EInputAction::MoveLeft},    {Key::Right, EInputAction::MoveRight},
	    {Key::D, EInputAction::MoveRight},   {Key::Space, EInputAction::Jump},    {Key::Z, EInputAction::Jump},
	    {Key::W, EInputAction::Jump},        {Key::Up, EInputAction::Jump},       {Key::LShift, EInputAction::Run},
	    {Key::RShift, EInputAction::Run},    {Key::X, EInputAction::Run},         {Key::Down, EInputAction::Crouch},
	    {Key::S, EInputAction::Crouch},      {Key::LControl, EInputAction::Fire}, {Key::C, EInputAction::Fire},
	    {Key::Escape, EInputAction::Pause},  {Key::P, EInputAction::Pause},
	};
} // namespace

InputMapper::InputMapper()
{
	ResetToDefaults();
}

std::string InputMapper::GetActionName(EInputAction action)
{
	switch (action)
	{
	case EInputAction::MoveLeft:
		return "Move Left";
	case EInputAction::MoveRight:
		return "Move Right";
	case EInputAction::Jump:
		return "Jump";
	case EInputAction::Run:
		return "Run";
	case EInputAction::Crouch:
		return "Crouch";
	case EInputAction::Fire:
		return "Fire";
	case EInputAction::Pause:
		return "Pause";
	}
	return "";
}

std::string InputMapper::GetKeyName(sf::Keyboard::Key key)
{
	return sf::Keyboard::getDescription(sf::Keyboard::delocalize(key)).toAnsiString();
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

std::vector<sf::Keyboard::Key> InputMapper::GetKeys(EInputAction action) const
{
	std::vector<Key> keys;
	for (const auto& [key, boundAction] : m_bindings)
	{
		if (boundAction == action)
		{
			keys.push_back(key);
		}
	}
	return keys;
}

void InputMapper::SetKeys(EInputAction action, const std::vector<sf::Keyboard::Key>& keys)
{
	std::erase_if(m_bindings, [action](const auto& binding) { return binding.second == action; });
	for (const Key key : keys)
	{
		Bind(key, action);
	}
}

void InputMapper::ResetToDefaults()
{
	m_bindings.clear();
	for (const auto& [key, action] : DefaultBindings)
	{
		Bind(key, action);
	}
}

void InputMapper::LoadFrom(const valle::IPreferences& preferences)
{
	for (const EInputAction action : AllActions)
	{
		std::vector<Key> keys;
		for (const int keyCode : preferences.GetKeyBindings(action))
		{
			if (keyCode >= 0 && keyCode < static_cast<int>(sf::Keyboard::KeyCount))
			{
				keys.push_back(static_cast<Key>(keyCode));
			}
		}
		if (!keys.empty())
		{
			SetKeys(action, keys);
		}
	}
}

void InputMapper::SaveTo(valle::IPreferences& preferences) const
{
	for (const EInputAction action : AllActions)
	{
		const std::vector<Key> keys = GetKeys(action);
		std::vector<int> keyCodes;
		if (keys != GetDefaultKeys(action))
		{
			for (const Key key : keys)
			{
				keyCodes.push_back(static_cast<int>(key));
			}
		}
		// An empty list means "the defaults" to the preferences.
		preferences.SetKeyBindings(action, keyCodes);
	}
}

std::vector<sf::Keyboard::Key> InputMapper::GetDefaultKeys(EInputAction action)
{
	std::vector<Key> keys;
	for (const auto& [key, defaultAction] : DefaultBindings)
	{
		if (defaultAction == action)
		{
			keys.push_back(key);
		}
	}
	// Sorted like GetKeys, which walks the key-ordered map.
	std::ranges::sort(keys);
	return keys;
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
