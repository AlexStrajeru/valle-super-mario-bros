#pragma once

#include <SFML/Graphics.hpp>

#include <optional>
#include <vector>

#include "Tiles/ETileArt.h"
#include "Tiles/TileAtlas.h"
#include "VallE/ILevel.h"

// Grid of tiles drawn in a single draw call from a TileAtlas.
// One cell is one atlas tile; position, scale and the camera come from sf::Transformable and the view.
// The atlas must outlive the map.
class TileMapRenderer : public sf::Drawable, public sf::Transformable
{
public:
	TileMapRenderer(const TileAtlas& tileAtlas, sf::Vector2u sizeInTiles);

	// Builds the map that mirrors a logic level, cell by cell.
	static TileMapRenderer FromLevel(const TileAtlas& tileAtlas, const valle::ILevel& level);

	sf::Vector2u GetSizeInTiles() const;
	sf::Vector2f GetSizeInPixels() const;

	// std::nullopt clears the cell. Cells outside the map are ignored.
	void SetTile(sf::Vector2u cell, std::optional<ETileArt> art);
	std::optional<ETileArt> GetTile(sf::Vector2u cell) const;

	// Multiplies every tile by this colour, e.g. a translucent black for shadows.
	void SetColor(sf::Color tint);

private:
	void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	bool Contains(sf::Vector2u cell) const;
	std::size_t GetCellIndex(sf::Vector2u cell) const;
	void UpdateCellVertices(sf::Vector2u cell);

	const TileAtlas& atlas;
	sf::Vector2u size;
	std::vector<std::optional<ETileArt>> cells;
	sf::VertexArray vertices;
	sf::Color color = sf::Color::White;
};

// Picture used for a logic tile, or std::nullopt for tiles that draw nothing.
std::optional<ETileArt> GetTileArtFor(valle::ETileType tileType);
