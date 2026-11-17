#pragma once

#include <SFML/Graphics.hpp>

#include <functional>
#include <memory>

class IScreen
{
public:
	virtual ~IScreen() = default;

	virtual void HandleEvent(const sf::Event& event) = 0;
	virtual void Update(float deltaSeconds) = 0;
	virtual void Draw(sf::RenderWindow& window) = 0;
};

// Asks the game loop to replace the current screen once the current event has been handled.
using ScreenChanger = std::function<void(std::unique_ptr<IScreen>)>;
