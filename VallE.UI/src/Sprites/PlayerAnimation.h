#pragma once

#include <cstddef>
#include <optional>

#include "Sprites/AnimationClip.h"
#include "Sprites/Animator.h"
#include "VallE/EPlayerAction.h"

// Chooses the player's frame from what the Logic reports: the action picks the clip, and the walk cycle
// speeds up with the horizontal speed, measured from how far the player moved since the last update.
class PlayerAnimation
{
public:
	PlayerAnimation();
	// The animator points at the clips owned here.
	PlayerAnimation(const PlayerAnimation&) = delete;
	PlayerAnimation& operator=(const PlayerAnimation&) = delete;

	void Update(valle::EPlayerAction action, float x, float deltaSeconds);
	// Index into PlayerFrames' frame sets (the same for every form).
	std::size_t GetFrame() const;

private:
	const AnimationClip& ChooseClip(valle::EPlayerAction action) const;

	AnimationClip m_idle;
	AnimationClip m_walk;
	AnimationClip m_skid;
	AnimationClip m_jump;
	AnimationClip m_crouch;
	AnimationClip m_dead;
	Animator m_animator;
	std::optional<float> m_previousX;
	// Smoothed, because the fixed logic steps move the player 0, 1 or 2 steps per drawn frame.
	std::optional<float> m_speed;
};
