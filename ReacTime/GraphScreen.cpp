#include "GraphScreen.h"
#include "Assets.h"
#include <algorithm>

GraphScreen::GraphScreen() :
	graphTexture(loadTexture("assets/textures/GraphScreen.png", { WindowWidth, WindowHeight }, sf::Color(230, 230, 230))),
	vertexTexture(loadTexture("assets/textures/Point.png", { 5, 5 }, sf::Color(50, 50, 50))),
	graphBackground(graphTexture) {

	graphBackground.setTextureRect(sf::IntRect({ 0,0 }, { 1200,675 }));
	vertexVector.reserve(100);
}

void GraphScreen::draw(sf::RenderWindow& window) {
	window.draw(graphBackground);

	if (graphLine.getVertexCount() > 0)		// draw the line first so the points sit on top
		window.draw(graphLine);

	for (const auto& vertex : vertexVector) {
		window.draw(vertex);
	}
}

void GraphScreen::writeVertex(sf::Vector2f pos) {
	sf::Sprite sprite(vertexTexture);		// initialize new vertex sprite

	sprite.setTextureRect(sf::IntRect({ 0,0 }, { 5, 5 }));
	sprite.setScale({ 3.f,3.f });
	sprite.setOrigin(sf::Vector2f{ 2.5f, 2.5f });
	sprite.setPosition({ graphOffset + pos.x, WindowHeight - graphOffset - pos.y });

	vertexVector.push_back(sprite);			// then place in vector
	updateGraphLine();
}

void GraphScreen::updateGraphLine() {			// rebuild the line through all vertices, left to right
	std::vector<sf::Vector2f> points;
	points.reserve(vertexVector.size());
	for (const auto& vertex : vertexVector)
		points.push_back(vertex.getPosition());

	std::sort(points.begin(), points.end(),
		[](const sf::Vector2f& a, const sf::Vector2f& b) { return a.x < b.x; });

	graphLine.clear();
	for (std::size_t i = 1; i < points.size(); ++i) {	// one thick quad (two triangles) per segment
		sf::Vector2f dir = points[i] - points[i - 1];
		float length = dir.length();
		if (length == 0.f)
			continue;
		sf::Vector2f offset = dir.perpendicular() / length * (lineThickness / 2.f);

		sf::Vector2f a = points[i - 1] + offset, b = points[i - 1] - offset;
		sf::Vector2f c = points[i] + offset, d = points[i] - offset;
		for (const auto& corner : { a, b, c, b, d, c })
			graphLine.append(sf::Vertex{ corner, lineColor });
	}
}

void GraphScreen::addResult(float delay, float reactionTime) {		// map a test result onto the axes
	float x = std::clamp(delay / DelayLimitHigh, 0.f, 1.f) * graphWidth;
	float y = std::clamp(reactionTime / maxReactionTime, 0.f, 1.f) * graphHeight;
	writeVertex({ x, y });
}
