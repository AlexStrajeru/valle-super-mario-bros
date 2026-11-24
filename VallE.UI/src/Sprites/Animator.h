#pragma once

#include <cstddef>

#include "Sprites/AnimationClip.h"

// Plays one clip at a time for one entity and remembers how long it has been playing.
class Animator
{
public:
	// Starts the clip from its first frame, unless it is the clip already playing.
	// The animator keeps a pointer to the clip, so the clip must outlive it.
	void Play(const AnimationClip& clip);
	// Advances the clip; the rate scales time (2 plays twice as fast).
	void Update(float deltaSeconds, float rate = 1.f);
	// The current frame; 0 before any clip has been played.
	std::size_t GetFrame() const;

private:
	const AnimationClip* m_clip = nullptr;
	float m_seconds = 0.f;
};
