#include "MainMenuScreen.h"

#include <stdexcept>

MainMenuScreen::MainMenuScreen(sf::RenderWindow& renderWindow)
	: window(renderWindow), options({"Start Game", "Options", "About", "Quit"})
{
	// shortcut: falls back to a Windows system font, add assets/fonts/menu.ttf when the art is ready
	if (!font.openFromFile("assets/fonts/menu.ttf") && !font.openFromFile("C:/Windows/Fonts/arial.ttf"))
	{
		throw std::runtime_error("Missing font: assets/fonts/menu.ttf");
	}
}

void MainMenuScreen::HandleEvent(const sf::Event& event)
{
	if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
	{
		if (keyPressed->code == sf::Keyboard::Key::Up)
		{
			selectedIndex = (selectedIndex + options.size() - 1) % options.size();
		}
		else if (keyPressed->code == sf::Keyboard::Key::Down)
		{
			selectedIndex = (selectedIndex + 1) % options.size();
		}
		else if (keyPressed->code == sf::Keyboard::Key::Enter)
		{
			ActivateSelectedOption();
		}
	}
	else if (const auto* mouseMoved = event.getIf<sf::Event::MouseMoved>())
	{
		if (const auto hoveredIndex = FindOptionAt(mouseMoved->position))
		{
			selectedIndex = *hoveredIndex;
		}
	}
	else if (const auto* mousePressed = event.getIf<sf::Event::MouseButtonPressed>())
	{
		const auto clickedIndex = FindOptionAt(mousePressed->position);
		if (mousePressed->button == sf::Mouse::Button::Left && clickedIndex)
		{
			selectedIndex = *clickedIndex;
			ActivateSelectedOption();
		}
	}
}

void MainMenuScreen::Draw(sf::RenderWindow& target)
{
	const sf::Vector2f viewSize = target.getView().getSize();

	DrawSpritePlaceholder(target, {viewSize.x / 2.f - 200.f, 70.f}, {400.f, 140.f}, "LOGO");
	DrawSpritePlaceholder(target, {viewSize.x - 136.f, 16.f}, {120.f, 48.f}, "Profile");

	for (std::size_t index = 0; index < options.size(); ++index)
	{
		sf::Text option = MakeOptionText(index);
		option.setFillColor(index == selectedIndex ? sf::Color::Yellow : sf::Color::White);
		target.draw(option);
	}
}

void MainMenuScreen::ActivateSelectedOption()
{
	// shortcut: only Quit acts, wire Start Game / Options / About when their screens exist
	if (options[selectedIndex] == "Quit")
	{
		window.close();
	}
}

sf::Text MainMenuScreen::MakeCenteredText(const std::string& string, unsigned int characterSize,
	sf::Vector2f center) const
{
	sf::Text text(font, string, characterSize);
	const sf::FloatRect bounds = text.getLocalBounds();
	text.setOrigin(bounds.position + bounds.size / 2.f);
	text.setPosition(center);
	return text;
}

sf::Text MainMenuScreen::MakeOptionText(std::size_t index) const
{
	const float centerX = window.getView().getSize().x / 2.f;
	return MakeCenteredText(options[index], 32, {centerX, 300.f + 60.f * static_cast<float>(index)});
}

std::optional<std::size_t> MainMenuScreen::FindOptionAt(sf::Vector2i pixelPosition) const
{
	const sf::Vector2f position = window.mapPixelToCoords(pixelPosition);
	for (std::size_t index = 0; index < options.size(); ++index)
	{
		if (MakeOptionText(index).getGlobalBounds().contains(position))
		{
			return index;
		}
	}
	return std::nullopt;
}

void MainMenuScreen::DrawSpritePlaceholder(sf::RenderWindow& target, sf::Vector2f position, sf::Vector2f size,
	const std::string& label) const
{
	sf::RectangleShape box(size);
	box.setPosition(position);
	box.setFillColor(sf::Color(0, 0, 0, 80));
	box.setOutlineColor(sf::Color::White);
	box.setOutlineThickness(2.f);
	target.draw(box);

	target.draw(MakeCenteredText(label, 20, position + size / 2.f));
}
