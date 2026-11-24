#pragma once

#include <SFML/Graphics.hpp>

#include "Tiles/TileAtlas.h"
#include "VallE/IEntity.h"
#include "VallE/IPlayer.h"

// Draws one entity at its world position and size (one unit = one tile), from the Logic queries only.
// Placeholder shapes until the sprite atlases and the animator arrive (implementation plan, section 8.2);
// bricks already use the procedural brick tile.
class EntityRenderer
{
public:
	void Draw(sf::RenderTarget& target, const valle::IEntity& entity, const TileAtlas& tileAtlas) const;
	// The player in the colours of its form; IEntity alone does not tell the form.
	void DrawPlayer(sf::RenderTarget& target, const valle::IPlayer& player) const;
};
