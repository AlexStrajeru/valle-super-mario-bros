#pragma once

#include <SFML/Graphics.hpp>

class IScreen
{
public:
	virtual ~IScreen() = default;

	virtual void HandleEvent(const sf::Event& event) = 0;
	virtual void Draw(sf::RenderWindow& window) = 0;
};
