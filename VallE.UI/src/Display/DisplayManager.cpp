#include "Display/DisplayManager.h"

#include <algorithm>
#include <utility>

namespace
{
	// Small enough for any laptop screen, large enough for the menus to stay readable.
	const sf::Vector2u MinimumWindowSize(640u, 360u);

	// 16:9 window at three quarters of the desktop height, so it fits on any monitor: never a fixed resolution.
	sf::VideoMode MakeWindowedVideoMode()
	{
		const sf::Vector2u desktopSize = sf::VideoMode::getDesktopMode().size;
		const unsigned int height = std::max(MinimumWindowSize.y, desktopSize.y * 3 / 4);
		const unsigned int width = std::max(MinimumWindowSize.x, std::min(height * 16 / 9, desktopSize.x * 9 / 10));
		return sf::VideoMode({width, height});
	}
} // namespace

DisplayManager::DisplayManager(std::string windowTitle, bool isFullscreen)
    : m_title(std::move(windowTitle)), m_windowedMode(MakeWindowedVideoMode()), m_isFullscreen(isFullscreen),
      m_layout(m_windowedMode.size.x, m_windowedMode.size.y)
{
	OpenWindow();
}

sf::RenderWindow& DisplayManager::GetWindow()
{
	return m_window;
}

const ViewportLayout& DisplayManager::GetLayout() const
{
	return m_layout;
}

void DisplayManager::HandleEvent(const sf::Event& event)
{
	if (event.is<sf::Event::Closed>())
	{
		m_window.close();
	}
	else if (event.is<sf::Event::Resized>())
	{
		UpdateLayout();
	}
	else if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
	{
		if (keyPressed->code == FullscreenKey)
		{
			SetFullscreen(!m_isFullscreen);
		}
	}
}

bool DisplayManager::IsFullscreen() const
{
	return m_isFullscreen;
}

void DisplayManager::SetFullscreen(bool isFullscreen)
{
	if (m_isFullscreen == isFullscreen)
	{
		return;
	}
	m_isFullscreen = isFullscreen;
	OpenWindow();
}

sf::View DisplayManager::MakeUiView() const
{
	return MakeView(0.f, 0.f, m_layout.GetUiCanvasWidth(), ViewportLayout::UiCanvasHeight);
}

sf::View DisplayManager::MakeWorldView(float left, float top) const
{
	return MakeView(left, top, m_layout.GetVisibleWorldWidth(), m_layout.GetVisibleWorldHeight());
}

void DisplayManager::OpenWindow()
{
	// Fullscreen uses the desktop resolution, so the monitor never switches modes.
	if (m_isFullscreen)
	{
		m_window.create(sf::VideoMode::getDesktopMode(), m_title, sf::State::Fullscreen);
	}
	else
	{
		m_window.create(m_windowedMode, m_title, sf::State::Windowed);
		m_window.setMinimumSize(MinimumWindowSize);
	}
	// Vsync instead of a fixed frame limit: the logic runs in fixed steps, so any refresh rate behaves the same.
	m_window.setVerticalSyncEnabled(true);
	UpdateLayout();
}

void DisplayManager::UpdateLayout()
{
	m_layout = ViewportLayout(m_window.getSize().x, m_window.getSize().y);
	m_window.setView(MakeUiView());
}

sf::View DisplayManager::MakeView(float left, float top, float width, float height) const
{
	sf::View view(sf::FloatRect({left, top}, {width, height}));
	const ViewportRect& viewport = m_layout.GetViewport();
	view.setViewport(sf::FloatRect({viewport.left, viewport.top}, {viewport.width, viewport.height}));
	return view;
}
