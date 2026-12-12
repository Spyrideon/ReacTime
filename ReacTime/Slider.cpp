#include "Slider.h"
#include <algorithm>
#include <cmath>

Slider::Slider(const sf::Texture& trackTexture, const sf::Texture& knobTexture, const sf::Font& font,
	const std::string& name, float minValue, float maxValue, float step, float value,
	int decimals, const std::string& unit, std::function<void(float)> changeFunc)
	: track(trackTexture), knob(knobTexture), label(font, "", 24), name(name), unit(unit),
	minValue(minValue), maxValue(maxValue), step(step), value(value), decimals(decimals), changeFunction(changeFunc) {

	track.setScale({ UiScale, UiScale });
	knob.setScale({ UiScale, UiScale });
	sf::Vector2u knobSize = knobTexture.getSize();
	knob.setOrigin({ knobSize.x / 2.f, knobSize.y / 2.f });		// knob is centered on its value
	label.setFillColor(sf::Color::White);
	updateLabel();
}

void Slider::setPosition(sf::Vector2f pos) {
	label.setPosition(pos);
	track.setPosition({ pos.x + knob.getGlobalBounds().size.x / 2.f, pos.y + 32.f });	// leave room for half a knob on the left
	updateKnob();
}

void Slider::setValue(float newValue) {
	value = std::clamp(newValue, minValue, maxValue);
	updateKnob();
	updateLabel();
}

bool Slider::update(sf::Vector2f mouseCoords, bool isMouseLeftPressed) {
	if (isMouseLeftPressed) {
		sf::FloatRect hitArea = track.getGlobalBounds();		// track, made as tall as the knob so it's easy to grab
		sf::FloatRect knobBounds = knob.getGlobalBounds();
		hitArea.position.x -= knobBounds.size.x / 2.f;
		hitArea.size.x += knobBounds.size.x;
		hitArea.position.y = std::min(hitArea.position.y, knobBounds.position.y);
		hitArea.size.y = std::max(hitArea.size.y, knobBounds.size.y);
		if (hitArea.contains(mouseCoords)) {
			dragging = true;
			setFromMouse(mouseCoords.x);
			return true;
		}
		return false;
	}
	if (dragging) {			// mouse moved while the button is held
		setFromMouse(mouseCoords.x);
		return true;
	}
	return false;
}

void Slider::setFromMouse(float mouseX) {
	sf::FloatRect bounds = track.getGlobalBounds();
	float t = std::clamp((mouseX - bounds.position.x) / bounds.size.x, 0.f, 1.f);
	float raw = minValue + t * (maxValue - minValue);
	float snapped = std::clamp(minValue + std::round((raw - minValue) / step) * step, minValue, maxValue);
	if (snapped != value) {
		value = snapped;
		updateKnob();
		updateLabel();
		changeFunction(value);
	}
}

void Slider::updateKnob() {
	sf::FloatRect bounds = track.getGlobalBounds();
	float t = (maxValue > minValue) ? (value - minValue) / (maxValue - minValue) : 0.f;
	knob.setPosition({ std::round(bounds.position.x + t * bounds.size.x), bounds.position.y + bounds.size.y / 2.f });
}

void Slider::updateLabel() {
	char buffer[64];
	snprintf(buffer, sizeof(buffer), "%s: %.*f%s", name.c_str(), decimals, value, unit.c_str());
	label.setString(buffer);
}

void Slider::draw(sf::RenderWindow& window) const {
	window.draw(label);
	window.draw(track);
	window.draw(knob);
}
