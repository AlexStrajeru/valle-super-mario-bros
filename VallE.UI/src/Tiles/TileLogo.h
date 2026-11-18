#pragma once

#include <SFML/Graphics.hpp>

#include <string>

#include "Tiles/TileAtlas.h"
#include "Tiles/TileMapRenderer.h"

// Title text built from procedurally generated brick tiles, with a drop shadow.
// The tile size is chosen so the text fits the given box, so it stays sharp at any resolution.
class TileLogo : public sf::Drawable
{
public:
	// Supported characters: A, E, L, V, '-' and space. Throws std::invalid_argument for anything else.
	TileLogo(const std::string& logoText, sf::FloatRect bounds);

	// The tile maps point at this object's atlas, so it can be neither copied nor moved.
	TileLogo(const TileLogo&) = delete;
	TileLogo& operator=(const TileLogo&) = delete;

private:
	void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	TileAtlas atlas;
	TileMapRenderer letters;
	TileMapRenderer shadow;
};
