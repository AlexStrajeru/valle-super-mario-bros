#include "Widgets/MenuCommon.h"

#include <cmath>
#include <cstdint>

namespace
{
	void DrawCloud(sf::RenderTarget& target, sf::Vector2f position)
	{
		sf::CircleShape puff;
		puff.setFillColor(sf::Color::White);

		const sf::Vector3f puffs[] = {{0.f, 20.f, 40.f}, {50.f, 0.f, 55.f}, {115.f, 20.f, 40.f}};
		for (const sf::Vector3f& offsetAndRadius : puffs)
		{
			puff.setRadius(offsetAndRadius.z);
			puff.setPosition(position + sf::Vector2f(offsetAndRadius.x, offsetAndRadius.y));
			target.draw(puff);
		}
	}

	void DrawHill(sf::RenderTarget& target, float centerX, float groundTop, float radius, sf::Color color)
	{
		sf::CircleShape hill(radius, 60);
		hill.setOrigin({radius, radius});
		hill.setPosition({centerX, groundTop + radius * 0.35f});
		hill.setFillColor(color);
		target.draw(hill);
	}
} // namespace

float Approach(float current, float target, float speed, float deltaSeconds)
{
	return current + (target - current) * (1.f - std::exp(-speed * deltaSeconds));
}

sf::Color Blend(sf::Color from, sf::Color to, float amount)
{
	const auto mix = [amount](std::uint8_t fromChannel, std::uint8_t toChannel) {
		const float fromValue = static_cast<float>(fromChannel);
		return static_cast<std::uint8_t>(fromValue + (static_cast<float>(toChannel) - fromValue) * amount);
	};
	return {mix(from.r, to.r), mix(from.g, to.g), mix(from.b, to.b), mix(from.a, to.a)};
}

sf::Text MakeCenteredText(const sf::Font& font, const std::string& string, unsigned int characterSize,
                          sf::Vector2f center)
{
	sf::Text text(font, string, characterSize);
	const sf::FloatRect bounds = text.getLocalBounds();
	text.setOrigin(bounds.position + bounds.size / 2.f);
	text.setPosition(center);
	return text;
}

void DrawSpritePlaceholder(sf::RenderTarget& target, const sf::Font& font, sf::Vector2f position, sf::Vector2f size,
                           const std::string& label)
{
	sf::RectangleShape box(size);
	box.setPosition(position);
	box.setFillColor(sf::Color(0, 0, 0, 80));
	box.setOutlineColor(sf::Color::White);
	box.setOutlineThickness(2.f);
	target.draw(box);

	target.draw(MakeCenteredText(font, label, 20, position + size / 2.f));
}

void DrawMenuBackground(sf::RenderTarget& target)
{
	// Static so the clouds keep drifting without a jump when the screen changes.
	static const sf::Clock backgroundClock;
	const float elapsedSeconds = backgroundClock.getElapsedTime().asSeconds();
	const sf::Vector2f viewSize = target.getView().getSize();
	const float groundTop = viewSize.y - MenuGroundHeight;

	sf::RectangleShape sky(viewSize);
	sky.setFillColor(SkyColor);
	target.draw(sky);

	for (int cloudIndex = 0; cloudIndex < 4; ++cloudIndex)
	{
		const float wrapWidth = viewSize.x + 400.f;
		const float x = std::fmod(static_cast<float>(cloudIndex) * 560.f + elapsedSeconds * 18.f, wrapWidth) - 200.f;
		const float y = 110.f + static_cast<float>(cloudIndex % 2) * 120.f;
		DrawCloud(target, {x, y});
	}

	DrawHill(target, viewSize.x * 0.62f, groundTop, 170.f, sf::Color(0, 140, 0));
	DrawHill(target, viewSize.x * 0.84f, groundTop, 280.f, sf::Color(0, 168, 0));

	sf::RectangleShape ground({viewSize.x, MenuGroundHeight});
	ground.setPosition({0.f, groundTop});
	ground.setFillColor(sf::Color(200, 76, 12));
	target.draw(ground);

	sf::RectangleShape groundEdge({viewSize.x, 12.f});
	groundEdge.setPosition({0.f, groundTop});
	groundEdge.setFillColor(sf::Color(120, 44, 8));
	target.draw(groundEdge);

	sf::RectangleShape panel({MenuPanelWidth, viewSize.y});
	panel.setFillColor(sf::Color(0, 0, 0, 120));
	target.draw(panel);
}
