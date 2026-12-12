#pragma once
#include "Constants.h"
#include <string>

// load a texture; if the file is missing, return a plain texture of fallbackColor so nothing crashes
sf::Texture loadTexture(const std::string& file, sf::Vector2u fallbackSize, sf::Color fallbackColor);

// load a font (pixel font, smoothing off so it stays crisp)
sf::Font loadFont(const std::string& file);
