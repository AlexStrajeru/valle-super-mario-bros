#include "Game.h"

#include <stdexcept>

namespace valle
{
	std::unique_ptr<IGame> IGame::Produce(const std::string& /*levelPath*/)
	{
		// The level file is not read yet: LevelParser arrives in Phase 2.
		return std::make_unique<Game>();
	}

	void Game::Update(float /*deltaTime*/)
	{
	}

	void Game::PressAction(EInputAction /*action*/)
	{
	}

	void Game::ReleaseAction(EInputAction /*action*/)
	{
	}

	void Game::Restart()
	{
	}

	EGameStatus Game::GetStatus() const
	{
		return m_status;
	}

	int Game::GetScore() const
	{
		return m_score;
	}

	int Game::GetCoins() const
	{
		return m_coins;
	}

	int Game::GetLives() const
	{
		return m_lives;
	}

	const IPlayer& Game::GetPlayer() const
	{
		throw std::logic_error("Game::GetPlayer is not implemented yet");
	}

	std::vector<const IEntity*> Game::GetEntities() const
	{
		return {};
	}

	const ILevel& Game::GetLevel() const
	{
		throw std::logic_error("Game::GetLevel is not implemented yet");
	}

	void Game::AddObserver(IGameObserver* observer)
	{
		m_observerList.Add(observer);
	}

	void Game::RemoveObserver(IGameObserver* observer)
	{
		m_observerList.Remove(observer);
	}
} // namespace valle
