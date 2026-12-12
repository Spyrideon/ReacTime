#include "TestMenu.h"
#include "Assets.h"
#include <cmath>

namespace {
	const sf::Color fallbackPanel(40, 44, 60);
	const sf::Color fallbackLight(220, 220, 230);
	const sf::Color closeHover(255, 170, 170);		// tint of the X while the mouse is on it
	constexpr float border = 1.f * UiScale;			// dark outline of MenuPanel.png (also the header's divider line)
	constexpr float headerHeight = 15.f * UiScale;	// inside of the title strip, between the outline and the divider
	constexpr float bodyTop = border + headerHeight + border;	// first pixel of the body below the divider
	constexpr float bodyPadding = 12.f;				// same gap on the left, top and (with every slider shown) bottom
}

TestMenu::TestMenu(TestSettings& settings, const sf::Font& font) :
	settings(settings),
	font(font),
	panelTexture(loadTexture("assets/textures/MenuPanel.png", { 80, 112 }, fallbackPanel)),
	tabTexture(loadTexture("assets/textures/MenuTab.png", { 12, 24 }, fallbackPanel)),
	closeTexture(loadTexture("assets/textures/CloseX.png", { 7, 7 }, sf::Color(190, 60, 60))),
	checkOffTexture(loadTexture("assets/textures/Checkbox_off.png", { 7, 7 }, sf::Color(90, 90, 100))),
	checkOnTexture(loadTexture("assets/textures/Checkbox_on.png", { 7, 7 }, sf::Color(80, 200, 120))),
	trackTexture(loadTexture("assets/textures/SliderTrack.png", { 60, 4 }, sf::Color(20, 20, 30))),
	knobTexture(loadTexture("assets/textures/SliderKnob.png", { 4, 7 }, fallbackLight)),
	panel(panelTexture),
	tab(tabTexture),
	closeButton(closeTexture),
	title(font, "TEST SETTINGS", 24) {

	panel.setScale({ UiScale, UiScale });
	tab.setScale({ UiScale, UiScale });
	closeButton.setScale({ UiScale, UiScale });

	sf::FloatRect panelBounds = panel.getGlobalBounds();
	panel.setPosition({ WindowWidth - panelBounds.size.x - 12.f, NavBarHeight + 12.f });
	tab.setPosition({ WindowWidth - tab.getGlobalBounds().size.x, NavBarHeight + 12.f });

	sf::Vector2f panelPos = panel.getPosition();
	panelBounds = panel.getGlobalBounds();
	// title: same gap above, below and left of the text; the X gets the same treatment on the right
	sf::FloatRect titleBounds = title.getLocalBounds();
	title.setOrigin(titleBounds.position);		// position the visible glyphs, not the font's line box
	float titleGap = std::round((headerHeight - titleBounds.size.y) / 2.f);
	title.setPosition({ panelPos.x + border + titleGap, panelPos.y + border + titleGap });
	sf::Vector2f closeSize = closeButton.getGlobalBounds().size;
	float closeGap = std::round((headerHeight - closeSize.y) / 2.f);
	closeButton.setPosition({ panelPos.x + panelBounds.size.x - border - closeGap - closeSize.x, panelPos.y + border + closeGap });

	// --- mode checkboxes (they act like radio buttons: exactly one is ticked) ---
	modeBoxes.reserve(3);
	modeBoxes.emplace_back(checkOffTexture, checkOnTexture, font, "Single click", [this]() { selectMode(TestMode::Single); });
	modeBoxes.emplace_back(checkOffTexture, checkOnTexture, font, "Multi click", [this]() { selectMode(TestMode::Multi); });
	modeBoxes.emplace_back(checkOffTexture, checkOnTexture, font, "Click the target", [this]() { selectMode(TestMode::Target); });

	// --- sliders, every setting can be changed live ---
	sliders.reserve(SliderCount);
	sliders.emplace_back(trackTexture, knobTexture, font, "Clicks", 1.f, float(MaxClicks), 1.f, float(settings.clicks), 0, "",
		[this](float v) { this->settings.clicks = int(v); });
	sliders.emplace_back(trackTexture, knobTexture, font, "Min delay", DelayLimitLow, DelayLimitHigh, 0.1f, settings.minDelay, 1, " s",
		[this](float v) {
			this->settings.minDelay = v;
			if (this->settings.maxDelay < v) {			// keep min <= max
				this->settings.maxDelay = v;
				sliders[MaxDelaySlider].setValue(v);
			}
		});
	sliders.emplace_back(trackTexture, knobTexture, font, "Max delay", DelayLimitLow, DelayLimitHigh, 0.1f, settings.maxDelay, 1, " s",
		[this](float v) {
			this->settings.maxDelay = v;
			if (this->settings.minDelay > v) {
				this->settings.minDelay = v;
				sliders[MinDelaySlider].setValue(v);
			}
		});
	sliders.emplace_back(trackTexture, knobTexture, font, "Target size", 16.f, 128.f, 8.f, settings.targetSize, 0, " px",
		[this](float v) { this->settings.targetSize = v; });

	selectMode(settings.mode);
}

void TestMenu::selectMode(TestMode mode) {
	settings.mode = mode;
	for (size_t i = 0; i < modeBoxes.size(); i++)
		modeBoxes[i].setChecked(i == size_t(mode));
	layout();
}

bool TestMenu::sliderVisible(int id) const {
	switch (id) {
	case ClicksSlider:		return settings.mode != TestMode::Single;	// single is always 1 click
	case TargetSizeSlider:	return settings.mode == TestMode::Target;
	default:				return true;
	}
}

void TestMenu::layout() {
	sf::Vector2f pos = panel.getPosition() + sf::Vector2f(border + bodyPadding, bodyTop + bodyPadding);
	for (auto& box : modeBoxes) {
		box.setPosition(pos);
		pos.y += 36.f;
	}
	pos.y += 4.f;
	for (int i = 0; i < SliderCount; i++) {
		if (!sliderVisible(i))
			continue;
		sliders[i].setPosition(pos);
		pos.y += Slider::height;
	}
}

bool TestMenu::update(sf::Vector2f mouseCoords, bool isMouseLeftPressed) {
	if (!open) {
		if (!tab.getGlobalBounds().contains(mouseCoords))
			return false;
		if (isMouseLeftPressed)
			open = true;
		return true;
	}

	if (!isMouseLeftPressed)				// a dragged slider keeps the mouse even outside the panel
		for (auto& slider : sliders)
			if (slider.update(mouseCoords, false))
				return true;

	bool overClose = closeButton.getGlobalBounds().contains(mouseCoords);
	closeButton.setColor(overClose ? closeHover : sf::Color::White);

	if (!panel.getGlobalBounds().contains(mouseCoords))
		return false;
	if (!isMouseLeftPressed)
		return true;				// hovering the panel: don't let the screen behind react

	if (overClose) {
		open = false;
		release();
		return true;
	}
	for (auto& box : modeBoxes)
		if (box.update(mouseCoords, true))
			return true;
	for (int i = 0; i < SliderCount; i++)
		if (sliderVisible(i) && sliders[i].update(mouseCoords, true))
			return true;
	return true;
}

void TestMenu::release() {
	for (auto& slider : sliders)
		slider.release();
}

void TestMenu::draw(sf::RenderWindow& window) const {
	if (!open) {
		window.draw(tab);
		return;
	}
	window.draw(panel);
	window.draw(title);
	window.draw(closeButton);
	for (const auto& box : modeBoxes)
		box.draw(window);
	for (int i = 0; i < SliderCount; i++)
		if (sliderVisible(i))
			sliders[i].draw(window);
}
