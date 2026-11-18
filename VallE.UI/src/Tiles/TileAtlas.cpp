#include "Tiles/TileAtlas.h"

#include <stdexcept>

#include "Tiles/TileGenerators.h"

namespace
{
	unsigned int GetAtlasIndex(ETileArt art)
	{
		return static_cast<unsigned int>(art);
	}
} // namespace

TileAtlas::TileAtlas(unsigned int tileSizeInPixels, unsigned int seed) : tileSize(tileSizeInPixels)
{
	if (tileSize == 0)
	{
		throw std::invalid_argument("Tile size must be at least one pixel");
	}

	// Tiles side by side in a single row, in the order of AllTileArts.
	const unsigned int tileCount = static_cast<unsigned int>(AllTileArts.size());
	sf::Image image({tileSize * tileCount, tileSize}, sf::Color::Transparent);
	for (const ETileArt art : AllTileArts)
	{
		TileCanvas canvas(image, {GetAtlasIndex(art) * tileSize, 0u}, tileSize);
		MakeGenerator(art)->Generate(canvas, seed + GetAtlasIndex(art) * 101u);
	}

	if (!texture.loadFromImage(image))
	{
		throw std::runtime_error("Could not create the tile atlas texture");
	}
}

unsigned int TileAtlas::GetTileSize() const
{
	return tileSize;
}

const sf::Texture& TileAtlas::GetTexture() const
{
	return texture;
}

sf::IntRect TileAtlas::GetTextureRect(ETileArt art) const
{
	const int size = static_cast<int>(tileSize);
	return {{static_cast<int>(GetAtlasIndex(art)) * size, 0}, {size, size}};
}

std::unique_ptr<ITileGenerator> TileAtlas::MakeGenerator(ETileArt art)
{
	switch (art)
	{
	case ETileArt::Ground:
		return std::make_unique<GroundTileGenerator>();
	case ETileArt::Brick:
		return std::make_unique<BrickTileGenerator>();
	case ETileArt::HardBlock:
		return std::make_unique<HardBlockTileGenerator>();
	case ETileArt::Pipe:
		return std::make_unique<PipeTileGenerator>();
	case ETileArt::FlagPole:
		return std::make_unique<FlagPoleTileGenerator>();
	}
	throw std::invalid_argument("Unknown tile art");
}
