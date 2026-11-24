#include "Sprites/CharacterSkins.h"

#include <algorithm>
#include <optional>

namespace CharacterSkins
{
	sf::Color GetColor(const CharacterSkin& skin, valle::EPlayerForm form, char key)
	{
		const bool isFire = form == valle::EPlayerForm::Fire;
		switch (key)
		{
		case 'K':
			return sf::Color(40, 24, 16);
		case 'S':
			return sf::Color(252, 196, 148);
		case 'H':
			return sf::Color(112, 60, 24);
		case 'W':
			return sf::Color(252, 252, 252);
		case 'C':
			return isFire ? skin.fireCap : skin.cap;
		case 'O':
			return isFire ? skin.fireOveralls : skin.overalls;
		default:
			return sf::Color::Transparent;
		}
	}

	std::size_t GetActiveCharacter(const valle::IProfileManager& profiles)
	{
		const std::optional<std::size_t> active = profiles.GetActiveProfileIndex();
		if (!active)
		{
			return 0;
		}
		const auto stored = static_cast<std::size_t>(std::max(0, profiles.GetProfile(*active).GetCharacterIndex()));
		return std::min(stored, All.size() - 1);
	}
} // namespace CharacterSkins
