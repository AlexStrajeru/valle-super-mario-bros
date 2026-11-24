#pragma once

#include <SFML/Graphics.hpp>

#include "Observers/ScopedGameObserver.h"
#include "Widgets/Label.h"

// The heads-up display: score, coins and lives along the top of the screen. Updated by the game's events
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
	// A restart resets every counter, so they are read again.
	void OnStatusChanged(valle::EGameStatus newStatus) override;

	void ShowScore(int score);
	void ShowCoins(int coins);
	void ShowLives(int lives);

	Label m_scoreLabel;
	Label m_coinsLabel;
	Label m_livesLabel;
};
