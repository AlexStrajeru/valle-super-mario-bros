#pragma once

namespace valle
{
	// Visual state of an entity, so the UI can pick the right sprite without guessing from movement.
	// Not every state applies to every entity type.
	enum class EEntityState
	{
		Normal,
		Stomped,
		KnockedOut,
		InShell,
		ShellSliding,
		Used
	};
} // namespace valle
