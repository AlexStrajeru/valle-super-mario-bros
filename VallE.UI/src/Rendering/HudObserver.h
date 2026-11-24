#pragma once

#include <SFML/Graphics.hpp>

#include "Observers/ScopedGameObserver.h"
#include "Widgets/Label.h"

// The heads-up display: score, coins, time and lives along the top of the screen. Updated by the game's events
// (Observer pattern) instead of polling.
class HudObserver : public ScopedGameObserver
{
public:
	HudObserver(const sf::Font& font, valle::IGame& game);

	// Draws in the view currently set on the target (the UI view).
	void Draw(sf::RenderTarget& target) const;

private:
	void OnScoreChanged(int newScore) override;
	void OnCoinCollected(int totalCoins) override;
	void OnPlayerDied(int livesLeft) override;
	void OnTimeChanged(int secondsLeft) override;
	// A restart, the next level or a death resets counters, so they are all read again.
	void OnLevelStarted() override;

	void ShowScore(int score);
	void ShowCoins(int coins);
	void ShowLives(int lives);
	void ShowTime(int seconds);

	Label m_scoreLabel;
	Label m_coinsLabel;
	Label m_livesLabel;
	Label m_timeLabel;
};
