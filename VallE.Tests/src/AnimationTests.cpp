#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>

#include "Sprites/AnimationClip.h"
#include "Sprites/Animator.h"
#include "Sprites/PlayerAnimation.h"
#include "Sprites/PlayerFrames.h"

namespace
{
	using PlayerFrames::EFrame;
	using PlayerFrames::ToIndex;
	using valle::EPlayerAction;

	constexpr float FrameSeconds = 1.f / 60.f;

	// Plays the player's animation for a number of drawn frames at a steady speed.
	void Play(PlayerAnimation& animation, EPlayerAction action, float speed, int frameCount, float& x)
	{
		for (int frame = 0; frame < frameCount; ++frame)
		{
			x += speed * FrameSeconds;
			animation.Update(action, x, FrameSeconds);
		}
	}

	int CountFrameChanges(EPlayerAction action, float speed)
	{
		PlayerAnimation animation;
		float x = 0.f;
		int changes = 0;
		for (int frame = 0; frame < 120; ++frame)
		{
			const std::size_t before = animation.GetFrame();
			Play(animation, action, speed, 1, x);
			changes += animation.GetFrame() != before ? 1 : 0;
		}
		return changes;
	}
} // namespace

TEST(AnimationClipTest, ShowsEachFrameForItsTime)
{
	const AnimationClip clip({4, 5, 6}, 0.1f);

	EXPECT_EQ(clip.GetFrameAt(0.05f), 4u);
	EXPECT_EQ(clip.GetFrameAt(0.15f), 5u);
	EXPECT_EQ(clip.GetFrameAt(0.25f), 6u);
}

TEST(AnimationClipTest, LoopingClipStartsAgain)
{
	const AnimationClip clip({4, 5, 6}, 0.1f);

	EXPECT_EQ(clip.GetFrameAt(0.35f), 4u);
}

TEST(AnimationClipTest, NonLoopingClipHoldsItsLastFrame)
{
	const AnimationClip clip({4, 5, 6}, 0.1f, false);

	EXPECT_EQ(clip.GetFrameAt(0.95f), 6u);
}

TEST(AnimationClipTest, NegativeTimeShowsTheFirstFrame)
{
	const AnimationClip clip({4, 5, 6}, 0.1f);

	EXPECT_EQ(clip.GetFrameAt(-1.f), 4u);
}

TEST(AnimationClipTest, RejectsNoFramesAndNonPositiveFrameTime)
{
	EXPECT_THROW(AnimationClip(std::vector<std::size_t>{}, 0.1f), std::invalid_argument);
	EXPECT_THROW(AnimationClip({1}, 0.f), std::invalid_argument);
}

TEST(AnimatorTest, ShowsFrameZeroBeforeAnyClip)
{
	const Animator animator;

	EXPECT_EQ(animator.GetFrame(), 0u);
}

TEST(AnimatorTest, AdvancesWithTimeScaledByTheRate)
{
	const AnimationClip clip({4, 5, 6}, 0.1f);
	Animator animator;
	animator.Play(clip);

	animator.Update(0.075f, 2.f);

	EXPECT_EQ(animator.GetFrame(), 5u);
}

TEST(AnimatorTest, PlayingTheSameClipAgainKeepsItsTime)
{
	const AnimationClip clip({4, 5, 6}, 0.1f);
	Animator animator;
	animator.Play(clip);
	animator.Update(0.15f);

	animator.Play(clip);

	EXPECT_EQ(animator.GetFrame(), 5u);
}

TEST(AnimatorTest, SwitchingClipStartsFromItsFirstFrame)
{
	const AnimationClip walk({4, 5, 6}, 0.1f);
	const AnimationClip jump({7, 8}, 0.1f);
	Animator animator;
	animator.Play(walk);
	animator.Update(0.15f);

	animator.Play(jump);

	EXPECT_EQ(animator.GetFrame(), 7u);
}

TEST(PlayerAnimationTest, EachActionShowsItsFrame)
{
	const struct
	{
		EPlayerAction action;
		EFrame frame;
	} cases[] = {
	    {EPlayerAction::Idle, EFrame::Idle},       {EPlayerAction::Crouching, EFrame::Crouch},
	    {EPlayerAction::Walking, EFrame::WalkContact}, {EPlayerAction::Running, EFrame::WalkContact},
	    {EPlayerAction::Skidding, EFrame::Skid},   {EPlayerAction::Jumping, EFrame::Jump},
	    {EPlayerAction::Falling, EFrame::Jump},    {EPlayerAction::Dead, EFrame::Dead},
	};
	for (const auto& testCase : cases)
	{
		PlayerAnimation animation;
		animation.Update(testCase.action, 0.f, FrameSeconds);

		EXPECT_EQ(animation.GetFrame(), ToIndex(testCase.frame)) << "action " << static_cast<int>(testCase.action);
	}
}

TEST(PlayerAnimationTest, WalkingCyclesThroughTheWalkFrames)
{
	PlayerAnimation animation;
	float x = 0.f;
	std::vector<std::size_t> seen;

	for (int frame = 0; frame < 30; ++frame)
	{
		Play(animation, EPlayerAction::Walking, 6.f, 1, x);
		seen.push_back(animation.GetFrame());
	}

	for (const EFrame walkFrame : {EFrame::WalkContact, EFrame::WalkPassing, EFrame::WalkStride})
	{
		EXPECT_NE(std::find(seen.begin(), seen.end(), ToIndex(walkFrame)), seen.end())
		    << "walk frame " << ToIndex(walkFrame) << " never shown";
	}
}

TEST(PlayerAnimationTest, RunningCyclesFasterThanWalkingSlowly)
{
	EXPECT_GT(CountFrameChanges(EPlayerAction::Running, 9.f), CountFrameChanges(EPlayerAction::Walking, 3.f));
}
