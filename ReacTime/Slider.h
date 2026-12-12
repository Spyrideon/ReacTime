#pragma once
#include "Constants.h"
#include <string>

// a track with a knob you drag; shows its value as text above the track
class Slider {
private:
	sf::Sprite track;
	sf::Sprite knob;
	sf::Text label;

	std::string name;		// text in front of the value
	std::string unit;		// text after the value, e.g. " s"
	float minValue, maxValue, step, value;
	int decimals;			// digits after the point in the label
	bool dragging = false;

	std::function<void(float)> changeFunction;	// called with the new value while dragging

	void setFromMouse(float mouseX);
	void updateKnob();
	void updateLabel();
public:
	Slider(const sf::Texture& trackTexture, const sf::Texture& knobTexture, const sf::Font& font,
		const std::string& name, float minValue, float maxValue, float step, float value,
		int decimals, const std::string& unit, std::function<void(float)> changeFunc);

	void setPosition(sf::Vector2f pos);		// top left of the label, the track sits below it
	void setValue(float newValue);			// moves the knob without calling changeFunction
	float getValue() const { return value; }

	bool update(sf::Vector2f mouseCoords, bool isMouseLeftPressed);	// true if the slider uses this mouse event
	void release() { dragging = false; }
	void draw(sf::RenderWindow& window) const;

	static constexpr float height = 64.f;		// height of one slider row (label + track)
};
