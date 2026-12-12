#pragma once

#include "Screen.h"

class GraphScreen : public Screen {
private:
	sf::Sprite graphBackground;
	sf::Texture graphTexture;

	sf::Texture vertexTexture;
	std::vector<sf::Sprite> vertexVector;

	sf::VertexArray graphLine{ sf::PrimitiveType::Triangles };	// connects the vertices, sorted by delay (x)
	static inline const sf::Color lineColor{ 50, 50, 50 };		// matches the dark axes and points
	static constexpr float lineThickness = 4.f;					// pixels; the points cover the joints

	void updateGraphLine();

	static constexpr float graphWidth = 1000.f;			// size of the axes in GraphScreen.png (pixels)
	static constexpr float graphHeight = 450.f;
	static constexpr float maxReactionTime = 900.f;		// reaction time at the top of the y axis (ms)

public:
	GraphScreen();

	void draw(sf::RenderWindow& window) override;

	void writeVertex(sf::Vector2f pos);
	void addResult(float delay, float reactionTime);	// delay in seconds, reaction time in ms
};
