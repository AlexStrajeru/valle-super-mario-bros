#pragma once

#include <SFML/Graphics.hpp>

#include <functional>

#include "Sprites/PixelArt.h"

// Copies a pixel-art picture into an image at the given position; colorOf turns each letter into its colour.
// Transparent pixels are skipped, so the image keeps what was there.
void PaintPixelArt(sf::Image& image, const PixelArt& art, sf::Vector2u origin,
                   const std::function<sf::Color(char)>& colorOf);
