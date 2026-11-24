#pragma once

#include "VallE/IGame.h"
#include "VallE/IGameObserver.h"

// Base of the UI observers that live exactly as long as they watch one game (HUD, audio): registers in the
// constructor and unregisters in the destructor, so an observer can never outlive its registration.
class ScopedGameObserver : public valle::IGameObserver
{
public:
	ScopedGameObserver(const ScopedGameObserver&) = delete;
	ScopedGameObserver& operator=(const ScopedGameObserver&) = delete;

protected:
	// The game must outlive the observer.
	explicit ScopedGameObserver(valle::IGame& game) : m_game(game)
	{
		m_game.AddObserver(this);
	}

	~ScopedGameObserver() override
	{
		m_game.RemoveObserver(this);
	}

	valle::IGame& GetGame() const
	{
		return m_game;
	}

private:
	valle::IGame& m_game;
};
