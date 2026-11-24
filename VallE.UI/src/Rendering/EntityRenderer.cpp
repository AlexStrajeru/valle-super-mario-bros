#include "Rendering/EntityRenderer.h"

namespace
{
	const sf::Color PlayerColor(216, 40, 0);
	const sf::Color PlayerVisorColor(252, 188, 176);
	const sf::Color QuestionBlockColor(248, 184, 0);
	const sf::Color UsedBlockColor(136, 76, 36);
	const sf::Color BlockDetailColor(120, 60, 0);
	const sf::Color UnknownEntityColor(255, 0, 255);

	sf::RectangleShape MakeBox(sf::Vector2f position, sf::Vector2f size, sf::Color color)
	{
		sf::RectangleShape box(size);
		box.setPosition(position);
		box.setFillColor(color);
		return box;
	}

	void DrawPlayer(sf::RenderTarget& target, const valle::IEntity& player, sf::Vector2f position, sf::Vector2f size)
	{
		target.draw(MakeBox(position, size, PlayerColor));
		// A visor on the side the player faces, so direction changes are visible.
		const sf::Vector2f visorSize(size.x * 0.45f, size.y * 0.25f);
		const float visorX =
		    player.GetFacing() == valle::EDirection::Right ? position.x + size.x - visorSize.x : position.x;
		target.draw(MakeBox({visorX, position.y + size.y * 0.2f}, visorSize, PlayerVisorColor));
	}

	void DrawQuestionBlock(sf::RenderTarget& target, const valle::IEntity& block, sf::Vector2f position,
	                       sf::Vector2f size)
	{
		const bool isUsed = block.GetState() == valle::EEntityState::Used;
		target.draw(MakeBox(position, size, isUsed ? UsedBlockColor : QuestionBlockColor));
		if (!isUsed)
		{
			const sf::Vector2f markSize = size * 0.3f;
			target.draw(MakeBox(position + (size - markSize) / 2.f, markSize, BlockDetailColor));
		}
	}

	void DrawTileArt(sf::RenderTarget& target, const TileAtlas& tileAtlas, ETileArt art, sf::Vector2f position)
	{
		sf::Sprite sprite(tileAtlas.GetTexture(), tileAtlas.GetTextureRect(art));
		const float scale = 1.f / static_cast<float>(tileAtlas.GetTileSize());
		sprite.setScale({scale, scale});
		sprite.setPosition(position);
		target.draw(sprite);
	}
} // namespace

void EntityRenderer::Draw(sf::RenderTarget& target, const valle::IEntity& entity, const TileAtlas& tileAtlas) const
{
	const sf::Vector2f position(entity.GetX(), entity.GetY());
	const sf::Vector2f size(entity.GetWidth(), entity.GetHeight());

	switch (entity.GetType())
	{
	case valle::EEntityType::Player:
		DrawPlayer(target, entity, position, size);
		break;
	case valle::EEntityType::BrickBlock:
		DrawTileArt(target, tileAtlas, ETileArt::Brick, position);
		break;
	case valle::EEntityType::QuestionBlock:
		DrawQuestionBlock(target, entity, position, size);
		break;
	default:
		// Enemies and items get their art in Phase 3.
		target.draw(MakeBox(position, size, UnknownEntityColor));
		break;
	}
}
