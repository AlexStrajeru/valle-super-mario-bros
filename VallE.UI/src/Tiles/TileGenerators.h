#pragma once

#include "Tiles/ITileGenerator.h"

// Earth block: bevelled, speckled, with one random crack.
class GroundTileGenerator : public ITileGenerator
{
public:
	void Generate(TileCanvas& canvas, unsigned int seed) const override;
};

// Four staggered rows of bricks separated by mortar; every brick gets a slightly different shade.
class BrickTileGenerator : public ITileGenerator
{
public:
	void Generate(TileCanvas& canvas, unsigned int seed) const override;
};

// Solid stair block with a thick bevel and an inset face.
class HardBlockTileGenerator : public ITileGenerator
{
public:
	void Generate(TileCanvas& canvas, unsigned int seed) const override;
};

// Pipe body shaded like a cylinder; tiles stack vertically without seams.
class PipeTileGenerator : public ITileGenerator
{
public:
	void Generate(TileCanvas& canvas, unsigned int seed) const override;
};

// Thin pole on a transparent background.
class FlagPoleTileGenerator : public ITileGenerator
{
public:
	void Generate(TileCanvas& canvas, unsigned int seed) const override;
};
