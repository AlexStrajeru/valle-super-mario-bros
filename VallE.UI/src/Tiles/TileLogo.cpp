#include "Tiles/TileLogo.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
#include <string_view>

namespace
{
	constexpr unsigned int GlyphWidth = 3;
	constexpr unsigned int GlyphHeight = 5;
	constexpr unsigned int GlyphSpacing = 1;
	// Shadow offset as a fraction of a tile.
	constexpr float ShadowOffset = 0.3f;

	using Glyph = std::array<std::string_view, GlyphHeight>;

	// 3x5 pixel font: '#' places a brick tile.
	const Glyph& GetGlyph(char character)
	{
		static const Glyph LetterA = {".#.", "#.#", "###", "#.#", "#.#"};
		static const Glyph LetterE = {"###", "#..", "###", "#..", "###"};
		static const Glyph LetterL = {"#..", "#..", "#..", "#..", "###"};
		static const Glyph LetterV = {"#.#", "#.#", "#.#", "#.#", ".#."};
		static const Glyph Dash = {"...", "...", "###", "...", "..."};
		static const Glyph Space = {"...", "...", "...", "...", "..."};

		switch (character)
		{
		case 'A':
			return LetterA;
		case 'E':
			return LetterE;
		case 'L':
			return LetterL;
		case 'V':
			return LetterV;
		case '-':
			return Dash;
		case ' ':
			return Space;
		default:
			throw std::invalid_argument(std::string("TileLogo has no glyph for '") + character + "'");
		}
	}

	sf::Vector2u GetLogoSizeInTiles(const std::string& logoText)
	{
		const unsigned int glyphCount = static_cast<unsigned int>(logoText.size());
		const unsigned int columns = glyphCount == 0 ? 0 : glyphCount * (GlyphWidth + GlyphSpacing) - GlyphSpacing;
		return {columns, GlyphHeight};
	}

	// Largest whole-pixel tile size that fits the text and its shadow inside the bounds.
	unsigned int ComputeTileSize(const std::string& logoText, sf::Vector2f boundsSize)
	{
		const sf::Vector2f tiles =
		    sf::Vector2f(GetLogoSizeInTiles(logoText)) + sf::Vector2f(ShadowOffset, ShadowOffset);
		const float fittingSize = std::min(boundsSize.x / tiles.x, boundsSize.y / tiles.y);
		return std::max(1u, static_cast<unsigned int>(std::floor(fittingSize)));
	}

	void PlaceGlyphs(TileMapRenderer& map, const std::string& logoText)
	{
		for (std::size_t glyphIndex = 0; glyphIndex < logoText.size(); ++glyphIndex)
		{
			const Glyph& glyph = GetGlyph(logoText[glyphIndex]);
			const unsigned int glyphLeft = static_cast<unsigned int>(glyphIndex) * (GlyphWidth + GlyphSpacing);
			for (unsigned int row = 0; row < GlyphHeight; ++row)
			{
				for (unsigned int column = 0; column < GlyphWidth; ++column)
				{
					if (glyph[row][column] == '#')
					{
						map.SetTile({glyphLeft + column, row}, ETileArt::Brick);
					}
				}
			}
		}
	}
} // namespace

TileLogo::TileLogo(const std::string& logoText, sf::FloatRect bounds)
    : atlas(ComputeTileSize(logoText, bounds.size)), letters(atlas, GetLogoSizeInTiles(logoText)),
      shadow(atlas, GetLogoSizeInTiles(logoText))
{
	PlaceGlyphs(letters, logoText);
	PlaceGlyphs(shadow, logoText);
	shadow.SetColor(sf::Color(0, 0, 0, 140));

	// Centre the logo (including its shadow) in the bounds, snapped to whole pixels to keep tiles crisp.
	const float shadowPixels = std::round(ShadowOffset * static_cast<float>(atlas.GetTileSize()));
	const sf::Vector2f logoSize = letters.GetSizeInPixels() + sf::Vector2f(shadowPixels, shadowPixels);
	const sf::Vector2f centeredTopLeft = bounds.position + (bounds.size - logoSize) / 2.f;
	const sf::Vector2f topLeft(std::round(centeredTopLeft.x), std::round(centeredTopLeft.y));

	letters.setPosition(topLeft);
	shadow.setPosition(topLeft + sf::Vector2f(shadowPixels, shadowPixels));
}

void TileLogo::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	target.draw(shadow, states);
	target.draw(letters, states);
}
