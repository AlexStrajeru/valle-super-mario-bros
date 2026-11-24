#include "Sprites/PixelArtPainter.h"

void PaintPixelArt(sf::Image& image, const PixelArt& art, sf::Vector2u origin,
                   const std::function<sf::Color(char)>& colorOf)
{
	for (unsigned int y = 0; y < art.GetHeight(); ++y)
	{
		for (unsigned int x = 0; x < art.GetWidth(); ++x)
		{
			if (!art.IsTransparent(x, y))
			{
				image.setPixel({origin.x + x, origin.y + y}, colorOf(art.GetKey(x, y)));
			}
		}
	}
}
