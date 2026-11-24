#include "Audio/SoundSynthesizer.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numbers>
#include <stdexcept>

namespace
{
	constexpr float FadeDuration = 0.004f;

	float SampleWaveform(EWaveform waveform, float phase, std::uint32_t& noiseState)
	{
		switch (waveform)
		{
		case EWaveform::Square:
			return phase < 0.5f ? 1.f : -1.f;
		case EWaveform::Triangle:
			return phase < 0.5f ? 4.f * phase - 1.f : 3.f - 4.f * phase;
		case EWaveform::Noise:
			// Fixed-seed linear congruential generator: the same noise on every run.
			noiseState = noiseState * 1664525u + 1013904223u;
			return static_cast<float>(noiseState >> 8) / static_cast<float>(1u << 23) - 1.f;
		}
		return 0.f;
	}
} // namespace

float SoundSynthesizer::GetNoteFrequency(int midiNote)
{
	return midiNote == 0 ? 0.f : 440.f * std::pow(2.f, static_cast<float>(midiNote - 69) / 12.f);
}

std::vector<float> SoundSynthesizer::Render(const std::vector<Tone>& tones, float amplitude)
{
	std::vector<float> samples;
	std::uint32_t noiseState = 12345u;
	for (const Tone& tone : tones)
	{
		const auto sampleCount = static_cast<std::size_t>(tone.duration * static_cast<float>(SampleRate));
		float phase = 0.f;
		for (std::size_t index = 0; index < sampleCount; ++index)
		{
			const float time = static_cast<float>(index) / static_cast<float>(SampleRate);
			const float progress = static_cast<float>(index) / static_cast<float>(sampleCount);
			const float frequency = tone.startFrequency + (tone.endFrequency - tone.startFrequency) * progress;
			if (frequency <= 0.f)
			{
				samples.push_back(0.f);
				continue;
			}
			const float fade = std::min({1.f, time / FadeDuration, (tone.duration - time) / FadeDuration});
			samples.push_back(SampleWaveform(tone.waveform, phase, noiseState) * amplitude * fade);
			phase = std::fmod(phase + frequency / static_cast<float>(SampleRate), 1.f);
		}
	}
	return samples;
}

std::vector<float> SoundSynthesizer::Mix(std::vector<float> first, const std::vector<float>& second)
{
	first.resize(std::max(first.size(), second.size()), 0.f);
	for (std::size_t index = 0; index < second.size(); ++index)
	{
		first[index] += second[index];
	}
	return first;
}

sf::SoundBuffer SoundSynthesizer::ToBuffer(const std::vector<float>& samples)
{
	std::vector<std::int16_t> pcm;
	pcm.reserve(samples.size());
	for (const float sample : samples)
	{
		pcm.push_back(static_cast<std::int16_t>(std::clamp(sample, -1.f, 1.f) * 32767.f));
	}
	sf::SoundBuffer buffer;
	if (!buffer.loadFromSamples(pcm.data(), pcm.size(), 1, SampleRate, {sf::SoundChannel::Mono}))
	{
		throw std::runtime_error("Cannot create a sound buffer");
	}
	return buffer;
}
