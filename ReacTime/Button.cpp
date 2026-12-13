#include "Button.h"
#include "Assets.h"

// constructor with lambda function to define behavior 
Button::Button(sf::Vector2f pos, const std::string& spriteFile, std::function<void()> buttonFunc, sf::Vector2f origin) :
	texture(loadTexture(spriteFile, { 90, 12 }, sf::Color(90, 90, 100))),
	body(texture) {
	body.setTextureRect(sf::IntRect({ 0,0 }, { 30,12 }));
	body.setScale({ 6.f,6.f });
	body.setOrigin(origin);
	body.setPosition(pos);

	buttonFunction = buttonFunc;
}


void Button::draw(sf::RenderWindow& window) {
	window.draw(body);
}
// shows the pressed frame while the mouse button is held on the button
void Button::update(sf::Vector2f mouseCoords, bool isMouseLeftPressed) {
	bool hovering = body.getGlobalBounds().contains(mouseCoords);

	if (hovering && isMouseLeftPressed)
		held = true;

	if (held)
		setState(hovering ? ButtonState::Pressed : ButtonState::Normal);
	else
		setState(hovering ? ButtonState::Hovered : ButtonState::Normal);
}
// a click counts when the mouse button is let go over the button it went down on
void Button::release(sf::Vector2f mouseCoords) {
	bool hovering = body.getGlobalBounds().contains(mouseCoords);
	bool clicked = held && hovering;

	held = false;
	setState(hovering ? ButtonState::Hovered : ButtonState::Normal);

	if (clicked)			// execute buttonFunction last: it may switch screens or start a test
		buttonFunction();
}
void Button::setState(ButtonState newState) {
	if (newState != state) {
		state = newState;
		updateTexture();
	}
}
void Button::updateTexture() {		// standardised texture layout (needs to be 30x12!)
	switch (state) {
	case ButtonState::Normal:
		body.setTextureRect(sf::IntRect({ 0,0 }, { 30, 12 }));
		break;
	case ButtonState::Hovered:
		body.setTextureRect(sf::IntRect({ 30,0 }, { 30, 12 }));
		break;
	case ButtonState::Pressed:
		body.setTextureRect(sf::IntRect({ 60,0 }, { 30, 12 }));
		break;
	default:
		printf("Not accepted ButtonState!\n");
		break;
	}
}