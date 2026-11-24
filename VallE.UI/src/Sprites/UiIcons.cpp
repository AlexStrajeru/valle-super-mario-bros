#include "Sprites/UiIcons.h"

namespace UiIcons
{
	const PixelArt& RightArrow()
	{
		// Built on first use, so there is no static initialisation order problem.
		static const PixelArt arrow({
			"KK......",
			"KWK.....",
			"KWWK....",
			"KWWWK...",
			"KWWWWK..",
			"KWWWWWK.",
			"KWWWWK..",
			"KWWWK...",
			"KWWK....",
			"KWK.....",
			"KK......",
		});
		return arrow;
	}
} // namespace UiIcons
