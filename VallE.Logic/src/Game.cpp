#include "Game.h"

#include <stdexcept>
#include <utility>

namespace valle
{
	std::unique_ptr<IGame> IGame::Produce(const std::vector<std::string>& levelPaths)
	{
		return std::make_unique<Game>(levelPaths);
	}

	Game::Game(std::vector<std::string> levelPaths) : m_levelPaths(std::move(levelPaths))
	{
		if (m_levelPaths.empty())
		{
			throw std::invalid_argument("A game needs at least one level");
		}
		LoadLevel(0);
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
		m_score = 0;
		m_coins = 0;
		m_lives = StartingLives;
		// shortcut: the player form is not reset because Player does not exist yet; set it to Small here in Phase 2.
		LoadLevel(0);
		SetStatus(EGameStatus::Running);
	}

	void Game::StartNextLevel()
	{
		if (m_status != EGameStatus::LevelCompleted || !HasNextLevel())
		{
			return;
		}
		// Score, coins, lives and the player form are run-wide, so they are deliberately left untouched.
		LoadLevel(m_levelIndex + 1);
		SetStatus(EGameStatus::Running);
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

	bool Game::HasNextLevel() const
	{
		return m_levelIndex + 1 < m_levelPaths.size();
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

	void Game::CompleteLevel()
	{
		if (m_status == EGameStatus::Running)
		{
			SetStatus(EGameStatus::LevelCompleted);
		}
	}

	void Game::LoseLife()
	{
		if (m_lives == 0)
		{
			return;
		}
		--m_lives;
		const int livesLeft = m_lives;
		m_observerList.NotifyAll([livesLeft](IGameObserver& observer) { observer.OnPlayerDied(livesLeft); });
		if (m_lives == 0)
		{
			SetStatus(EGameStatus::GameOver);
		}
	}

	std::size_t Game::GetLevelIndex() const
	{
		return m_levelIndex;
	}

	void Game::LoadLevel(std::size_t levelIndex)
	{
		// shortcut: the level file m_levelPaths[levelIndex] is not parsed yet; LevelParser arrives in Phase 2.
		m_levelIndex = levelIndex;
	}

	void Game::SetStatus(EGameStatus newStatus)
	{
		if (m_status == newStatus)
		{
			return;
		}
		m_status = newStatus;
		m_observerList.NotifyAll([newStatus](IGameObserver& observer) { observer.OnStatusChanged(newStatus); });
	}
} // namespace valle
