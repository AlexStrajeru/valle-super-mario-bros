#include "Tiles/TileGenerators.h"

#include <algorithm>
#include <cmath>

namespace
{
	const sf::Color BrickColor(200, 76, 12);
	const sf::Color GroundColor(176, 80, 24);
	const sf::Color HardBlockColor(156, 90, 40);
	const sf::Color PipeColor(0, 168, 0);
	const sf::Color PoleColor(150, 220, 120);
} // namespace

void GroundTileGenerator::Generate(TileCanvas& canvas, unsigned int seed) const
{
	const unsigned int size = canvas.GetSize();
	canvas.Fill(GroundColor);
	canvas.DrawBevel(canvas.ToPixels(1.f / 16.f), ShadeColor(GroundColor, 1.4f), ShadeColor(GroundColor, 0.45f));
	canvas.Speckle(seed, 0.12f, 0.18f);

	// Random walk from the top edge downwards.
	const sf::Color crackColor = ShadeColor(GroundColor, 0.4f);
	const unsigned int margin = canvas.ToPixels(0.2f);
	unsigned int x =
	    margin + static_cast<unsigned int>(HashNoise(0, 0, seed + 7) * static_cast<float>(size - 2 * margin));
	const unsigned int crackLength = canvas.ToPixels(0.55f);
	for (unsigned int y = canvas.ToPixels(1.f / 16.f); y < crackLength; ++y)
	{
		canvas.SetPixel(x, y, crackColor);
		const float step = HashNoise(x, y, seed + 11);
		if (step < 0.3f && x > margin)
		{
			--x;
		}
		else if (step > 0.7f && x + margin < size)
		{
			++x;
		}
	}
}

void BrickTileGenerator::Generate(TileCanvas& canvas, unsigned int seed) const
{
	constexpr unsigned int RowCount = 4;
	const unsigned int size = canvas.GetSize();
	const unsigned int brickWidth = std::max(1u, size / 2);
	const unsigned int mortarThickness = canvas.ToPixels(1.f / 16.f);
	const sf::Color mortarColor = ShadeColor(BrickColor, 0.3f);

	for (unsigned int y = 0; y < size; ++y)
	{
		const unsigned int row = y * RowCount / size;
		const unsigned int localY = y - row * size / RowCount;
		// Odd rows are shifted by half a brick, the classic running bond.
		const unsigned int rowOffset = (row % 2 == 0) ? 0 : brickWidth / 2;

		for (unsigned int x = 0; x < size; ++x)
		{
			const unsigned int shiftedX = (x + size - rowOffset) % size;
			const unsigned int localX = shiftedX % brickWidth;
			const unsigned int brickIndex = shiftedX / brickWidth;

			if (localY < mortarThickness || localX < mortarThickness)
			{
				canvas.SetPixel(x, y, mortarColor);
				continue;
			}

			const float brickShade = 0.9f + 0.2f * HashNoise(brickIndex, row, seed);
			const bool isHighlight = localY < 2 * mortarThickness || localX < 2 * mortarThickness;
			canvas.SetPixel(x, y, ShadeColor(BrickColor, isHighlight ? brickShade * 1.3f : brickShade));
		}
	}
	canvas.Speckle(seed + 3, 0.05f, 0.12f);
}

void HardBlockTileGenerator::Generate(TileCanvas& canvas, unsigned int seed) const
{
	const unsigned int size = canvas.GetSize();
	canvas.Fill(HardBlockColor);
	canvas.DrawBevel(canvas.ToPixels(3.f / 16.f), ShadeColor(HardBlockColor, 1.45f), ShadeColor(HardBlockColor, 0.4f));

	const unsigned int inset = canvas.ToPixels(5.f / 16.f);
	if (2 * inset < size)
	{
		canvas.FillRectangle(inset, inset, size - 2 * inset, size - 2 * inset, ShadeColor(HardBlockColor, 0.9f));
	}
	canvas.Speckle(seed, 0.06f, 0.1f);
}

void PipeTileGenerator::Generate(TileCanvas& canvas, unsigned int seed) const
{
	const unsigned int size = canvas.GetSize();
	const unsigned int outlineThickness = canvas.ToPixels(1.f / 16.f);
	const sf::Color outlineColor = ShadeColor(PipeColor, 0.25f);

	for (unsigned int x = 0; x < size; ++x)
	{
		sf::Color columnColor = outlineColor;
		if (x >= outlineThickness && x + outlineThickness < size)
		{
			// Specular highlight a third of the way across, falling off towards both edges.
			const float across = (static_cast<float>(x) + 0.5f) / static_cast<float>(size);
			const float highlight = std::exp(-(across - 0.3f) * (across - 0.3f) / 0.015f);
			const float edgeFalloff = 1.f - std::pow(std::abs(across - 0.5f) * 2.f, 3.f) * 0.45f;
			columnColor = ShadeColor(PipeColor, (0.75f + 0.7f * highlight) * edgeFalloff);
		}
		canvas.FillRectangle(x, 0, 1, size, columnColor);
	}
	// Seed is unused on purpose: pipe tiles must be identical so stacked bodies look continuous.
	static_cast<void>(seed);
}

void FlagPoleTileGenerator::Generate(TileCanvas& canvas, unsigned int seed) const
{
	static_cast<void>(seed);
	const unsigned int size = canvas.GetSize();
	const unsigned int poleWidth = canvas.ToPixels(2.f / 16.f);
	const unsigned int poleLeft = (size - std::min(size, poleWidth)) / 2;

	canvas.Fill(sf::Color::Transparent);
	canvas.FillRectangle(poleLeft, 0, poleWidth, size, PoleColor);
	canvas.FillRectangle(poleLeft, 0, std::max(1u, poleWidth / 3), size, ShadeColor(PoleColor, 1.3f));
}
