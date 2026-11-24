#include "Rendering/EntityRenderer.h"

#include "Sprites/PlayerFrames.h"

namespace
{
	const sf::Color QuestionBlockColor(248, 184, 0);
	const sf::Color UsedBlockColor(136, 76, 36);
	const sf::Color BlockDetailColor(120, 60, 0);
	const sf::Color GoombaColor(150, 80, 30);
	const sf::Color GoombaFeetColor(60, 30, 10);
	const sf::Color CoinColor(252, 216, 60);
	const sf::Color MushroomCapColor(200, 30, 30);
	const sf::Color MushroomStemColor(250, 220, 170);
	const sf::Color UnknownEntityColor(255, 0, 255);

	sf::RectangleShape MakeBox(sf::Vector2f position, sf::Vector2f size, sf::Color color)
	{
		sf::RectangleShape box(size);
		box.setPosition(position);
		box.setFillColor(color);
		return box;
	}

	void DrawPlayer(sf::RenderTarget& target, const valle::IEntity& player, const SpriteAtlas& spriteAtlas,
	                valle::EPlayerForm form, std::size_t frame)
	{
		// shortcut: always the first character (RED); the character select chooses it later.
		const sf::IntRect frameRect = spriteAtlas.GetPlayerRect(0, form, frame);
		sf::Sprite sprite(spriteAtlas.GetTexture(), frameRect);
		// Feet on the bottom-centre of the hitbox, which is narrower and a little shorter than the frame.
		sprite.setOrigin({static_cast<float>(frameRect.size.x) / 2.f, static_cast<float>(frameRect.size.y)});
		sprite.setPosition({player.GetX() + player.GetWidth() / 2.f, player.GetY() + player.GetHeight()});
		// One tile is PixelsPerTile art pixels; a negative X scale mirrors the right-facing frame.
		const float scale = 1.f / static_cast<float>(PlayerFrames::PixelsPerTile);
		const float facing = player.GetFacing() == valle::EDirection::Left ? -1.f : 1.f;
		sprite.setScale({facing * scale, scale});
		target.draw(sprite);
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

	void DrawGoomba(sf::RenderTarget& target, const valle::IEntity& goomba, sf::Vector2f position, sf::Vector2f size)
	{
		// A stomped Goomba is drawn flat on the ground.
		if (goomba.GetState() == valle::EEntityState::Stomped)
		{
			const float flatHeight = size.y * 0.35f;
			target.draw(MakeBox({position.x, position.y + size.y - flatHeight}, {size.x, flatHeight}, GoombaColor));
			return;
		}
		target.draw(MakeBox(position, {size.x, size.y * 0.8f}, GoombaColor));
		target.draw(MakeBox({position.x, position.y + size.y * 0.8f}, {size.x, size.y * 0.2f}, GoombaFeetColor));
	}

	void DrawMushroom(sf::RenderTarget& target, sf::Vector2f position, sf::Vector2f size)
	{
		const sf::Vector2f stemSize(size.x * 0.5f, size.y * 0.5f);
		target.draw(MakeBox({position.x + (size.x - stemSize.x) / 2.f, position.y + size.y - stemSize.y}, stemSize,
		                    MushroomStemColor));
		target.draw(MakeBox(position, {size.x, size.y * 0.55f}, MushroomCapColor));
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

void EntityRenderer::Draw(sf::RenderTarget& target, const valle::IEntity& entity, const TileAtlas& tileAtlas,
                          valle::EPlayerForm playerForm, std::size_t playerFrame) const
{
	const sf::Vector2f position(entity.GetX(), entity.GetY());
	const sf::Vector2f size(entity.GetWidth(), entity.GetHeight());

	switch (entity.GetType())
	{
	case valle::EEntityType::Player:
		DrawPlayer(target, entity, m_spriteAtlas, playerForm, playerFrame);
		break;
	case valle::EEntityType::BrickBlock:
		DrawTileArt(target, tileAtlas, ETileArt::Brick, position);
		break;
	case valle::EEntityType::QuestionBlock:
		DrawQuestionBlock(target, entity, position, size);
		break;
	case valle::EEntityType::Goomba:
		DrawGoomba(target, entity, position, size);
		break;
	case valle::EEntityType::Coin:
		target.draw(MakeBox(position, size, CoinColor));
		break;
	case valle::EEntityType::Mushroom:
		DrawMushroom(target, position, size);
		break;
	default:
		// Koopa, Fire Flower and fireballs are Target tier.
		target.draw(MakeBox(position, size, UnknownEntityColor));
		break;
	}
}
