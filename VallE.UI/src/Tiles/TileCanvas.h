#pragma once

#include <SFML/Graphics.hpp>

// Square drawing area for one tile inside a larger image (the atlas).
// Coordinates are tile-local pixels; anything outside the tile is ignored, so generators never need to clip.
class TileCanvas
{
public:
	TileCanvas(sf::Image& targetImage, sf::Vector2u tileOrigin, unsigned int tileSize);

	unsigned int GetSize() const;
	// Converts a fraction of the tile edge to pixels, never less than one pixel,
	// so details stay visible at any resolution.
	unsigned int ToPixels(float fractionOfTile) const;

	sf::Color GetPixel(unsigned int x, unsigned int y) const;
	void SetPixel(unsigned int x, unsigned int y, sf::Color color);
	void FillRectangle(unsigned int left, unsigned int top, unsigned int width, unsigned int height, sf::Color color);
	void Fill(sf::Color color);

	// Light top/left edges and dark bottom/right edges: the raised block look.
	void DrawBevel(unsigned int thickness, sf::Color lightColor, sf::Color darkColor);
	// Lightens or darkens a random share of the opaque pixels to break up flat colour.
	void Speckle(unsigned int seed, float density, float strength);

private:
	bool Contains(unsigned int x, unsigned int y) const;

	sf::Image& image;
	sf::Vector2u origin;
	unsigned int edgeLength;
};

// Deterministic hash noise in [0, 1): the same inputs give the same tile on every machine and every run.
float HashNoise(unsigned int x, unsigned int y, unsigned int seed);

// Multiplies the RGB channels by the factor (clamped to 0..255), keeping alpha.
sf::Color ShadeColor(sf::Color color, float factor);
