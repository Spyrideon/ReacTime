#pragma once
#include "Constants.h"
#include "TestSettings.h"
#include "Checkbox.h"
#include "Slider.h"
#include <vector>

// collapsible menu on the right of the reaction screen: pick the test mode and change its settings live
// open: panel with an X to close it. Collapsed: only a small tab that opens it again
class TestMenu {
private:
	enum SliderId { ClicksSlider, MinDelaySlider, MaxDelaySlider, TargetSizeSlider, SliderCount };

	TestSettings& settings;		// the menu writes straight into these
	const sf::Font& font;

	sf::Texture panelTexture;
	sf::Texture tabTexture;
	sf::Texture closeTexture;
	sf::Texture checkOffTexture;
	sf::Texture checkOnTexture;
	sf::Texture trackTexture;
	sf::Texture knobTexture;

	sf::Sprite panel;
	sf::Sprite tab;
	sf::Sprite closeButton;
	sf::Text title;

	std::vector<Checkbox> modeBoxes;	// one per TestMode, in the same order
	std::vector<Slider> sliders;		// indexed by SliderId
	bool open = true;

	void selectMode(TestMode mode);
	bool sliderVisible(int id) const;	// each mode only shows the sliders it uses
	void layout();						// places everything; called when the visible sliders change
public:
	TestMenu(TestSettings& settings, const sf::Font& font);

	bool update(sf::Vector2f mouseCoords, bool isMouseLeftPressed);	// true if the mouse event belongs to the menu
	void release();
	void draw(sf::RenderWindow& window) const;
};
