#include "Sprites/PlayerAnimation.h"

#include <algorithm>
#include <cmath>

#include "Sprites/PlayerFrames.h"

namespace
{
	using PlayerFrames::EFrame;
	using PlayerFrames::ToIndex;

	constexpr float WalkSecondsPerFrame = 0.1f;
	// Tiles per second at which the walk cycle plays at its own pace (the player's top walking speed).
	constexpr float WalkCycleReferenceSpeed = 6.f;
	constexpr float MinimumWalkRate = 0.5f;
	constexpr float MaximumWalkRate = 2.f;
	// How quickly the smoothed speed follows the measured one, per second.
	constexpr float SpeedSmoothing = 12.f;
	// Clips with a single frame never change, whatever the frame time.
	constexpr float StillSecondsPerFrame = 1.f;
} // namespace

PlayerAnimation::PlayerAnimation()
	: m_idle({ToIndex(EFrame::Idle)}, StillSecondsPerFrame),
	  m_walk({ToIndex(EFrame::WalkContact), ToIndex(EFrame::WalkPassing), ToIndex(EFrame::WalkStride),
	          ToIndex(EFrame::WalkPassing)},
	         WalkSecondsPerFrame),
	  m_skid({ToIndex(EFrame::Skid)}, StillSecondsPerFrame),
	  m_jump({ToIndex(EFrame::Jump)}, StillSecondsPerFrame),
	  m_crouch({ToIndex(EFrame::Crouch)}, StillSecondsPerFrame),
	  m_dead({ToIndex(EFrame::Dead)}, StillSecondsPerFrame, false)
{
}

void PlayerAnimation::Update(valle::EPlayerAction action, float x, float deltaSeconds)
{
	if (m_previousX && deltaSeconds > 0.f)
	{
		const float measuredSpeed = std::abs(x - *m_previousX) / deltaSeconds;
		const float blend = std::min(1.f, deltaSeconds * SpeedSmoothing);
		m_speed = m_speed ? *m_speed + (measuredSpeed - *m_speed) * blend : measuredSpeed;
	}
	m_previousX = x;

	const float rate =
	    m_speed ? std::clamp(*m_speed / WalkCycleReferenceSpeed, MinimumWalkRate, MaximumWalkRate) : 1.f;
	m_animator.Play(ChooseClip(action));
	m_animator.Update(deltaSeconds, rate);
}

std::size_t PlayerAnimation::GetFrame() const
{
	return m_animator.GetFrame();
}

const AnimationClip& PlayerAnimation::ChooseClip(valle::EPlayerAction action) const
{
	switch (action)
	{
	case valle::EPlayerAction::Walking:
	case valle::EPlayerAction::Running:
		return m_walk;
	case valle::EPlayerAction::Skidding:
		return m_skid;
	case valle::EPlayerAction::Jumping:
	case valle::EPlayerAction::Falling:
		return m_jump;
	case valle::EPlayerAction::Crouching:
		return m_crouch;
	case valle::EPlayerAction::Dead:
		return m_dead;
	case valle::EPlayerAction::Idle:
		break;
	}
	return m_idle;
}
