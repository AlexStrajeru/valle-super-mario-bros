#pragma once

namespace valle
{
	// What the player is doing right now; the UI uses it to choose the animation clip.
	enum class EPlayerAction
	{
		Idle,
		Walking,
		Running,
		Skidding,
		Jumping,
		Falling,
		Crouching,
		Dead
	};
} // namespace valle
