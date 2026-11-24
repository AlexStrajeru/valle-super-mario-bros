#include "Sprites/PixelArt.h"

#include <stdexcept>
#include <utility>

PixelArt::PixelArt(std::vector<std::string> rows) : m_rows(std::move(rows))
{
	if (m_rows.empty() || m_rows.front().empty())
	{
		throw std::invalid_argument("PixelArt needs at least one pixel");
	}
	for (const std::string& row : m_rows)
	{
		if (row.size() != m_rows.front().size())
		{
			throw std::invalid_argument("PixelArt rows must all have the same length");
		}
	}
}

unsigned int PixelArt::GetWidth() const
{
	return static_cast<unsigned int>(m_rows.front().size());
}

unsigned int PixelArt::GetHeight() const
{
	return static_cast<unsigned int>(m_rows.size());
}

char PixelArt::GetKey(unsigned int x, unsigned int y) const
{
	return m_rows.at(y).at(x);
}

bool PixelArt::IsTransparent(unsigned int x, unsigned int y) const
{
	return GetKey(x, y) == Transparent;
}
