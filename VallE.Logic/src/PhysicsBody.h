#pragma once

namespace valle
{
	// Axis-aligned hitbox with a velocity, in tiles and tiles per second.
	// The origin of the level is its top-left corner, +X points right and +Y points down;
	// (x, y) is the top-left corner of the hitbox.
	struct PhysicsBody
	{
		float x = 0.f;
		float y = 0.f;
		float width = 1.f;
		float height = 1.f;
		float velocityX = 0.f;
		float velocityY = 0.f;
		bool isGrounded = false;

		float GetRight() const
		{
			return x + width;
		}

		float GetBottom() const
		{
			return y + height;
		}

		float GetCenterX() const
		{
			return x + width / 2.f;
		}

		// The same body with another height and its bottom edge where it was (feet stay on the ground).
		PhysicsBody WithHeight(float newHeight) const
		{
			PhysicsBody resized = *this;
			resized.y = GetBottom() - newHeight;
			resized.height = newHeight;
			return resized;
		}
	};
} // namespace valle
