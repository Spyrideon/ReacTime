#include "Checkbox.h"

Checkbox::Checkbox(const sf::Texture& off, const sf::Texture& on, const sf::Font& font, const std::string& text, std::function<void()> clickFunc)
	: box(off), label(font, text, 24), offTexture(&off), onTexture(&on), clickFunction(clickFunc) {
	box.setScale({ UiScale, UiScale });
	label.setFillColor(sf::Color::White);
}

void Checkbox::setPosition(sf::Vector2f pos) {
	box.setPosition(pos);
	float boxHeight = box.getGlobalBounds().size.y;
	sf::FloatRect textBounds = label.getLocalBounds();
	label.setOrigin({ 0.f, textBounds.position.y + textBounds.size.y / 2.f });	// center the text next to the box
	label.setPosition({ pos.x + box.getGlobalBounds().size.x + 12.f, pos.y + boxHeight / 2.f });
}

void Checkbox::setChecked(bool isChecked) {
	checked = isChecked;
	box.setTexture(checked ? *onTexture : *offTexture);
}

bool Checkbox::update(sf::Vector2f mouseCoords, bool isMouseLeftPressed) {
	if (!isMouseLeftPressed)
		return false;
	if (box.getGlobalBounds().contains(mouseCoords) || label.getGlobalBounds().contains(mouseCoords)) {
		clickFunction();
		return true;
	}
	return false;
}

void Checkbox::draw(sf::RenderWindow& window) const {
	window.draw(box);
	window.draw(label);
}
