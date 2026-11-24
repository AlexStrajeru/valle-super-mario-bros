#pragma once

#include <SFML/Graphics.hpp>

#include <optional>
#include <string>
#include <vector>

// Vertical list of selectable rows with an eased highlight, driven by keyboard and mouse.
class MenuList
{
public:
	MenuList(const sf::Font& menuFont, std::vector<std::string> rowLabels, sf::Vector2f listTopLeft,
	         float listRowWidth);

	// Returns the row activated by Enter or a left click.
	std::optional<std::size_t> HandleEvent(const sf::Event& event, const sf::RenderWindow& window);
	void Update(float deltaSeconds);
	void Draw(sf::RenderTarget& target) const;

	std::size_t GetSelectedIndex() const;
	// Text drawn right-aligned in the row, e.g. the current value of a setting.
	void SetValue(std::size_t index, const std::string& value);
	// Replaces every row (and clears the values); the selection stays on the same index when it still exists.
	void SetRows(std::vector<std::string> rowLabels);

private:
	sf::FloatRect GetRowBounds(std::size_t index) const;
	std::optional<std::size_t> FindRowAt(sf::Vector2f position) const;

	const sf::Font& font;
	std::vector<std::string> labels;
	std::vector<std::string> values;
	std::vector<float> hoverProgress;
	sf::Vector2f topLeft;
	float rowWidth;
	std::size_t selectedIndex = 0;
	float highlightTop;
};
