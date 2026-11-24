#pragma once

#include <cstddef>
#include <optional>

#include "Sprites/AnimationClip.h"
#include "Sprites/Animator.h"
#include "VallE/EPlayerAction.h"
#include "VallE/EPlayerForm.h"

// What to draw for the player: which form's frames, and which frame.
struct PlayerPose
{
	valle::EPlayerForm form;
	// Index into PlayerFrames' frame sets (the same for every form).
	std::size_t frame;
};

// Chooses the player's pose from what the Logic reports: the action picks the clip, the walk and run cycles speed
// up with the horizontal speed (measured from how far the player moved since the last update), and a change of
// form flickers between the old and the new form for a moment.
class PlayerAnimation
{
public:
	PlayerAnimation();
	// The animator points at the clips owned here.
	PlayerAnimation(const PlayerAnimation&) = delete;
	PlayerAnimation& operator=(const PlayerAnimation&) = delete;

	void Update(valle::EPlayerAction action, valle::EPlayerForm form, float x, float deltaSeconds);
	// A level (re)started: the jump to the start position is not movement, and the new form shows at once.
	void Reset();
	PlayerPose GetPose() const;

private:
	const AnimationClip& ChooseClip(valle::EPlayerAction action) const;

	AnimationClip m_idle;
	AnimationClip m_walk;
	AnimationClip m_run;
	AnimationClip m_skid;
	AnimationClip m_jump;
	AnimationClip m_fall;
	AnimationClip m_crouch;
	AnimationClip m_dead;
	Animator m_animator;
	std::optional<float> m_previousX;
	// Smoothed, because the fixed logic steps move the player 0, 1 or 2 steps per drawn frame.
	std::optional<float> m_speed;
	std::optional<valle::EPlayerForm> m_form;
	valle::EPlayerForm m_previousForm = valle::EPlayerForm::Small;
	float m_transitionSecondsLeft = 0.f;
};
