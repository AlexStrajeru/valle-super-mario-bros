#pragma once

#include <cstddef>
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

		// Factory method: creates a game that plays the level files in order (for example 1-1, then 1-2).
		// Static, so the UI never sees the concrete class; defined in VallE.Logic/src.
		// Throws std::invalid_argument when levelPaths is empty.
		static std::unique_ptr<IGame> Produce(const std::vector<std::string>& levelPaths);

		// Advances the game by deltaTime seconds (the real frame time). Internally the logic runs in fixed steps.
		virtual void Update(float deltaTime) = 0;
		virtual void PressAction(EInputAction action) = 0;
		virtual void ReleaseAction(EInputAction action) = 0;
		// Starts a new run from the first level (used after a game over): score, coins and lives go back to their
		// starting values and the player becomes Small. Observers get OnStatusChanged(Running); read the counters
		// again.
		virtual void Restart() = 0;
		// Moves on after LevelCompleted (for example from 1-1 to 1-2). Score, coins, lives and the player form carry
		// over; the level itself (player position, enemies, blocks) starts fresh.
		// Does nothing in any other status or when there is no next level.
		virtual void StartNextLevel() = 0;

		virtual EGameStatus GetStatus() const = 0;
		virtual int GetScore() const = 0;
		virtual int GetCoins() const = 0;
		virtual int GetLives() const = 0;
		// Whole seconds left on the level timer (rounded up). At zero the player dies; each level starts with
		// the time= value of its file.
		virtual int GetRemainingTime() const = 0;
		// False on the last level: after it the UI shows the final screen instead of the next level.
		virtual bool HasNextLevel() const = 0;
		// Zero-based position of the current level in the list given to Produce.
		virtual std::size_t GetLevelIndex() const = 0;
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
