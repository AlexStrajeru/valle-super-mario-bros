#include "Widgets/CharacterSelector.h"

#include <algorithm>
#include <stdexcept>
#include <string>

#include "Sprites/CharacterSkins.h"
#include "Sprites/PixelArtPainter.h"
#include "Sprites/PlayerFrames.h"
#include "Sprites/UiIcons.h"
#include "Widgets/MenuCommon.h"

namespace
{
	using PlayerFrames::EFrame;
	using PlayerFrames::ToIndex;

	// Frame of 5 x 6 tiles: brick sides and top, a ground row the character stands on.
	constexpr unsigned int TileSize = 48;
	const sf::Vector2u FrameSizeInTiles(5, 6);
	const sf::Vector2f FrameSize(static_cast<float>(TileSize * 5), static_cast<float>(TileSize * 6));
	// The character is drawn at the frame's tile scale: one sprite tile per frame tile.
	constexpr float CharacterScale = static_cast<float>(TileSize) / static_cast<float>(PlayerFrames::PixelsPerTile);
	const sf::Color WindowColor(60, 110, 220);

	constexpr unsigned int NameCharacterSize = 36;
	constexpr float NameGap = 34.f;
	const sf::Color NameOutlineColor(40, 24, 16);

	constexpr float ArrowScale = 5.f;
	// From the frame's side to the arrow's middle.
	constexpr float ArrowDistance = 52.f;
	// Extra clickable space around the arrow picture.
	constexpr float ArrowHitPadding = 14.f;
	constexpr float HoverScale = 0.2f;
	constexpr float PushShift = 12.f;
	constexpr float HoverSpeed = 12.f;
	constexpr float PushFadeSpeed = 10.f;
	const sf::Color ArrowIdleColor = sf::Color::White;
	const sf::Color ArrowDisabledColor(110, 110, 120, 170);
	const sf::Color ArrowOutlineColor(40, 24, 16);

	constexpr float WalkSecondsPerFrame = 0.12f;

	sf::Texture MakeArrowTexture()
	{
		const PixelArt& arrow = UiIcons::RightArrow();
		sf::Image image({arrow.GetWidth(), arrow.GetHeight()}, sf::Color::Transparent);
		PaintPixelArt(image, arrow, {0, 0},
		              [](char key) { return key == 'K' ? ArrowOutlineColor : sf::Color::White; });
		sf::Texture texture;
		if (!texture.loadFromImage(image))
		{
			throw std::runtime_error("Could not create the arrow texture");
		}
		return texture;
	}
} // namespace

CharacterSelector::CharacterSelector(const sf::Font& font)
    : m_font(font), m_tileAtlas(TileSize), m_frame(m_tileAtlas, FrameSizeInTiles),
      m_arrowTexture(MakeArrowTexture()),
      m_walk({ToIndex(EFrame::WalkContact), ToIndex(EFrame::WalkPassing), ToIndex(EFrame::WalkStride),
              ToIndex(EFrame::WalkPassing)},
             WalkSecondsPerFrame)
{
	for (unsigned int y = 0; y < FrameSizeInTiles.y; ++y)
	{
		for (unsigned int x = 0; x < FrameSizeInTiles.x; ++x)
		{
			const bool isGround = y == FrameSizeInTiles.y - 1;
			const bool isSide = y == 0 || x == 0 || x == FrameSizeInTiles.x - 1;
			if (isGround || isSide)
			{
				m_frame.SetTile({x, y}, isGround ? ETileArt::Ground : ETileArt::Brick);
			}
		}
	}
	m_animator.Play(m_walk);
}

std::optional<std::size_t> CharacterSelector::HandleEvent(const sf::Event& event, const sf::RenderWindow& window)
{
	if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
	{
		if (keyPressed->code == sf::Keyboard::Key::Left)
		{
			return Step(EArrow::Left);
		}
		if (keyPressed->code == sf::Keyboard::Key::Right)
		{
			return Step(EArrow::Right);
		}
	}
	else if (const auto* mouseMoved = event.getIf<sf::Event::MouseMoved>())
	{
		const std::optional<EArrow> arrow = FindArrowAt(window.mapPixelToCoords(mouseMoved->position));
		m_hoveredArrow = arrow && CanStep(*arrow) ? arrow : std::nullopt;
	}
	else if (const auto* mousePressed = event.getIf<sf::Event::MouseButtonPressed>())
	{
		const std::optional<EArrow> arrow = FindArrowAt(window.mapPixelToCoords(mousePressed->position));
		if (mousePressed->button == sf::Mouse::Button::Left && arrow)
		{
			return Step(*arrow);
		}
	}
	return std::nullopt;
}

void CharacterSelector::Update(float deltaSeconds)
{
	m_animator.Update(deltaSeconds);
	// A greyed arrow (the last character reached) loses its highlight.
	if (m_hoveredArrow && !CanStep(*m_hoveredArrow))
	{
		m_hoveredArrow.reset();
	}
	for (const EArrow arrow : {EArrow::Left, EArrow::Right})
	{
		const std::size_t slot = static_cast<std::size_t>(arrow);
		const float hoverTarget = m_hoveredArrow == arrow ? 1.f : 0.f;
		m_hoverProgress[slot] = Approach(m_hoverProgress[slot], hoverTarget, HoverSpeed, deltaSeconds);
		m_pushProgress[slot] = Approach(m_pushProgress[slot], 0.f, PushFadeSpeed, deltaSeconds);
	}
}

