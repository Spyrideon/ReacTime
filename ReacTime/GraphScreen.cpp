#include "GraphScreen.h"
#include "Assets.h"
#include <algorithm>
#include <cmath>

GraphScreen::GraphScreen() :
	graphTexture(loadTexture("assets/textures/GraphScreen.png", { WindowWidth, WindowHeight }, sf::Color(230, 230, 230))),
	vertexTexture(loadTexture("assets/textures/Point.png", { 5, 5 }, sf::Color(50, 50, 50))),
	tooltipBoxTexture(loadTexture("assets/textures/TooltipBox.png", { 9, 9 }, tooltipFill)),
	tooltipArrowTexture(loadTexture("assets/textures/TooltipArrow.png", { 7, 4 }, tooltipFill)),
	font(loadFont("assets/font/ByteBounce.ttf")),
	graphBackground(graphTexture),
	tooltipText(font, "", 24),
	tooltipArrow(tooltipArrowTexture) {

	graphBackground.setTextureRect(sf::IntRect({ 0,0 }, { 1200,675 }));
	vertexVector.reserve(100);
	vertexValues.reserve(100);

	tooltipText.setFillColor(tooltipAccent);
	tooltipArrow.setOrigin({ tooltipArrowTexture.getSize().x / 2.f, 0.f });	// top middle touches the box

	hoverRing.setRadius(11.f);
	hoverRing.setOrigin({ 11.f, 11.f });
	hoverRing.setFillColor(sf::Color::Transparent);
	hoverRing.setOutlineColor(lineColor);
	hoverRing.setOutlineThickness(2.f);

	buildAxisLabels();
}

void GraphScreen::buildAxisLabels() {
	static constexpr unsigned int labelSize = 16;
	constexpr float xTickSpacing = 100.f;		// pixels between the big x ticks (0.5 s)
	constexpr float yGridSpacing = 50.f;		// pixels between the gridlines (100 ms)
	constexpr float xLabelTop = 615.f;			// just under the ticks, above the DELAY text
	constexpr float yLabelRight = 60.f;			// just left of the y axis ticks

	auto addLabel = [this](const std::string& string) -> sf::Text& {
		sf::Text& label = axisLabels.emplace_back(font, string, labelSize);
		label.setFillColor(labelColor);
		label.setOrigin(label.getLocalBounds().position);		// position the visible glyphs
		return label;
	};

	axisLabels.reserve(21);
	char buffer[16];
	for (int i = 0; i <= 8; ++i) {				// x: 0 s to 4 s, centered under each big tick
		snprintf(buffer, sizeof(buffer), "%g s", i * 0.5);
		sf::Text& label = addLabel(buffer);
		float width = label.getLocalBounds().size.x;
		label.setPosition({ std::round(graphOriginX + i * xTickSpacing - width / 2.f), xLabelTop });
	}
	for (int i = 0; i <= 9; ++i) {				// y: 0 ms to 900 ms, right aligned and centered on each gridline
		snprintf(buffer, sizeof(buffer), "%d", i * 100);
		sf::Text& label = addLabel(buffer);
		sf::Vector2f size = label.getLocalBounds().size;
		label.setPosition({ std::round(yLabelRight - size.x), std::round(graphOriginY - i * yGridSpacing - size.y / 2.f) });
	}
}

void GraphScreen::draw(sf::RenderWindow& window) {
	window.draw(graphBackground);
	for (const auto& label : axisLabels)
		window.draw(label);

	if (graphLine.getVertexCount() > 0)		// draw the line first so the points sit on top
		window.draw(graphLine);

	for (const auto& vertex : vertexVector) {
		window.draw(vertex);
	}

	drawTooltip(window);					// last, so it covers the line and other points
}

void GraphScreen::update(sf::Vector2f mouseCoords, bool /*isMouseLeftPressed*/) {	// find the vertex under the mouse
	std::optional<std::size_t> nearest;
	float nearestDistance = hoverRadius;
	if (mouseCoords.y >= NavBarHeight) {			// the navigation bar covers anything above it
		for (std::size_t i = 0; i < vertexVector.size(); ++i) {
			float distance = (vertexVector[i].getPosition() - mouseCoords).length();
			if (distance <= nearestDistance) {	// closest one wins when points overlap
				nearestDistance = distance;
				nearest = i;
			}
		}
	}

	if (nearest != hoveredVertex) {
		hoveredVertex = nearest;
		updateTooltip();
	}
}

void GraphScreen::updateTooltip() {			// text and box size for the hovered vertex
	if (!hoveredVertex)
		return;

	const sf::Vector2f values = vertexValues[*hoveredVertex];
	char buffer[64];
	snprintf(buffer, sizeof(buffer), "%dms, %dms", int(std::lround(values.x)), int(std::lround(values.y)));
	tooltipText.setString(buffer);
	sf::FloatRect textBounds = tooltipText.getLocalBounds();
	tooltipText.setOrigin(textBounds.position);		// position the visible glyphs, not the font's line box

	constexpr float paddingX = 12.f, paddingY = 9.f;
	auto toPixelGrid = [](float v) { return std::ceil(v / tooltipScale) * tooltipScale; };	// whole art pixels stay crisp
	buildTooltipBox({ toPixelGrid(textBounds.size.x + 2.f * paddingX), toPixelGrid(textBounds.size.y + 2.f * paddingY) });
}

