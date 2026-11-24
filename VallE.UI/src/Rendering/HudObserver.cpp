#include "Rendering/HudObserver.h"

#include <format>

namespace
{
	constexpr unsigned int HudTextSize = 40;
	// Coins and time share the middle of the top edge.
	constexpr float CenterLabelOffset = 220.f;
} // namespace

HudObserver::HudObserver(const sf::Font& font, valle::IGame& game)
    : ScopedGameObserver(game), m_scoreLabel(font, "", HudTextSize, EAnchor::TopLeft),
      m_coinsLabel(font, "", HudTextSize, EAnchor::TopCenter, {-CenterLabelOffset, 0.f}),
      m_livesLabel(font, "", HudTextSize, EAnchor::TopRight),
      m_timeLabel(font, "", HudTextSize, EAnchor::TopCenter, {CenterLabelOffset, 0.f})
{
	ShowScore(game.GetScore());
	ShowCoins(game.GetCoins());
	ShowLives(game.GetLives());
	ShowTime(game.GetRemainingTime());
}

void HudObserver::Draw(sf::RenderTarget& target) const
{
	m_scoreLabel.Draw(target);
	m_coinsLabel.Draw(target);
	m_livesLabel.Draw(target);
	m_timeLabel.Draw(target);
}

void HudObserver::OnScoreChanged(int newScore)
{
	ShowScore(newScore);
}

void HudObserver::OnCoinCollected(int totalCoins)
{
	ShowCoins(totalCoins);
}

void HudObserver::OnPlayerDied(int livesLeft)
{
	ShowLives(livesLeft);
}

void HudObserver::OnTimeChanged(int secondsLeft)
{
	ShowTime(secondsLeft);
}

void HudObserver::OnLevelStarted()
{
	ShowScore(GetGame().GetScore());
	ShowCoins(GetGame().GetCoins());
	ShowLives(GetGame().GetLives());
	ShowTime(GetGame().GetRemainingTime());
}

void HudObserver::ShowScore(int score)
{
	m_scoreLabel.SetText(std::format("SCORE  {:06}", score));
}

void HudObserver::ShowCoins(int coins)
{
	m_coinsLabel.SetText(std::format("COINS  {:02}", coins));
}

void HudObserver::ShowTime(int seconds)
{
	m_timeLabel.SetText(std::format("TIME  {:03}", seconds));
}

void HudObserver::ShowLives(int lives)
{
	m_livesLabel.SetText(std::format("LIVES  {}", lives));
}
