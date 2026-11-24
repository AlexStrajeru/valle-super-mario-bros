#include "Sprites/AnimationClip.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

AnimationClip::AnimationClip(std::vector<std::size_t> frames, float secondsPerFrame, bool isLooping)
	: m_frames(std::move(frames)), m_secondsPerFrame(secondsPerFrame), m_isLooping(isLooping)
{
	if (m_frames.empty())
	{
		throw std::invalid_argument("An animation clip needs at least one frame");
	}
	if (!(m_secondsPerFrame > 0.f))
	{
		throw std::invalid_argument("An animation frame must last a positive time");
	}
}

std::size_t AnimationClip::GetFrameAt(float seconds) const
{
	const auto step = static_cast<std::size_t>(std::max(seconds, 0.f) / m_secondsPerFrame);
	const std::size_t index = m_isLooping ? step % m_frames.size() : std::min(step, m_frames.size() - 1);
	return m_frames[index];
}
