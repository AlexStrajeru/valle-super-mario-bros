#include "Sprites/PlayerAnimation.h"

#include <algorithm>
#include <cmath>

#include "Sprites/PlayerFrames.h"

namespace
{
	using PlayerFrames::EFrame;
	using PlayerFrames::ToIndex;

	constexpr float StepSecondsPerFrame = 0.1f;
	// Tiles per second at which the walk and run cycles play at their own pace (the player's top walking speed).
	constexpr float CycleReferenceSpeed = 6.f;
	constexpr float MinimumCycleRate = 0.5f;
	constexpr float MaximumCycleRate = 2.f;
	// How quickly the smoothed speed follows the measured one, per second.
	constexpr float SpeedSmoothing = 12.f;
	// Clips with a single frame never change, whatever the frame time.
	constexpr float StillSecondsPerFrame = 1.f;
	// Growing, shrinking or catching fire: the old and the new form take turns for this long.
	constexpr float FormTransitionSeconds = 0.6f;
	constexpr float FormFlickerSeconds = 0.1f;
} // namespace

PlayerAnimation::PlayerAnimation()
	: m_idle({ToIndex(EFrame::Idle)}, StillSecondsPerFrame),
	  m_walk({ToIndex(EFrame::WalkContact), ToIndex(EFrame::WalkPassing), ToIndex(EFrame::WalkStride),
	          ToIndex(EFrame::WalkPassing)},
	         StepSecondsPerFrame),
	  m_run({ToIndex(EFrame::RunReach), ToIndex(EFrame::RunPassing), ToIndex(EFrame::RunPush),
	         ToIndex(EFrame::RunPassing)},
	        StepSecondsPerFrame),
	  m_skid({ToIndex(EFrame::Skid)}, StillSecondsPerFrame),
	  m_jump({ToIndex(EFrame::Jump)}, StillSecondsPerFrame),
	  m_fall({ToIndex(EFrame::Fall)}, StillSecondsPerFrame),
	  m_crouch({ToIndex(EFrame::Crouch)}, StillSecondsPerFrame),
	  m_dead({ToIndex(EFrame::Dead)}, StillSecondsPerFrame, false)
{
}

void PlayerAnimation::Update(valle::EPlayerAction action, valle::EPlayerForm form, float x, float deltaSeconds)
{
	if (m_previousX && deltaSeconds > 0.f)
	{
		const float measuredSpeed = std::abs(x - *m_previousX) / deltaSeconds;
		const float blend = std::min(1.f, deltaSeconds * SpeedSmoothing);
		m_speed = m_speed ? *m_speed + (measuredSpeed - *m_speed) * blend : measuredSpeed;
	}
	m_previousX = x;

	if (m_form && *m_form != form)
	{
		m_previousForm = *m_form;
		m_transitionSecondsLeft = FormTransitionSeconds;
	}
	else
	{
		m_transitionSecondsLeft = std::max(0.f, m_transitionSecondsLeft - deltaSeconds);
	}
	m_form = form;

	const float rate =
	    m_speed ? std::clamp(*m_speed / CycleReferenceSpeed, MinimumCycleRate, MaximumCycleRate) : 1.f;
	m_animator.Play(ChooseClip(action));
	m_animator.Update(deltaSeconds, rate);
}

void PlayerAnimation::Reset()
{
	m_previousX.reset();
	m_speed.reset();
	m_form.reset();
	m_transitionSecondsLeft = 0.f;
}

PlayerPose PlayerAnimation::GetPose() const
{
	const valle::EPlayerForm form = m_form.value_or(valle::EPlayerForm::Small);
	// Counted from the end of the transition, so it always finishes on the new form.
	const bool isShowingPreviousForm =
	    m_transitionSecondsLeft > 0.f && static_cast<int>(m_transitionSecondsLeft / FormFlickerSeconds) % 2 == 1;
	return {isShowingPreviousForm ? m_previousForm : form, m_animator.GetFrame()};
}

const AnimationClip& PlayerAnimation::ChooseClip(valle::EPlayerAction action) const
{
	switch (action)
	{
	case valle::EPlayerAction::Walking:
		return m_walk;
	case valle::EPlayerAction::Running:
		return m_run;
	case valle::EPlayerAction::Skidding:
		return m_skid;
	case valle::EPlayerAction::Jumping:
		return m_jump;
	case valle::EPlayerAction::Falling:
		return m_fall;
	case valle::EPlayerAction::Crouching:
		return m_crouch;
	case valle::EPlayerAction::Dead:
		return m_dead;
	case valle::EPlayerAction::Idle:
		break;
	}
	return m_idle;
}
