#pragma once

#include <SFML/Graphics.hpp>

#include <array>
#include <cstddef>
#include <optional>

#include "Sprites/AnimationClip.h"
#include "Sprites/Animator.h"
#include "Sprites/SpriteAtlas.h"
#include "Tiles/TileAtlas.h"
#include "Tiles/TileMapRenderer.h"

// The character preview on the main menu: the chosen character walking inside a frame of brick and ground tiles,
// its name above, and an arrow on each side. The arrows act like the menu rows: they light up under the mouse and
// respond to a left click and to the Left/Right keys. The list does not wrap around: the left arrow is grey on the
// first character, the right arrow on the last, and both while the selector is disabled.
class CharacterSelector
{
public:
	explicit CharacterSelector(const sf::Font& font);

	// The tile maps point at this object's atlas, so it can be neither copied nor moved.
	CharacterSelector(const CharacterSelector&) = delete;
	CharacterSelector& operator=(const CharacterSelector&) = delete;

	// Returns the newly chosen character (index into CharacterSkins::All) when an arrow moved the selection.
	std::optional<std::size_t> HandleEvent(const sf::Event& event, const sf::RenderWindow& window);
	void Update(float deltaSeconds);
	void Draw(sf::RenderTarget& target) const;

	// Where the frame stands, in UI units: the middle of its bottom edge.
	void SetBottomCenter(sf::Vector2f bottomCenter);
	// Values past the end of the list clamp to the last character.
	void SetCharacter(std::size_t characterIndex);
	// Without a profile there is nowhere to keep the choice, so both arrows are grey.
	void SetEnabled(bool isEnabled);

private:
	// Also the index into the per-arrow arrays.
	enum class EArrow : std::size_t
	{
		Left,
		Right
	};

	bool CanStep(EArrow arrow) const;
	// Moves the selection one character towards the arrow; nothing when that arrow is grey.
	std::optional<std::size_t> Step(EArrow arrow);
	sf::Vector2f GetFrameTopLeft() const;
	sf::Vector2f GetArrowCenter(EArrow arrow) const;
	std::optional<EArrow> FindArrowAt(sf::Vector2f position) const;
	void DrawArrow(sf::RenderTarget& target, EArrow arrow) const;
	void DrawCharacter(sf::RenderTarget& target) const;

	const sf::Font& m_font;
	TileAtlas m_tileAtlas;
	TileMapRenderer m_frame;
	SpriteAtlas m_spriteAtlas;
	sf::Texture m_arrowTexture;
	AnimationClip m_walk;
	Animator m_animator;
	sf::Vector2f m_bottomCenter;
	std::size_t m_character = 0;
	bool m_isEnabled = true;
	std::optional<EArrow> m_hoveredArrow;
	// Per arrow, eased towards 1 while hovered; the push jumps to 1 on a step and fades out.
	std::array<float, 2> m_hoverProgress = {};
	std::array<float, 2> m_pushProgress = {};
};
