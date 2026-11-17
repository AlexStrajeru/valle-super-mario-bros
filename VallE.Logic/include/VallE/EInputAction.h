#pragma once

namespace valle
{
	// Abstract player actions. The UI maps physical keys to these; the logic never sees keys.
	enum class EInputAction
	{
		MoveLeft,
		MoveRight,
		Jump,
		Run,
		Crouch,
		Fire,
		Pause
	};
} // namespace valle
