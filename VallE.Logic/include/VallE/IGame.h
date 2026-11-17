#pragma once

#include <memory>
#include <string>
#include <vector>

#include "VallE/EGameStatus.h"
#include "VallE/EInputAction.h"
#include "VallE/IEntity.h"
#include "VallE/IGameObserver.h"
#include "VallE/ILevel.h"
#include "VallE/IPlayer.h"

namespace valle
{
	// Entry point of the game logic, the only object the UI talks to.
	// Three channels: commands (Update, PressAction, ...), state queries (Get...) and events (IGameObserver).
	class IGame
	{
	public:
		virtual ~IGame() = default;

		// Factory method: creates a game for the level file at levelPath.
		// Static, so the UI never sees the concrete class; defined in VallE.Logic/src.
		static std::unique_ptr<IGame> Produce(const std::string& levelPath);

		// Advances the game by deltaTime seconds (the real frame time). Internally the logic runs in fixed steps.
		virtual void Update(float deltaTime) = 0;
		virtual void PressAction(EInputAction action) = 0;
		virtual void ReleaseAction(EInputAction action) = 0;
		// Starts the current level again (used after a game over).
		virtual void Restart() = 0;

		virtual EGameStatus GetStatus() const = 0;
		virtual int GetScore() const = 0;
		virtual int GetCoins() const = 0;
		virtual int GetLives() const = 0;
		virtual const IPlayer& GetPlayer() const = 0;
		// Pointers owned by the game, valid until the next call to Update or Restart.
		virtual std::vector<const IEntity*> GetEntities() const = 0;
		virtual const ILevel& GetLevel() const = 0;

		// The game does not own its observers. An observer must be removed before it is destroyed.
		// Adding the same observer twice has no effect; nullptr is ignored.
		virtual void AddObserver(IGameObserver* observer) = 0;
		virtual void RemoveObserver(IGameObserver* observer) = 0;
	};
} // namespace valle
