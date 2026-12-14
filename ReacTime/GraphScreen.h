#pragma once
#include "Screen.h"
#include <vector>

class GraphScreen : public Screen {
private:
	sf::Texture graphTexture;		// textures declared before the sprites that use them
	sf::Texture vertexTexture;
	sf::Texture tooltipBoxTexture;		// TooltipBox.png: cut in a 3x3 grid, corners keep their size, edges and center stretch
	sf::Texture tooltipArrowTexture;	// TooltipArrow.png: arrow pointing down, its top row touches the box
	sf::Font font;					// declared before tooltipText, which uses it

	sf::Sprite graphBackground;
	std::vector<sf::Sprite> vertexVector;
	std::vector<sf::Text> axisLabels;			// numbers next to the ticks: 0-5 s on x, 0-900 ms on y
	static inline const sf::Color labelColor{ 200, 200, 200 };
	void buildAxisLabels();
	std::vector<sf::Vector2f> vertexValues;		// (delay in ms, reaction time in ms) of each vertex, same order as vertexVector

	sf::VertexArray graphLine{ sf::PrimitiveType::Triangles };	// connects the vertices, sorted by delay (x)
	static inline const sf::Color lineColor{ 50, 50, 50 };		// matches the dark axes and points
	static constexpr float lineThickness = 4.f;					// pixels; the points cover the joints

	void updateGraphLine();

	// tooltip with the values of the vertex under the mouse
	std::optional<std::size_t> hoveredVertex;
	sf::Text tooltipText;
	sf::VertexArray tooltipBox{ sf::PrimitiveType::Triangles };	// TooltipBox.png stretched around the text (9-slice)
	sf::Vector2f tooltipSize;			// size of tooltipBox in pixels
	sf::Sprite tooltipArrow;			// points from the box to the vertex, flipped when the box is below it
	sf::CircleShape hoverRing;			// highlights the hovered vertex
	static inline const sf::Color tooltipFill{ 50, 50, 50 };		// fallback color when the PNGs are missing
	static inline const sf::Color tooltipAccent{ 230, 230, 230 };	// text color
	static constexpr float tooltipScale = 2.f;			// tooltip art is drawn this many times bigger
	static inline const sf::Color tooltipShadow{ 0, 0, 0, 70 };
	static constexpr float hoverRadius = 12.f;			// how close the mouse must be to a vertex (pixels)

	void updateTooltip();
	void drawTooltip(sf::RenderWindow& window);
	void buildTooltipBox(sf::Vector2f size);			// rebuild the 9-slice box at this size

	static constexpr float graphOriginX = 79.f;			// where 0 s / 0 ms sits in GraphScreen.png (pixels): the ticks are
	static constexpr float graphOriginY = 595.f;		// 100 px (0.5 s) apart on x, the gridlines 50 px (100 ms) apart on y
	static constexpr float graphWidth = 1000.f;			// size of the axes in GraphScreen.png (pixels)
	static constexpr float graphHeight = 450.f;
	static constexpr float maxReactionTime = 900.f;		// reaction time at the top of the y axis (ms)

public:
	GraphScreen();

	void draw(sf::RenderWindow& window) override;
	void update(sf::Vector2f mouseCoords, bool isMouseLeftPressed) override;	// hover over a vertex shows its values

	void writeVertex(sf::Vector2f pos, sf::Vector2f values);	// pos relative to the axes' origin, y pointing up; values = (delay ms, reaction time ms)
	void addResult(float delay, float reactionTime);	// delay in seconds, reaction time in ms
};
