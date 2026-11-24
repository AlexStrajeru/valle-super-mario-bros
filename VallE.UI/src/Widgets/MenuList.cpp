#include "Widgets/MenuList.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <utility>

namespace
{
	constexpr float RowHeight = 72.f;
	constexpr float RowPadding = 24.f;
	constexpr unsigned int CharacterSize = 36;
	constexpr float HoverShift = 26.f;
	constexpr float HoverScale = 0.08f;
	constexpr float HighlightSpeed = 16.f;
	constexpr float HoverSpeed = 12.f;
	const sf::Color IdleColor = sf::Color::White;
	const sf::Color HoverColor(255, 206, 60);

	// Frame-rate independent easing towards the target value.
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
} // namespace

MenuList::MenuList(const sf::Font& menuFont, std::vector<std::string> rowLabels, sf::Vector2f listTopLeft,
                   float listRowWidth)
    : font(menuFont), labels(std::move(rowLabels)), values(labels.size()), hoverProgress(labels.size(), 0.f),
      topLeft(listTopLeft), rowWidth(listRowWidth), highlightTop(listTopLeft.y)
{
}

std::optional<std::size_t> MenuList::HandleEvent(const sf::Event& event, const sf::RenderWindow& window)
{
	if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
	{
		if (keyPressed->code == sf::Keyboard::Key::Up)
		{
			selectedIndex = (selectedIndex + labels.size() - 1) % labels.size();
		}
		else if (keyPressed->code == sf::Keyboard::Key::Down)
		{
			selectedIndex = (selectedIndex + 1) % labels.size();
		}
		else if (keyPressed->code == sf::Keyboard::Key::Enter)
		{
			return selectedIndex;
		}
	}
	else if (const auto* mouseMoved = event.getIf<sf::Event::MouseMoved>())
	{
		if (const auto hoveredIndex = FindRowAt(window.mapPixelToCoords(mouseMoved->position)))
		{
			selectedIndex = *hoveredIndex;
		}
	}
	else if (const auto* mousePressed = event.getIf<sf::Event::MouseButtonPressed>())
	{
		const auto clickedIndex = FindRowAt(window.mapPixelToCoords(mousePressed->position));
		if (mousePressed->button == sf::Mouse::Button::Left && clickedIndex)
		{
			selectedIndex = *clickedIndex;
			return selectedIndex;
		}
	}
	return std::nullopt;
}

void MenuList::Update(float deltaSeconds)
{
	highlightTop = Approach(highlightTop, GetRowBounds(selectedIndex).position.y, HighlightSpeed, deltaSeconds);
	for (std::size_t index = 0; index < hoverProgress.size(); ++index)
	{
		const float target = index == selectedIndex ? 1.f : 0.f;
		hoverProgress[index] = Approach(hoverProgress[index], target, HoverSpeed, deltaSeconds);
	}
}

void MenuList::Draw(sf::RenderTarget& target) const
{
	sf::RectangleShape highlight({rowWidth, RowHeight - 8.f});
	highlight.setPosition({topLeft.x, highlightTop + 4.f});
	highlight.setFillColor(sf::Color(255, 255, 255, 36));
	target.draw(highlight);

	sf::RectangleShape accent({6.f, RowHeight - 8.f});
	accent.setPosition(highlight.getPosition());
	accent.setFillColor(HoverColor);
	target.draw(accent);

	for (std::size_t index = 0; index < labels.size(); ++index)
	{
		const float progress = hoverProgress[index];
		const sf::FloatRect row = GetRowBounds(index);
		const float rowCenterY = row.position.y + RowHeight / 2.f;
		const sf::Color color = Blend(IdleColor, HoverColor, progress);

		sf::Text label(font, labels[index], CharacterSize);
		const sf::FloatRect labelBounds = label.getLocalBounds();
		label.setOrigin({labelBounds.position.x, labelBounds.position.y + labelBounds.size.y / 2.f});
		label.setPosition({row.position.x + RowPadding + HoverShift * progress, rowCenterY});
		label.setScale({1.f + HoverScale * progress, 1.f + HoverScale * progress});
		label.setFillColor(color);
		target.draw(label);

		if (!values[index].empty())
		{
			sf::Text value(font, values[index], CharacterSize);
			const sf::FloatRect valueBounds = value.getLocalBounds();
			value.setOrigin(
			    {valueBounds.position.x + valueBounds.size.x, valueBounds.position.y + valueBounds.size.y / 2.f});
			value.setPosition({row.position.x + rowWidth - RowPadding, rowCenterY});
			value.setFillColor(color);
			target.draw(value);
		}
	}
}

std::size_t MenuList::GetSelectedIndex() const
{
	return selectedIndex;
}

void MenuList::SetValue(std::size_t index, const std::string& value)
{
	values[index] = value;
}

void MenuList::SetRows(std::vector<std::string> rowLabels)
{
	labels = std::move(rowLabels);
	values.assign(labels.size(), "");
	hoverProgress.assign(labels.size(), 0.f);
	selectedIndex = std::min(selectedIndex, labels.size() - 1);
}

sf::FloatRect MenuList::GetRowBounds(std::size_t index) const
{
	return {{topLeft.x, topLeft.y + RowHeight * static_cast<float>(index)}, {rowWidth, RowHeight}};
}

std::optional<std::size_t> MenuList::FindRowAt(sf::Vector2f position) const
{
	for (std::size_t index = 0; index < labels.size(); ++index)
	{
		if (GetRowBounds(index).contains(position))
		{
			return index;
		}
	}
	return std::nullopt;
}
