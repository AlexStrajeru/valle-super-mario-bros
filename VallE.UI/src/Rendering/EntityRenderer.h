#pragma once

#include <SFML/Graphics.hpp>

#include <cstddef>

#include "Sprites/SpriteAtlas.h"
#include "Tiles/TileAtlas.h"
#include "VallE/EPlayerForm.h"
#include "VallE/IEntity.h"

// Draws one entity at its world position and size (one unit = one tile), from the Logic queries only.
// The player uses the sprite atlas; the other entities are placeholder shapes until their sprites arrive
// (implementation plan, section 8.2); bricks already use the procedural brick tile.
class EntityRenderer
{
public:
	// playerForm and playerFrame (from PlayerAnimation) are used only when the entity is the player.
	void Draw(sf::RenderTarget& target, const valle::IEntity& entity, const TileAtlas& tileAtlas,
	          valle::EPlayerForm playerForm, std::size_t playerFrame) const;

private:
	SpriteAtlas m_spriteAtlas;
};
