// Checks the inheritance contract between IEntity and IPlayer: a class can implement IEntity through an
// entity base class and IPlayer at the same time without ambiguity. This is how the internal Player is built
// (Entity implements IEntity, Player derives from Entity and implements IPlayer).

#include <gtest/gtest.h>

#include <type_traits>

#include "VallE/IEntity.h"
#include "VallE/IPlayer.h"

static_assert(!std::is_base_of_v<valle::IEntity, valle::IPlayer>,
			  "IPlayer must not inherit IEntity, otherwise Player gets two IEntity subobjects");

namespace
{
	class StubEntity : public valle::IEntity
	{
	public:
		int GetId() const override
		{
			return 1;
		}

		valle::EEntityType GetType() const override
		{
			return valle::EEntityType::Player;
		}

		valle::EEntityState GetState() const override
		{
			return valle::EEntityState::Normal;
		}

		float GetX() const override
		{
			return 3.0f;
		}

		float GetY() const override
		{
			return 12.0f;
		}

		float GetWidth() const override
		{
			return 0.75f;
		}

		float GetHeight() const override
		{
			return 1.0f;
		}

		valle::EDirection GetFacing() const override
		{
			return valle::EDirection::Right;
		}

		bool IsActive() const override
		{
			return true;
		}
	};

	class StubPlayer : public StubEntity, public valle::IPlayer
	{
	public:
		const valle::IEntity& AsEntity() const override
		{
			return *this;
		}

		valle::EPlayerForm GetForm() const override
		{
			return valle::EPlayerForm::Small;
		}

		valle::EPlayerAction GetAction() const override
		{
			return valle::EPlayerAction::Idle;
		}

		bool IsGrounded() const override
		{
			return true;
		}

		bool IsInvincible() const override
		{
			return false;
		}
	};
} // namespace

TEST(ApiInheritanceTest, PlayerAsEntityReturnsTheSameObject)
{
	StubPlayer player;
	const valle::IPlayer& asPlayer = player;
	const valle::IEntity& asEntity = player;

	EXPECT_EQ(&asPlayer.AsEntity(), &asEntity);
}

TEST(ApiInheritanceTest, PlayerEntityViewExposesPosition)
{
	StubPlayer player;
	const valle::IPlayer& asPlayer = player;

	EXPECT_EQ(asPlayer.AsEntity().GetType(), valle::EEntityType::Player);
	EXPECT_FLOAT_EQ(asPlayer.AsEntity().GetX(), 3.0f);
	EXPECT_FLOAT_EQ(asPlayer.AsEntity().GetY(), 12.0f);
}
