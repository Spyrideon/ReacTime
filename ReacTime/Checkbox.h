#pragma once
#include "Constants.h"
#include <string>

// a box that can be ticked, with a text label next to it
// textures: one for unticked, one for ticked (same size)
class Checkbox {
private:
	sf::Sprite box;
	sf::Text label;
	const sf::Texture* offTexture;
	const sf::Texture* onTexture;
	bool checked = false;

	std::function<void()> clickFunction;		// called when the box (or its label) is clicked
public:
	Checkbox(const sf::Texture& off, const sf::Texture& on, const sf::Font& font, const std::string& text, std::function<void()> clickFunc);

	void setPosition(sf::Vector2f pos);			// top left of the box
	void setChecked(bool isChecked);
	bool isChecked() const { return checked; }

	bool update(sf::Vector2f mouseCoords, bool isMouseLeftPressed);	// true if the click hit the checkbox
	void draw(sf::RenderWindow& window) const;
};
