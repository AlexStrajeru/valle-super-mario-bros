#pragma once

#include <cstddef>
#include <vector>

// A sequence of frame numbers shown one after another, each for the same time.
// A looping clip starts again after its last frame; any other clip stays on its last frame.
class AnimationClip
{
public:
	// Throws std::invalid_argument for no frames or a frame time that is not positive.
	AnimationClip(std::vector<std::size_t> frames, float secondsPerFrame, bool isLooping = true);

	// The frame shown after the clip has played for the given time (negative times count as zero).
	std::size_t GetFrameAt(float seconds) const;

private:
	std::vector<std::size_t> m_frames;
	float m_secondsPerFrame;
	bool m_isLooping;
};
