#pragma once

#include <stdexcept>
#include <string>

#include "Level.h"

namespace valle
{
	// Thrown for a level file that cannot be played; the message names the line and column.
	class LevelFormatError : public std::runtime_error
	{
	public:
		using std::runtime_error::runtime_error;
	};

	// Reads the plain-text level format (implementation plan, section 9.3), with no external library:
	//
	//   name=Level 1          header: key=value lines (name is required; time and background are optional)
	//   time=300
	//   ---                   separator
	//   ..........            15 rows of the same width (at least 35), one legend symbol per cell
	//
	// A level needs exactly one player start and at least one flagpole tile (the goal).
	class LevelParser
	{
	public:
		static constexpr int LevelHeight = 15;
		// The narrowest supported view is 20 tiles and the widest 35; a level must fill the widest one.
		static constexpr int MinimumLevelWidth = 35;

		static Level Parse(const std::string& text);
		// The error message starts with the path.
		static Level ParseFile(const std::string& path);
	};
} // namespace valle
