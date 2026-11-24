#pragma once

#include <SFML/Graphics.hpp>

#include "Sprites/PlayerAnimation.h"
#include "Sprites/SpriteAtlas.h"
#include "Tiles/TileAtlas.h"
#include "VallE/IEntity.h"
#include "VallE/IPlayer.h"

// Draws one entity at its world position and size (one unit = one tile), from the Logic queries only.
// The player uses the sprite atlas; the other entities are placeholder shapes until their sprites arrive
// (implementation plan, section 8.2); bricks already use the procedural brick tile.
class EntityRenderer
{
public:
	// The player is drawn as this character (index into CharacterSkins::All).
	explicit EntityRenderer(std::size_t characterIndex = 0);

	void Draw(sf::RenderTarget& target, const valle::IEntity& entity, const TileAtlas& tileAtlas) const;
	// The player in the pose chosen by PlayerAnimation, at the player's position and facing.
	void DrawPlayer(sf::RenderTarget& target, const valle::IPlayer& player, const PlayerPose& pose) const;

private:
	SpriteAtlas m_spriteAtlas;
	std::size_t m_characterIndex;
};
