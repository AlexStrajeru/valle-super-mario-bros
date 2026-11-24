#pragma once

#include <string>
#include <vector>

class PixelArt
{
public:
	static constexpr char Transparent = '.';

	explicit PixelArt(std::vector<std::string> rows);

	unsigned int GetWidth() const;
	unsigned int GetHeight() const;

	char GetKey(unsigned int x, unsigned int y) const;
	bool IsTransparent(unsigned int x, unsigned int y) const;

private:
	std::vector<std::string> m_rows;
};
