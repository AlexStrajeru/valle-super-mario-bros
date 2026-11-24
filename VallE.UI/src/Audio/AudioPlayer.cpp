#include "Audio/AudioPlayer.h"

#include <vector>

#include "Audio/SoundSynthesizer.h"

namespace
{
	constexpr float EffectAmplitude = 0.35f;
	constexpr float MelodyAmplitude = 0.18f;
	constexpr float BassAmplitude = 0.22f;
	// Seconds per eighth note of the music (140 beats per minute).
	constexpr float EighthNote = 60.f / 140.f / 2.f;

	std::vector<Tone> MakeNotes(const std::vector<int>& midiNotes, float noteDuration, EWaveform waveform)
	{
		std::vector<Tone> tones;
		for (const int note : midiNotes)
		{
			const float frequency = SoundSynthesizer::GetNoteFrequency(note);
			tones.push_back({frequency, frequency, noteDuration, waveform});
		}
		return tones;
	}

	std::vector<Tone> MakeEffectTones(ESound sound)
	{
		switch (sound)
		{
		case ESound::Jump:
			return {{330.f, 880.f, 0.15f}};
		case ESound::Coin:
			return {{1320.f, 1320.f, 0.05f}, {1760.f, 1760.f, 0.18f}};
		case ESound::Stomp:
			return {{500.f, 120.f, 0.12f}};
		case ESound::Bump:
			return {{110.f, 80.f, 0.09f, EWaveform::Triangle}};
		case ESound::BrickBreak:
			return {{1.f, 1.f, 0.22f, EWaveform::Noise}};
		case ESound::PowerUp:
			return MakeNotes({72, 76, 79, 84, 88}, 0.06f, EWaveform::Square);
		case ESound::PowerDown:
			return MakeNotes({79, 75, 72, 67}, 0.07f, EWaveform::Square);
		case ESound::Death:
			return {{700.f, 700.f, 0.15f}, {0.f, 0.f, 0.1f}, {700.f, 90.f, 0.8f}};
		case ESound::LevelComplete:
			return MakeNotes({72, 76, 79, 84, 84}, 0.13f, EWaveform::Square);
		case ESound::GameOver:
			return MakeNotes({67, 64, 60, 60}, 0.3f, EWaveform::Triangle);
		}
		return {};
	}

	// An original four-bar loop: square-wave melody in eighth notes over a triangle bass in quarter notes.
	sf::SoundBuffer MakeMusicBuffer()
	{
		const std::vector<int> melody = {
		    72, 0,  76, 79, 76, 0,  74, 72, // bar 1
		    74, 0,  77, 81, 79, 77, 76, 74, // bar 2
		    72, 0,  76, 79, 84, 79, 76, 79, // bar 3
		    77, 76, 74, 71, 72, 0,  0,  0,  // bar 4
		};
		const std::vector<int> bass = {48, 55, 48, 55, 50, 57, 50, 57, 48, 55, 52, 55, 53, 55, 48, 43};
		return SoundSynthesizer::ToBuffer(SoundSynthesizer::Mix(
		    SoundSynthesizer::Render(MakeNotes(melody, EighthNote, EWaveform::Square), MelodyAmplitude),
		    SoundSynthesizer::Render(MakeNotes(bass, 2.f * EighthNote, EWaveform::Triangle), BassAmplitude)));
	}
} // namespace

AudioPlayer::AudioPlayer(int musicVolume, int effectsVolume) : m_musicBuffer(MakeMusicBuffer()), m_music(m_musicBuffer)
{
	for (const ESound sound :
	     {ESound::Jump, ESound::Coin, ESound::Stomp, ESound::Bump, ESound::BrickBreak, ESound::PowerUp,
	      ESound::PowerDown, ESound::Death, ESound::LevelComplete, ESound::GameOver})
	{
		const sf::SoundBuffer& buffer =
		    m_effectBuffers
		        .emplace(sound,
		                 SoundSynthesizer::ToBuffer(SoundSynthesizer::Render(MakeEffectTones(sound), EffectAmplitude)))
		        .first->second;
		m_effects.emplace(sound, sf::Sound(buffer));
	}
	m_music.setLooping(true);
	SetMusicVolume(musicVolume);
	SetEffectsVolume(effectsVolume);
}

void AudioPlayer::Play(ESound sound)
{
	m_effects.at(sound).play();
}

void AudioPlayer::PlayMusic()
{
	if (m_music.getStatus() != sf::SoundSource::Status::Playing)
	{
		m_music.play();
	}
}

void AudioPlayer::PauseMusic()
{
	m_music.pause();
}

void AudioPlayer::StopMusic()
{
	m_music.stop();
}

void AudioPlayer::SetMusicVolume(int volume)
{
	m_music.setVolume(static_cast<float>(volume));
}

void AudioPlayer::SetEffectsVolume(int volume)
{
	for (auto& [sound, effect] : m_effects)
	{
		effect.setVolume(static_cast<float>(volume));
	}
}
