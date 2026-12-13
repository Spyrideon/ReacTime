#pragma once
#include "Constants.h"
#include <string>

// to capture buttonstate for rendering right textures & logic
enum class ButtonState {
	Normal,
	Hovered,
	Pressed
};

// texture layout: 90x12, three 30x12 frames side by side (normal, hovered, pressed)
class Button {
private:
	sf::Texture texture;	// declared before body: the sprite needs the loaded texture
	sf::Sprite body;
	ButtonState state = ButtonState::Normal;
	bool held = false;		// the left mouse button went down on this button and is not released yet

	std::function<void()> buttonFunction;

	void setState(ButtonState newState);
	void updateTexture();
public:
	Button(sf::Vector2f pos, const std::string& spriteFile, std::function<void()> buttonFunc, sf::Vector2f origin = { 0.f, 0.f });

	void update(sf::Vector2f mouseCoords, bool isMouseLeftPressed);
	void release(sf::Vector2f mouseCoords);		// mouse button let go: runs buttonFunction if it was clicked
	void draw(sf::RenderWindow& window);
};