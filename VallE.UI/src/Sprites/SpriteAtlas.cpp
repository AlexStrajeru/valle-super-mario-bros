#include "Sprites/SpriteAtlas.h"

#include <stdexcept>

#include "Sprites/CharacterSkins.h"
#include "Sprites/PixelArtPainter.h"
#include "Sprites/PlayerFrames.h"

namespace
{
	constexpr valle::EPlayerForm Forms[] = {valle::EPlayerForm::Small, valle::EPlayerForm::Big,
	                                        valle::EPlayerForm::Fire};
	constexpr unsigned int SkinBandHeight = PlayerFrames::SmallHeight + 2 * PlayerFrames::BigHeight;

	const PlayerFrames::FrameSet& GetFrames(valle::EPlayerForm form)
	{
		return form == valle::EPlayerForm::Small ? PlayerFrames::SmallFrames() : PlayerFrames::BigFrames();
	}

	// Top of the form's strip inside a character's band.
	unsigned int GetStripTop(valle::EPlayerForm form)
	{
		switch (form)
		{
		case valle::EPlayerForm::Big:
			return PlayerFrames::SmallHeight;
		case valle::EPlayerForm::Fire:
			return PlayerFrames::SmallHeight + PlayerFrames::BigHeight;
		case valle::EPlayerForm::Small:
			break;
		}
		return 0;
	}
} // namespace

SpriteAtlas::SpriteAtlas()
{
	const auto skinCount = static_cast<unsigned int>(CharacterSkins::All.size());
	const auto frameCount = static_cast<unsigned int>(PlayerFrames::ToIndex(PlayerFrames::EFrame::Count));
	sf::Image image({PlayerFrames::PixelsPerTile * frameCount, SkinBandHeight * skinCount}, sf::Color::Transparent);
	for (unsigned int skin = 0; skin < skinCount; ++skin)
	{
		for (const valle::EPlayerForm form : Forms)
		{
			const PlayerFrames::FrameSet& frames = GetFrames(form);
			for (unsigned int frame = 0; frame < frameCount; ++frame)
			{
				const CharacterSkin& character = CharacterSkins::All[skin];
				PaintPixelArt(image, frames[frame],
				              {frame * PlayerFrames::PixelsPerTile, skin * SkinBandHeight + GetStripTop(form)},
				              [&character, form](char key) { return CharacterSkins::GetColor(character, form, key); });
			}
		}
	}
	if (!m_texture.loadFromImage(image))
	{
		throw std::runtime_error("Could not create the sprite atlas texture");
	}
}

const sf::Texture& SpriteAtlas::GetTexture() const
{
	return m_texture;
}

sf::IntRect SpriteAtlas::GetPlayerRect(std::size_t skinIndex, valle::EPlayerForm form, std::size_t frameIndex) const
{
	const int width = static_cast<int>(PlayerFrames::PixelsPerTile);
	const int height =
	    static_cast<int>(form == valle::EPlayerForm::Small ? PlayerFrames::SmallHeight : PlayerFrames::BigHeight);
	const int top = static_cast<int>(skinIndex * SkinBandHeight + GetStripTop(form));
	return sf::IntRect({static_cast<int>(frameIndex) * width, top}, {width, height});
}

sf::Sprite SpriteAtlas::MakePlayerSprite(std::size_t skinIndex, valle::EPlayerForm form, std::size_t frameIndex) const
{
	const sf::IntRect frameRect = GetPlayerRect(skinIndex, form, frameIndex);
	sf::Sprite sprite(m_texture, frameRect);
	sprite.setOrigin({static_cast<float>(frameRect.size.x) / 2.f, static_cast<float>(frameRect.size.y)});
	return sprite;
}
