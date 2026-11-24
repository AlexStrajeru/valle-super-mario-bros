#include "Rendering/EffectsObserver.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numbers>
#include <string>

namespace
{
	// Floating score numbers: half a tile tall, rising and fading out.
	constexpr unsigned int TextCharacterSize = 48;
	constexpr float TextHeight = 0.5f;
	constexpr float TextRiseSpeed = 1.5f;
	constexpr float TextLifetime = 0.8f;

	const sf::Color BrickDebrisColor(200, 76, 12);
	constexpr float BrickDebrisSize = 0.4f;
	constexpr float BrickDebrisGravity = 40.f;
	constexpr float BrickDebrisLifetime = 1.2f;

	const sf::Color SparkColor(255, 160, 40);
	constexpr int SparkCount = 6;
	constexpr float SparkSize = 0.15f;
	constexpr float SparkSpeed = 4.f;
	constexpr float SparkLifetime = 0.25f;

	// 255 at the start of the effect, 0 at its end.
	std::uint8_t FadeAlpha(float age, float lifetime)
	{
		return static_cast<std::uint8_t>(255.f * std::clamp(1.f - age / lifetime, 0.f, 1.f));
	}
} // namespace

EffectsObserver::EffectsObserver(const sf::Font& font, valle::IGame& game) : ScopedGameObserver(game), m_font(font) {}

void EffectsObserver::Update(float deltaSeconds)
{
	for (FloatingText& floating : m_texts)
	{
		floating.age += deltaSeconds;
		floating.text.move({0.f, -TextRiseSpeed * deltaSeconds});
		const std::uint8_t alpha = FadeAlpha(floating.age, TextLifetime);
		floating.text.setFillColor(sf::Color(255, 255, 255, alpha));
		floating.text.setOutlineColor(sf::Color(0, 0, 0, alpha));
	}
	std::erase_if(m_texts, [](const FloatingText& floating) { return floating.age >= TextLifetime; });

	for (Particle& particle : m_particles)
	{
		particle.age += deltaSeconds;
		particle.velocity.y += particle.gravity * deltaSeconds;
		particle.position += particle.velocity * deltaSeconds;
	}
	std::erase_if(m_particles, [](const Particle& particle) { return particle.age >= particle.lifetime; });
}

void EffectsObserver::Draw(sf::RenderTarget& target) const
{
	for (const Particle& particle : m_particles)
	{
		sf::RectangleShape piece({particle.size, particle.size});
		piece.setOrigin({particle.size / 2.f, particle.size / 2.f});
		piece.setPosition(particle.position);
		sf::Color color = particle.color;
		color.a = FadeAlpha(particle.age, particle.lifetime);
		piece.setFillColor(color);
		target.draw(piece);
	}
	for (const FloatingText& floating : m_texts)
	{
		target.draw(floating.text);
	}
}

void EffectsObserver::OnPointsAwarded(int points, float x, float y)
{
	sf::Text text(m_font, std::to_string(points), TextCharacterSize);
	text.setOutlineThickness(4.f);
	const sf::FloatRect bounds = text.getLocalBounds();
	text.setOrigin(bounds.position + bounds.size / 2.f);
	const float scale = TextHeight / static_cast<float>(TextCharacterSize);
	text.setScale({scale, scale});
	// Centred on the tile where the points were awarded.
	text.setPosition({x + 0.5f, y});
	m_texts.push_back({std::move(text)});
}

void EffectsObserver::OnEntityRemoved(const valle::IEntity& entity)
{
	if (entity.GetType() == valle::EEntityType::BrickBlock)
	{
		AddBrickDebris(entity);
	}
	else if (entity.GetType() == valle::EEntityType::Fireball)
	{
		AddFireballSparks(entity);
	}
}

void EffectsObserver::AddBrickDebris(const valle::IEntity& brick)
{
	// Four pieces from the corners of the block, thrown up and outwards.
	const sf::Vector2f center(brick.GetX() + 0.5f, brick.GetY() + 0.5f);
	for (const float side : {-1.f, 1.f})
	{
		for (const float height : {-1.f, 1.f})
		{
			Particle piece;
			piece.position = center + sf::Vector2f(side * 0.25f, height * 0.25f);
			piece.velocity = {side * 3.f, height < 0.f ? -12.f : -8.f};
			piece.color = BrickDebrisColor;
			piece.size = BrickDebrisSize;
			piece.gravity = BrickDebrisGravity;
			piece.lifetime = BrickDebrisLifetime;
			m_particles.push_back(piece);
		}
	}
}

void EffectsObserver::AddFireballSparks(const valle::IEntity& fireball)
{
	const sf::Vector2f center(fireball.GetX() + fireball.GetWidth() / 2.f,
	                          fireball.GetY() + fireball.GetHeight() / 2.f);
	for (int spark = 0; spark < SparkCount; ++spark)
	{
		const float angle = 2.f * std::numbers::pi_v<float> * static_cast<float>(spark) / SparkCount;
		Particle piece;
		piece.position = center;
		piece.velocity = {std::cos(angle) * SparkSpeed, std::sin(angle) * SparkSpeed};
		piece.color = SparkColor;
		piece.size = SparkSize;
		piece.lifetime = SparkLifetime;
		m_particles.push_back(piece);
	}
}
