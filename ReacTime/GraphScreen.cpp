#include "GraphScreen.h"
#include <algorithm>

GraphScreen::GraphScreen() : graphBackground(graphTexture){
	if (!graphTexture.loadFromFile("assets/textures/GraphScreen.png"))			// initialize textures
		printf("Graph Background Texture could not be loaded from file! \n");
	if (!vertexTexture.loadFromFile("assets/textures/Point.png"))
		printf("Vertex Texture could not be loaded from file! \n");
	graphBackground.setTexture(graphTexture);
	graphBackground.setTextureRect(sf::IntRect({ 0,0 }, { 1200,675 }));

	vertexVector.reserve(100);			// initialize vector that stores vertices
	//writeVertex({ 0.f,0.f });
}

void GraphScreen::draw(sf::RenderWindow& window) {
	window.draw(graphBackground);

	for (const auto& vertex : vertexVector) {
		window.draw(vertex);
	}
}

void GraphScreen::writeVertex(sf::Vector2f pos) {
	if (vertexVector.size() >= 100)			// protect from overflow
		return;

	sf::Sprite sprite(vertexTexture);		// initialize new vertex sprite
	
	sprite.setTextureRect(sf::IntRect({0,0}, {5, 5}));
	sprite.setScale({ 3.f,3.f });
	sprite.setOrigin(sf::Vector2f{2.5f, 2.5f});
	sprite.setPosition({80.f + pos.x, WindowHeight - 80.f - pos.y});

	vertexVector.emplace_back(sprite);		// then place in vector
}

void GraphScreen::addResult(float delay, float reactionTime) {		// map a test result onto the axes
	float x = std::clamp(delay / MaxDelay, 0.f, 1.f) * graphWidth;
	float y = std::clamp(reactionTime / maxReactionTime, 0.f, 1.f) * graphHeight;
	writeVertex({ x, y });
}
