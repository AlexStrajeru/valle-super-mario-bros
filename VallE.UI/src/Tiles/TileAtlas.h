#pragma once

#include <SFML/Graphics.hpp>

#include <memory>

#include "Tiles/ETileArt.h"
#include "Tiles/ITileGenerator.h"

// One texture holding every tile, generated procedurally at the requested pixel size.
// Create a new atlas when the on-screen tile size changes (window resize, fullscreen toggle).
class TileAtlas
{
public:
	explicit TileAtlas(unsigned int tileSizeInPixels, unsigned int seed = 1);

	unsigned int GetTileSize() const;
	const sf::Texture& GetTexture() const;
	sf::IntRect GetTextureRect(ETileArt art) const;

	// Factory: the generator that paints the given tile.
	static std::unique_ptr<ITileGenerator> MakeGenerator(ETileArt art);

private:
	unsigned int tileSize;
	sf::Texture texture;
};
