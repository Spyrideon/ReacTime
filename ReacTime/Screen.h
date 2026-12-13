#pragma once
#include "Constants.h"

// base class of every screen below the navigation bar
class Screen {
public:
	virtual ~Screen() = default;

	virtual void draw(sf::RenderWindow& window) = 0;

	virtual void update(sf::Vector2f /*mouseCoords*/, bool /*isMouseLeftPressed*/) {}
	virtual void release(sf::Vector2f /*mouseCoords*/) {}		// mouse button let go (ends slider dragging)
};