void CharacterSelector::Draw(sf::RenderTarget& target) const
{
	const sf::Vector2f topLeft = GetFrameTopLeft();
	sf::RectangleShape window(FrameSize - sf::Vector2f(2.f * TileSize, 2.f * TileSize));
	window.setPosition(topLeft + sf::Vector2f(TileSize, TileSize));
	window.setFillColor(WindowColor);
	target.draw(window);
	target.draw(m_frame);
	DrawCharacter(target);

	sf::Text name = MakeCenteredText(m_font, std::string(CharacterSkins::All[m_character].name), NameCharacterSize,
	                                 {m_bottomCenter.x, topLeft.y - NameGap});
	name.setOutlineColor(NameOutlineColor);
	name.setOutlineThickness(3.f);
	target.draw(name);

	DrawArrow(target, EArrow::Left);
	DrawArrow(target, EArrow::Right);
}

void CharacterSelector::SetBottomCenter(sf::Vector2f bottomCenter)
{
	m_bottomCenter = bottomCenter;
	m_frame.setPosition(GetFrameTopLeft());
}

void CharacterSelector::SetCharacter(std::size_t characterIndex)
{
	m_character = std::min(characterIndex, CharacterSkins::All.size() - 1);
}

void CharacterSelector::SetEnabled(bool isEnabled)
{
	m_isEnabled = isEnabled;
}

bool CharacterSelector::CanStep(EArrow arrow) const
{
	if (!m_isEnabled)
	{
		return false;
	}
	return arrow == EArrow::Left ? m_character > 0 : m_character + 1 < CharacterSkins::All.size();
}

std::optional<std::size_t> CharacterSelector::Step(EArrow arrow)
{
	if (!CanStep(arrow))
	{
		return std::nullopt;
	}
	m_character = arrow == EArrow::Left ? m_character - 1 : m_character + 1;
	m_pushProgress[static_cast<std::size_t>(arrow)] = 1.f;
	return m_character;
}

sf::Vector2f CharacterSelector::GetFrameTopLeft() const
{
	return {m_bottomCenter.x - FrameSize.x / 2.f, m_bottomCenter.y - FrameSize.y};
}

sf::Vector2f CharacterSelector::GetArrowCenter(EArrow arrow) const
{
	const float side = arrow == EArrow::Left ? -1.f : 1.f;
	return {m_bottomCenter.x + side * (FrameSize.x / 2.f + ArrowDistance), m_bottomCenter.y - FrameSize.y / 2.f};
}

std::optional<CharacterSelector::EArrow> CharacterSelector::FindArrowAt(sf::Vector2f position) const
{
	const sf::Vector2f halfSize =
	    sf::Vector2f(m_arrowTexture.getSize()) * (ArrowScale / 2.f) + sf::Vector2f(ArrowHitPadding, ArrowHitPadding);
	for (const EArrow arrow : {EArrow::Left, EArrow::Right})
	{
		if (sf::FloatRect(GetArrowCenter(arrow) - halfSize, halfSize * 2.f).contains(position))
		{
			return arrow;
		}
	}
	return std::nullopt;
}

void CharacterSelector::DrawArrow(sf::RenderTarget& target, EArrow arrow) const
{
	const std::size_t slot = static_cast<std::size_t>(arrow);
	const float side = arrow == EArrow::Left ? -1.f : 1.f;
	const float scale = ArrowScale * (1.f + HoverScale * m_hoverProgress[slot]);

	sf::Sprite sprite(m_arrowTexture);
	sprite.setOrigin(sf::Vector2f(m_arrowTexture.getSize()) / 2.f);
	sprite.setPosition(GetArrowCenter(arrow) + sf::Vector2f(side * PushShift * m_pushProgress[slot], 0.f));
	// The picture points right; a negative X scale points it left.
	sprite.setScale({side * scale, scale});
	sprite.setColor(CanStep(arrow) ? Blend(ArrowIdleColor, MenuHoverColor, m_hoverProgress[slot]) : ArrowDisabledColor);
	target.draw(sprite);
}

void CharacterSelector::DrawCharacter(sf::RenderTarget& target) const
{
	const sf::IntRect frameRect =
	    m_spriteAtlas.GetPlayerRect(m_character, valle::EPlayerForm::Big, m_animator.GetFrame());
	sf::Sprite sprite(m_spriteAtlas.GetTexture(), frameRect);
	sprite.setOrigin({static_cast<float>(frameRect.size.x) / 2.f, static_cast<float>(frameRect.size.y)});
	// Standing on the ground row.
	sprite.setPosition({m_bottomCenter.x, m_bottomCenter.y - static_cast<float>(TileSize)});
	sprite.setScale({CharacterScale, CharacterScale});
	target.draw(sprite);
}