void GraphScreen::buildTooltipBox(sf::Vector2f size) {
	tooltipSize = size;
	tooltipBox.clear();

	const sf::Vector2f tex = sf::Vector2f(tooltipBoxTexture.getSize());
	const sf::Vector2f slice{ std::floor(tex.x / 3.f), std::floor(tex.y / 3.f) };	// corner size in the PNG
	const sf::Vector2f corner = slice * tooltipScale;							// corner size on screen

	// column / row edges on screen and in the texture
	const float xs[4] = { 0.f, corner.x, size.x - corner.x, size.x };
	const float ys[4] = { 0.f, corner.y, size.y - corner.y, size.y };
	const float us[4] = { 0.f, slice.x, tex.x - slice.x, tex.x };
	const float vs[4] = { 0.f, slice.y, tex.y - slice.y, tex.y };

	for (int row = 0; row < 3; ++row) {
		for (int col = 0; col < 3; ++col) {
			sf::Vertex tl{ { xs[col], ys[row] }, sf::Color::White, { us[col], vs[row] } };
			sf::Vertex tr{ { xs[col + 1], ys[row] }, sf::Color::White, { us[col + 1], vs[row] } };
			sf::Vertex bl{ { xs[col], ys[row + 1] }, sf::Color::White, { us[col], vs[row + 1] } };
			sf::Vertex br{ { xs[col + 1], ys[row + 1] }, sf::Color::White, { us[col + 1], vs[row + 1] } };
			for (const auto& v : { tl, tr, bl, tr, br, bl })
				tooltipBox.append(v);
		}
	}
}

void GraphScreen::drawTooltip(sf::RenderWindow& window) {
	if (!hoveredVertex)
		return;

	constexpr float gap = 10.f;				// space between the vertex and the arrow's tip
	constexpr float margin = 6.f;			// smallest distance to the window's edges
	constexpr float shadowOffset = 3.f;
	static const sf::Color shadowColor{ 0, 0, 0, 70 };

	const sf::Vector2f anchor = vertexVector[*hoveredVertex].getPosition();
	const sf::Vector2f arrowSize = sf::Vector2f(tooltipArrowTexture.getSize()) * tooltipScale;
	const float width = tooltipSize.x, height = tooltipSize.y;

	// above the vertex; below it when there is no room under the navigation bar
	bool below = anchor.y - gap - arrowSize.y - height < NavBarHeight + margin;
	float boxY = below ? anchor.y + gap + arrowSize.y : anchor.y - gap - arrowSize.y - height;
	float boxX = std::clamp(anchor.x - width / 2.f, margin, WindowWidth - margin - width);	// stay inside the window
	boxX = std::round(boxX);
	boxY = std::round(boxY);

	// arrow points at the vertex, but never past the box's corners
	const float cornerX = std::floor(tooltipBoxTexture.getSize().x / 3.f) * tooltipScale;
	const float arrowX = std::round(std::clamp(anchor.x, boxX + cornerX + arrowSize.x / 2.f, boxX + width - cornerX - arrowSize.x / 2.f));
	tooltipArrow.setScale({ tooltipScale, below ? -tooltipScale : tooltipScale });	// flipped: points up
	tooltipArrow.setPosition({ arrowX, below ? boxY : boxY + height });

	hoverRing.setPosition(anchor);
	window.draw(hoverRing);

	sf::RenderStates states(&tooltipBoxTexture);
	states.transform.translate({ boxX, boxY });

	// soft shadow: the same art, shifted and tinted see-through black
	sf::VertexArray shadow = tooltipBox;
	for (std::size_t i = 0; i < shadow.getVertexCount(); ++i)
		shadow[i].color = shadowColor;
	sf::RenderStates shadowStates = states;
	shadowStates.transform.translate({ shadowOffset, shadowOffset });
	window.draw(shadow, shadowStates);
	tooltipArrow.setColor(shadowColor);
	window.draw(tooltipArrow, sf::Transform().translate({ shadowOffset, shadowOffset }));

	window.draw(tooltipBox, states);
	tooltipArrow.setColor(sf::Color::White);
	window.draw(tooltipArrow);

	sf::FloatRect textBounds = tooltipText.getLocalBounds();
	tooltipText.setPosition({ boxX + std::round((width - textBounds.size.x) / 2.f), boxY + std::round((height - textBounds.size.y) / 2.f) });
	window.draw(tooltipText);
}

void GraphScreen::writeVertex(sf::Vector2f pos, sf::Vector2f values) {
	sf::Sprite sprite(vertexTexture);		// initialize new vertex sprite

	sprite.setTextureRect(sf::IntRect({ 0,0 }, { 5, 5 }));
	sprite.setScale({ 3.f,3.f });
	sprite.setOrigin(sf::Vector2f{ 2.5f, 2.5f });
	sprite.setPosition({ graphOriginX + pos.x, graphOriginY - pos.y });

	vertexVector.push_back(sprite);			// then place in vector
	vertexValues.push_back(values);			// keep the real values for the tooltip (the position is clamped to the axes)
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
	writeVertex({ x, y }, { delay * 1000.f, reactionTime });
}
