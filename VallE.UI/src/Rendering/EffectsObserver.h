#pragma once

#include <SFML/Graphics.hpp>

#include <vector>

#include "Observers/ScopedGameObserver.h"

// Short visual effects in the world, driven by the game's events (implementation plan, section 8.3): floating
// score numbers where points are awarded, debris from a broken brick and sparks where a fireball ends.
// Plain shapes and text until the sprite atlases arrive.
class EffectsObserver : public ScopedGameObserver
{
public:
	EffectsObserver(const sf::Font& font, valle::IGame& game);

	// Advances the effects by the real frame time; finished effects are dropped.
	void Update(float deltaSeconds);
	// Draws in the view currently set on the target (the world view: one unit = one tile).
	void Draw(sf::RenderTarget& target) const;

private:
	struct FloatingText
	{
		sf::Text text;
		float age = 0.f;
	};

	struct Particle
	{
		sf::Vector2f position;
		sf::Vector2f velocity;
		sf::Color color;
		float size = 0.f;
		float gravity = 0.f;
		float lifetime = 0.f;
		float age = 0.f;
	};

	void OnPointsAwarded(int points, float x, float y) override;
	void OnEntityRemoved(const valle::IEntity& entity) override;

	void AddBrickDebris(const valle::IEntity& brick);
	void AddFireballSparks(const valle::IEntity& fireball);

	const sf::Font& m_font;
	std::vector<FloatingText> m_texts;
	std::vector<Particle> m_particles;
};
