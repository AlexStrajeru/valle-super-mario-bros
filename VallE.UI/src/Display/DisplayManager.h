#pragma once

#include <SFML/Graphics.hpp>

#include <string>

#include "Display/ViewportLayout.h"

// Owns the window: creation, windowed / fullscreen switching, resizing and vsync
// (implementation plan, section 5.5), and builds the two views every scene draws with.
class DisplayManager
{
public:
	// Decision D6: F11, the usual convention. Kept fixed so a rebinding can never lock the player out of it;
	// the controls page refuses it for game actions.
	static constexpr sf::Keyboard::Key FullscreenKey = sf::Keyboard::Key::F11;

	DisplayManager(std::string windowTitle, bool isFullscreen);

	sf::RenderWindow& GetWindow();
	const ViewportLayout& GetLayout() const;

	// Close button, resize and the fullscreen hotkey.
	void HandleEvent(const sf::Event& event);

	bool IsFullscreen() const;
	void SetFullscreen(bool isFullscreen);

	// Menus and HUD: 1080 units tall, width following the window's aspect ratio.
	sf::View MakeUiView() const;
	// The level, in tiles, with its top-left corner at (left, top).
	sf::View MakeWorldView(float left, float top) const;

private:
	void OpenWindow();
	void UpdateLayout();
	sf::View MakeView(float left, float top, float width, float height) const;

	std::string m_title;
	sf::VideoMode m_windowedMode;
	bool m_isFullscreen = false;
	sf::RenderWindow m_window;
	ViewportLayout m_layout;
};
