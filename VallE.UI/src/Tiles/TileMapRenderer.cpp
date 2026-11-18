#include "Tiles/TileMapRenderer.h"

#include <algorithm>

namespace
{
	constexpr std::size_t VerticesPerTile = 6;
}

TileMapRenderer::TileMapRenderer(const TileAtlas& tileAtlas, sf::Vector2u sizeInTiles)
    : atlas(tileAtlas), size(sizeInTiles), cells(static_cast<std::size_t>(sizeInTiles.x) * sizeInTiles.y),
      vertices(sf::PrimitiveType::Triangles, cells.size() * VerticesPerTile)
{
}

TileMapRenderer TileMapRenderer::FromLevel(const TileAtlas& tileAtlas, const valle::ILevel& level)
{
	const sf::Vector2u levelSize(static_cast<unsigned int>(std::max(0, level.GetWidth())),
	                             static_cast<unsigned int>(std::max(0, level.GetHeight())));
	TileMapRenderer map(tileAtlas, levelSize);
	for (unsigned int row = 0; row < levelSize.y; ++row)
	{
		for (unsigned int column = 0; column < levelSize.x; ++column)
		{
			const valle::ETileType tileType = level.GetTile(static_cast<int>(column), static_cast<int>(row));
			map.SetTile({column, row}, GetTileArtFor(tileType));
		}
	}
	return map;
}

sf::Vector2u TileMapRenderer::GetSizeInTiles() const
{
	return size;
}

sf::Vector2f TileMapRenderer::GetSizeInPixels() const
{
	return sf::Vector2f(size) * static_cast<float>(atlas.GetTileSize());
}

void TileMapRenderer::SetTile(sf::Vector2u cell, std::optional<ETileArt> art)
{
	if (!Contains(cell))
	{
		return;
	}
	cells[GetCellIndex(cell)] = art;
	UpdateCellVertices(cell);
}

std::optional<ETileArt> TileMapRenderer::GetTile(sf::Vector2u cell) const
{
	return Contains(cell) ? cells[GetCellIndex(cell)] : std::nullopt;
}

void TileMapRenderer::SetColor(sf::Color tint)
{
	color = tint;
	for (std::size_t vertexIndex = 0; vertexIndex < vertices.getVertexCount(); ++vertexIndex)
	{
		vertices[vertexIndex].color = color;
	}
}

void TileMapRenderer::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	states.transform *= getTransform();
	states.texture = &atlas.GetTexture();
	target.draw(vertices, states);
}

bool TileMapRenderer::Contains(sf::Vector2u cell) const
{
	return cell.x < size.x && cell.y < size.y;
}

std::size_t TileMapRenderer::GetCellIndex(sf::Vector2u cell) const
{
	return static_cast<std::size_t>(cell.y) * size.x + cell.x;
}

void TileMapRenderer::UpdateCellVertices(sf::Vector2u cell)
{
	sf::Vertex* quad = &vertices[GetCellIndex(cell) * VerticesPerTile];
	const std::optional<ETileArt> art = cells[GetCellIndex(cell)];
	if (!art)
	{
		// Empty cells collapse to a zero-area triangle pair, so nothing is drawn.
		for (std::size_t corner = 0; corner < VerticesPerTile; ++corner)
		{
			quad[corner] = sf::Vertex{};
		}
		return;
	}

	const float tileSize = static_cast<float>(atlas.GetTileSize());
	const sf::Vector2f topLeft = sf::Vector2f(cell) * tileSize;
	const sf::Vector2f bottomRight = topLeft + sf::Vector2f(tileSize, tileSize);

	const sf::FloatRect textureRect(atlas.GetTextureRect(*art));
	const sf::Vector2f textureTopLeft = textureRect.position;
	const sf::Vector2f textureBottomRight = textureRect.position + textureRect.size;

	const sf::Vertex topLeftVertex{topLeft, color, textureTopLeft};
	const sf::Vertex topRightVertex{{bottomRight.x, topLeft.y}, color, {textureBottomRight.x, textureTopLeft.y}};
	const sf::Vertex bottomLeftVertex{{topLeft.x, bottomRight.y}, color, {textureTopLeft.x, textureBottomRight.y}};
	const sf::Vertex bottomRightVertex{bottomRight, color, textureBottomRight};

	quad[0] = topLeftVertex;
	quad[1] = topRightVertex;
	quad[2] = bottomLeftVertex;
	quad[3] = bottomLeftVertex;
	quad[4] = topRightVertex;
	quad[5] = bottomRightVertex;
}

std::optional<ETileArt> GetTileArtFor(valle::ETileType tileType)
{
	switch (tileType)
	{
	case valle::ETileType::Ground:
		return ETileArt::Ground;
	case valle::ETileType::HardBlock:
		return ETileArt::HardBlock;
	case valle::ETileType::Pipe:
		return ETileArt::Pipe;
	case valle::ETileType::FlagPole:
		return ETileArt::FlagPole;
	case valle::ETileType::Empty:
		break;
	}
	return std::nullopt;
}
