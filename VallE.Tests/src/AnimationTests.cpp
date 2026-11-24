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
	using valle::EPlayerForm;

	constexpr float FrameSeconds = 1.f / 60.f;

	// Plays the player's animation for a number of drawn frames at a steady speed.
	void Play(PlayerAnimation& animation, EPlayerAction action, float speed, int frameCount, float& x,
	          EPlayerForm form = EPlayerForm::Small)
	{
		for (int frame = 0; frame < frameCount; ++frame)
		{
			x += speed * FrameSeconds;
			animation.Update(action, form, x, FrameSeconds);
		}
	}

	std::vector<std::size_t> CollectFrames(EPlayerAction action, float speed)
	{
		PlayerAnimation animation;
		float x = 0.f;
		std::vector<std::size_t> seen;
		for (int frame = 0; frame < 30; ++frame)
		{
			Play(animation, action, speed, 1, x);
			seen.push_back(animation.GetPose().frame);
		}
		return seen;
	}

	bool Contains(const std::vector<std::size_t>& frames, EFrame frame)
	{
		return std::find(frames.begin(), frames.end(), ToIndex(frame)) != frames.end();
	}

	int CountFrameChanges(EPlayerAction action, float speed)
	{
		PlayerAnimation animation;
		float x = 0.f;
		int changes = 0;
		for (int frame = 0; frame < 120; ++frame)
		{
			const std::size_t before = animation.GetPose().frame;
			Play(animation, action, speed, 1, x);
			changes += animation.GetPose().frame != before ? 1 : 0;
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
	    {EPlayerAction::Idle, EFrame::Idle},           {EPlayerAction::Crouching, EFrame::Crouch},
	    {EPlayerAction::Walking, EFrame::WalkContact}, {EPlayerAction::Running, EFrame::RunReach},
	    {EPlayerAction::Skidding, EFrame::Skid},       {EPlayerAction::Jumping, EFrame::Jump},
	    {EPlayerAction::Falling, EFrame::Fall},        {EPlayerAction::Dead, EFrame::Dead},
	};
	for (const auto& testCase : cases)
	{
		PlayerAnimation animation;
		animation.Update(testCase.action, EPlayerForm::Small, 0.f, FrameSeconds);

		EXPECT_EQ(animation.GetPose().frame, ToIndex(testCase.frame)) << "action " << static_cast<int>(testCase.action);
	}
}

TEST(PlayerAnimationTest, WalkingCyclesThroughTheWalkFrames)
{
	const std::vector<std::size_t> seen = CollectFrames(EPlayerAction::Walking, 6.f);

	for (const EFrame walkFrame : {EFrame::WalkContact, EFrame::WalkPassing, EFrame::WalkStride})
	{
		EXPECT_TRUE(Contains(seen, walkFrame)) << "walk frame " << ToIndex(walkFrame) << " never shown";
	}
	EXPECT_FALSE(Contains(seen, EFrame::RunReach));
}

TEST(PlayerAnimationTest, RunningCyclesThroughTheRunFrames)
{
	const std::vector<std::size_t> seen = CollectFrames(EPlayerAction::Running, 9.f);

	for (const EFrame runFrame : {EFrame::RunReach, EFrame::RunPassing, EFrame::RunPush})
	{
		EXPECT_TRUE(Contains(seen, runFrame)) << "run frame " << ToIndex(runFrame) << " never shown";
	}
	EXPECT_FALSE(Contains(seen, EFrame::WalkContact));
}

TEST(PlayerAnimationTest, RunningCyclesFasterThanWalkingSlowly)
{
	EXPECT_GT(CountFrameChanges(EPlayerAction::Running, 9.f), CountFrameChanges(EPlayerAction::Walking, 3.f));
}

TEST(PlayerAnimationTest, ShowsTheReportedFormWhenNothingChanges)
{
	PlayerAnimation animation;
	float x = 0.f;

	Play(animation, EPlayerAction::Idle, 0.f, 5, x, EPlayerForm::Big);

	EXPECT_EQ(animation.GetPose().form, EPlayerForm::Big);
}

TEST(PlayerAnimationTest, GrowingFlickersBetweenTheOldAndNewFormThenSettles)
{
	PlayerAnimation animation;
	float x = 0.f;
	Play(animation, EPlayerAction::Idle, 0.f, 1, x, EPlayerForm::Small);

	bool isSmallShown = false;
	bool isBigShown = false;
	for (int frame = 0; frame < 30; ++frame)
	{
		Play(animation, EPlayerAction::Idle, 0.f, 1, x, EPlayerForm::Big);
		isSmallShown = isSmallShown || animation.GetPose().form == EPlayerForm::Small;
		isBigShown = isBigShown || animation.GetPose().form == EPlayerForm::Big;
	}
	EXPECT_TRUE(isSmallShown);
	EXPECT_TRUE(isBigShown);

	Play(animation, EPlayerAction::Idle, 0.f, 30, x, EPlayerForm::Big);
	EXPECT_EQ(animation.GetPose().form, EPlayerForm::Big);
}

// After a death the level starts again with a small player: that is not a shrink to animate.
TEST(PlayerAnimationTest, ResetShowsTheNewFormAtOnce)
{
	PlayerAnimation animation;
	float x = 0.f;
	Play(animation, EPlayerAction::Dead, 0.f, 5, x, EPlayerForm::Big);

	animation.Reset();
	Play(animation, EPlayerAction::Idle, 0.f, 1, x, EPlayerForm::Small);

	EXPECT_EQ(animation.GetPose().form, EPlayerForm::Small);
}
