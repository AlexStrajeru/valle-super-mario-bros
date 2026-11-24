#pragma once

#include <SFML/Audio.hpp>

#include <vector>

enum class EWaveform
{
	Square,
	Triangle,
	Noise
};

// One sound in a sequence: a pitch that slides from start to end over the duration.
// A frequency of 0 is a rest.
struct Tone
{
	float startFrequency;
	float endFrequency;
	float duration;
	EWaveform waveform = EWaveform::Square;
};

// Builds the game's sounds from waveforms, the way the tiles are drawn procedurally: no audio files are needed
// until the asset pack arrives (decision D1), and nothing copyrighted can slip in.
class SoundSynthesizer
{
public:
	static constexpr unsigned int SampleRate = 44100;

	// Frequency in hertz of a MIDI note number (69 is A4, 440 Hz); 0 stays 0 so it can mark a rest.
	static float GetNoteFrequency(int midiNote);
	// Tones one after another, each with a short fade in and out so they do not click.
	static std::vector<float> Render(const std::vector<Tone>& tones, float amplitude);
	// Adds the second voice onto the first; the result is as long as the longer one.
	static std::vector<float> Mix(std::vector<float> first, const std::vector<float>& second);
	static sf::SoundBuffer ToBuffer(const std::vector<float>& samples);
};
