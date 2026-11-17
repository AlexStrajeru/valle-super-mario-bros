#pragma once

#include "VallE/EEntityType.h"
#include "VallE/EGameStatus.h"
#include "VallE/EPlayerForm.h"
#include "VallE/IEntity.h"

namespace valle
{
	// Receives the discrete events of a game (Observer pattern). Implemented in the UI (HUD, audio, effects)
	// and mocked in the tests. Continuous state (positions, sizes) is not sent as events: it is polled from IGame.
	//
	// Every method has an empty default implementation, so an observer overrides only the events it needs
	// (for example the audio observer ignores OnScoreChanged). The entity references are valid only for the
	// duration of the call: do not store them.
	class IGameObserver
	{
	public:
		virtual ~IGameObserver() = default;

		virtual void OnEntitySpawned(const IEntity& /*entity*/)
		{
		}

		virtual void OnEntityRemoved(const IEntity& /*entity*/)
		{
		}

		virtual void OnPlayerJumped()
		{
		}

		virtual void OnPlayerFormChanged(EPlayerForm /*newForm*/)
		{
		}

		virtual void OnCoinCollected(int /*totalCoins*/)
		{
		}

		virtual void OnScoreChanged(int /*newScore*/)
		{
		}

		// Points awarded at a world position (in tiles), for the floating score numbers.
		virtual void OnPointsAwarded(int /*points*/, float /*x*/, float /*y*/)
		{
		}

		virtual void OnEnemyDefeated(EEntityType /*enemyType*/)
		{
		}

		virtual void OnBlockHit(const IEntity& /*block*/)
		{
		}

		virtual void OnPlayerDied(int /*livesLeft*/)
		{
		}

		virtual void OnStatusChanged(EGameStatus /*newStatus*/)
		{
		}
	};
} // namespace valle
