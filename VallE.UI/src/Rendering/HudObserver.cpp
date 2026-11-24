#include "Rendering/HudObserver.h"

#include <format>

namespace
{
	constexpr unsigned int HudTextSize = 40;
} // namespace

HudObserver::HudObserver(const sf::Font& font, valle::IGame& game)
    : ScopedGameObserver(game), m_scoreLabel(font, "", HudTextSize, EAnchor::TopLeft),
      m_coinsLabel(font, "", HudTextSize, EAnchor::TopCenter), m_livesLabel(font, "", HudTextSize, EAnchor::TopRight)
{
	ShowScore(game.GetScore());
	ShowCoins(game.GetCoins());
	ShowLives(game.GetLives());
}

void HudObserver::Draw(sf::RenderTarget& target) const
{
	m_scoreLabel.Draw(target);
	m_coinsLabel.Draw(target);
	m_livesLabel.Draw(target);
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

void HudObserver::OnStatusChanged(valle::EGameStatus newStatus)
{
	if (newStatus == valle::EGameStatus::Running)
	{
		ShowScore(GetGame().GetScore());
		ShowCoins(GetGame().GetCoins());
		ShowLives(GetGame().GetLives());
	}
}

void HudObserver::ShowScore(int score)
{
	m_scoreLabel.SetText(std::format("SCORE  {:06}", score));
}

void HudObserver::ShowCoins(int coins)
{
	m_coinsLabel.SetText(std::format("COINS  {:02}", coins));
}

void HudObserver::ShowLives(int lives)
{
	m_livesLabel.SetText(std::format("LIVES  {}", lives));
}
