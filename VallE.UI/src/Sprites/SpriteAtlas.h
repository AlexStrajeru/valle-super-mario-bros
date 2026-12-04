#pragma once

#include <SFML/Graphics.hpp>

#include <cstddef>

#include "VallE/EPlayerForm.h"

// Every player frame painted once at its art size (16 px per tile), one column per frame. Each character has a
// band of three strips: small (16 px tall), big and fire (32 px tall each).
// Nearest-pixel sampling keeps it crisp at any window size, so it is never rebuilt.
class SpriteAtlas
{
public:
	// Throws std::runtime_error when the texture cannot be created.
	SpriteAtlas();

	const sf::Texture& GetTexture() const;
	// A player frame (index into PlayerFrames' frame sets) of a character (index into CharacterSkins::All).
	sf::IntRect GetPlayerRect(std::size_t skinIndex, valle::EPlayerForm form, std::size_t frameIndex) const;
	// That frame as a sprite whose origin is at the feet (bottom centre), at art scale (one pixel per unit).
	sf::Sprite MakePlayerSprite(std::size_t skinIndex, valle::EPlayerForm form, std::size_t frameIndex) const;

private:
	sf::Texture m_texture;
};
