#pragma once

#include "Tiles/TileCanvas.h"

// Strategy that paints one kind of tile procedurally, at whatever pixel size the canvas has.
// Generating at the final on-screen size (instead of scaling a fixed 16x16 sprite) keeps tiles crisp
// on every resolution and aspect ratio.
class ITileGenerator
{
public:
	virtual ~ITileGenerator() = default;

	// The same seed always produces the same picture.
	virtual void Generate(TileCanvas& canvas, unsigned int seed) const = 0;
};
