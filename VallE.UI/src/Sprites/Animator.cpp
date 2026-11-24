#include "Sprites/Animator.h"

void Animator::Play(const AnimationClip& clip)
{
	if (m_clip != &clip)
	{
		m_clip = &clip;
		m_seconds = 0.f;
	}
}

void Animator::Update(float deltaSeconds, float rate)
{
	m_seconds += deltaSeconds * rate;
}

std::size_t Animator::GetFrame() const
{
	return m_clip != nullptr ? m_clip->GetFrameAt(m_seconds) : 0;
}
