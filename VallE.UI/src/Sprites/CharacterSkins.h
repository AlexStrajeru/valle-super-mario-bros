#pragma once

#include <SFML/Graphics/Color.hpp>

#include <array>
#include <string_view>

#include "VallE/EPlayerForm.h"

// One playable character: the shared player frames painted with its own colours,
// and a second pair of colours for the fire form.
struct CharacterSkin
{
	std::string_view name;
	sf::Color cap;      // 'C' in PlayerFrames
	sf::Color overalls; // 'O' in PlayerFrames
	sf::Color fireCap;
	sf::Color fireOveralls;
};

namespace CharacterSkins
{
	inline constexpr std::array<CharacterSkin, 4> All = {{
		{"RED", sf::Color(216, 40, 0), sf::Color(40, 80, 200), sf::Color(252, 152, 56), sf::Color(216, 40, 0)},
		{"GREEN", sf::Color(56, 168, 56), sf::Color(120, 56, 168), sf::Color(252, 252, 252), sf::Color(56, 168, 56)},
		{"GOLD", sf::Color(248, 184, 0), sf::Color(36, 36, 44), sf::Color(252, 252, 252), sf::Color(216, 40, 0)},
		{"AQUA", sf::Color(0, 184, 216), sf::Color(196, 204, 216), sf::Color(252, 252, 252), sf::Color(0, 120, 216)},
	}};

	// The colour of one PlayerFrames key for this character in this form; transparent for '.' and unknown keys.
	sf::Color GetColor(const CharacterSkin& skin, valle::EPlayerForm form, char key);
} // namespace CharacterSkins
