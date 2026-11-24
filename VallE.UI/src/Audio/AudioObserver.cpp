#include "Audio/AudioObserver.h"

AudioObserver::AudioObserver(AudioPlayer& audioPlayer, valle::IGame& game)
    : ScopedGameObserver(game), m_audio(audioPlayer)
{
}

void AudioObserver::OnEntityRemoved(const valle::IEntity& entity)
{
	if (entity.GetType() == valle::EEntityType::BrickBlock)
	{
		m_audio.Play(ESound::BrickBreak);
	}
}

void AudioObserver::OnPlayerJumped()
{
	m_audio.Play(ESound::Jump);
}

void AudioObserver::OnPlayerFormChanged(valle::EPlayerForm newForm)
{
	m_audio.Play(newForm == valle::EPlayerForm::Small ? ESound::PowerDown : ESound::PowerUp);
}

void AudioObserver::OnCoinCollected(int /*totalCoins*/)
{
	m_audio.Play(ESound::Coin);
}

void AudioObserver::OnEnemyDefeated(valle::EEntityType /*enemyType*/)
{
	m_audio.Play(ESound::Stomp);
}

void AudioObserver::OnBlockHit(const valle::IEntity& /*block*/)
{
	m_audio.Play(ESound::Bump);
}

void AudioObserver::OnPlayerDied(int /*livesLeft*/)
{
	m_audio.StopMusic();
	m_audio.Play(ESound::Death);
}

void AudioObserver::OnLevelStarted()
{
	m_audio.PlayMusic();
}

void AudioObserver::OnStatusChanged(valle::EGameStatus newStatus)
{
	switch (newStatus)
	{
	case valle::EGameStatus::Running:
		m_audio.PlayMusic();
		break;
	case valle::EGameStatus::Paused:
		m_audio.PauseMusic();
		break;
	case valle::EGameStatus::LevelCompleted:
		m_audio.StopMusic();
		m_audio.Play(ESound::LevelComplete);
		break;
	case valle::EGameStatus::GameOver:
		m_audio.StopMusic();
		m_audio.Play(ESound::GameOver);
		break;
	}
}
