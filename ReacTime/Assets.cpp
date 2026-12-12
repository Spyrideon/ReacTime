#include "Assets.h"

sf::Texture loadTexture(const std::string& file, sf::Vector2u fallbackSize, sf::Color fallbackColor) {
	sf::Texture texture;
	if (!texture.loadFromFile(file)) {
		printf("Texture %s could not be loaded from file, using a placeholder color!\n", file.c_str());
		sf::Image image(fallbackSize, fallbackColor);
		if (!texture.loadFromImage(image))
			printf("Placeholder texture could not be created!\n");
	}
	return texture;
}

sf::Font loadFont(const std::string& file) {
	sf::Font font;
	if (!font.openFromFile(file))
		printf("Font %s could not be loaded from file!\n", file.c_str());
	font.setSmooth(false);
	return font;
}
