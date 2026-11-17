#include "Tiles/TileCanvas.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

TileCanvas::TileCanvas(sf::Image& targetImage, sf::Vector2u tileOrigin, unsigned int tileSize)
    : image(targetImage), origin(tileOrigin), edgeLength(tileSize)
{
}

unsigned int TileCanvas::GetSize() const
{
	return edgeLength;
}

unsigned int TileCanvas::ToPixels(float fractionOfTile) const
{
	const float pixels = std::round(fractionOfTile * static_cast<float>(edgeLength));
	return std::max(1u, static_cast<unsigned int>(pixels));
}

sf::Color TileCanvas::GetPixel(unsigned int x, unsigned int y) const
{
	return Contains(x, y) ? image.getPixel(origin + sf::Vector2u(x, y)) : sf::Color::Transparent;
}

void TileCanvas::SetPixel(unsigned int x, unsigned int y, sf::Color color)
{
	if (Contains(x, y))
	{
		image.setPixel(origin + sf::Vector2u(x, y), color);
	}
}

void TileCanvas::FillRectangle(unsigned int left, unsigned int top, unsigned int width, unsigned int height,
                               sf::Color color)
{
	const unsigned int right = std::min(left + width, edgeLength);
	const unsigned int bottom = std::min(top + height, edgeLength);
	for (unsigned int y = top; y < bottom; ++y)
	{
		for (unsigned int x = left; x < right; ++x)
		{
			SetPixel(x, y, color);
		}
	}
}

void TileCanvas::Fill(sf::Color color)
{
	FillRectangle(0, 0, edgeLength, edgeLength, color);
}

void TileCanvas::DrawBevel(unsigned int thickness, sf::Color lightColor, sf::Color darkColor)
{
	for (unsigned int y = 0; y < edgeLength; ++y)
	{
		for (unsigned int x = 0; x < edgeLength; ++x)
		{
			const unsigned int distanceToTopLeft = std::min(x, y);
			const unsigned int distanceToBottomRight = std::min(edgeLength - 1 - x, edgeLength - 1 - y);
			if (distanceToBottomRight < thickness && distanceToBottomRight <= distanceToTopLeft)
			{
				SetPixel(x, y, darkColor);
			}
			else if (distanceToTopLeft < thickness)
			{
				SetPixel(x, y, lightColor);
			}
		}
	}
}

void TileCanvas::Speckle(unsigned int seed, float density, float strength)
{
	for (unsigned int y = 0; y < edgeLength; ++y)
	{
		for (unsigned int x = 0; x < edgeLength; ++x)
		{
			const sf::Color current = GetPixel(x, y);
			if (current.a == 0 || HashNoise(x, y, seed) >= density)
			{
				continue;
			}
			const bool lighten = HashNoise(x, y, seed + 1) < 0.5f;
			SetPixel(x, y, ShadeColor(current, lighten ? 1.f + strength : 1.f - strength));
		}
	}
}

bool TileCanvas::Contains(unsigned int x, unsigned int y) const
{
	return x < edgeLength && y < edgeLength;
}

float HashNoise(unsigned int x, unsigned int y, unsigned int seed)
{
	std::uint32_t hash = x * 374761393u + y * 668265263u + seed * 2246822519u;
	hash = (hash ^ (hash >> 13)) * 1274126177u;
	hash ^= hash >> 16;
	return static_cast<float>(hash & 0xFFFFFFu) / static_cast<float>(0x1000000u);
}

sf::Color ShadeColor(sf::Color color, float factor)
{
	const auto shadeChannel = [factor](std::uint8_t channel) {
		return static_cast<std::uint8_t>(std::clamp(static_cast<float>(channel) * factor, 0.f, 255.f));
	};
	return {shadeChannel(color.r), shadeChannel(color.g), shadeChannel(color.b), color.a};
}
