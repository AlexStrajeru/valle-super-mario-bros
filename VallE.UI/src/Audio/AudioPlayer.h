#pragma once

#include <SFML/Audio.hpp>

#include <map>

enum class ESound
{
	Jump,
	Coin,
	Stomp,
	Bump,
	BrickBreak,
	PowerUp,
	PowerDown,
	Death,
	LevelComplete,
	GameOver
};

// Plays the sound effects and the looping music (implementation plan, section 8.4), at the volumes of the
// preferences. All sounds are synthesized once at start-up by SoundSynthesizer.
class AudioPlayer
{
public:
	// Volumes from 0 to 100, as stored by IPreferences.
	AudioPlayer(int musicVolume, int effectsVolume);

	AudioPlayer(const AudioPlayer&) = delete;
	AudioPlayer& operator=(const AudioPlayer&) = delete;

	// Restarts the effect if it is already playing.
	void Play(ESound sound);
	// Resumes paused music, restarts stopped music, leaves playing music alone.
	void PlayMusic();
	void PauseMusic();
	void StopMusic();

	void SetMusicVolume(int volume);
	void SetEffectsVolume(int volume);

private:
	// Declared before the sounds that play them.
	std::map<ESound, sf::SoundBuffer> m_effectBuffers;
	sf::SoundBuffer m_musicBuffer;
	std::map<ESound, sf::Sound> m_effects;
	sf::Sound m_music;
};
