#pragma once

#include "Audio/AudioPlayer.h"
#include "Observers/ScopedGameObserver.h"

// Turns the game's events into sound effects and starts, pauses and stops the music with the game status
// (implementation plan, section 8.4).
class AudioObserver : public ScopedGameObserver
{
public:
	AudioObserver(AudioPlayer& audioPlayer, valle::IGame& game);

private:
	void OnEntityRemoved(const valle::IEntity& entity) override;
	void OnPlayerJumped() override;
	void OnPlayerFormChanged(valle::EPlayerForm newForm) override;
	void OnCoinCollected(int totalCoins) override;
	void OnEnemyDefeated(valle::EEntityType enemyType) override;
	void OnBlockHit(const valle::IEntity& block) override;
	void OnPlayerDied(int livesLeft) override;
	void OnStatusChanged(valle::EGameStatus newStatus) override;
	// The music stops when the player dies; it starts again with the level.
	void OnLevelStarted() override;

	AudioPlayer& m_audio;
};
