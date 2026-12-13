#pragma once
#include "Button.h"
#include "Screen.h"
#include "Constants.h"
#include "TestSettings.h"
#include "TestMenu.h"
#include <random>
#include <string>
#include <vector>

// capture current screen state (reaction test running, finished etc.)
enum class TestState {
	Idle,
	Waiting,		// random delay is running
	Stimulus,		// green screen / target visible: click now
	FalseStart,		// clicked too early in a multi click or target test: short pause, then the same click again
	TooEarly,		// clicked too early in a single click test: test over, nothing recorded
	Finished
};

// result of one reaction test
struct TestResult {
	float delay;			// random delay before the stimulus (seconds)
	float reactionTime;		// time from stimulus to click (milliseconds)
};

class ReacTScreen : public Screen {
private:
	sf::Font font;			// declared first: the menu and texts below use it

	TestSettings settings;	// changed live by the menu
	TestSettings active;	// copy used by the running test, so the menu can't change a test halfway
	TestMenu menu;

	Button startButton;		// button to start a reaction test
	TestState state = TestState::Idle;

	sf::Texture backgroundTexture;
	sf::Sprite background;		// ReacTBackground.png, shown behind everything
	sf::RectangleShape cue{ sf::Vector2f(float(WindowWidth), float(WindowHeight)) };	// colored screen, acts as the click cue

	sf::Texture targetTexture;
	sf::Sprite target;			// Target.png, the thing to click in target mode

	sf::Text text;				// reused for every line of text on the screen

	sf::Clock clock;		// measures the delay first, then the reaction time
	float delay = 0.f;		// random delay of the current click (seconds)
	std::mt19937 rng{ std::random_device{}() };

	int clicksDone = 0;
	int falseStarts = 0;
	int misses = 0;			// clicks next to the target
	std::vector<float> reactionTimes;	// of the running test (ms)

	std::function<void(TestResult)> resultFunction;		// called with the result of every valid click

	void startRound();			// random delay before the next click
	void recordClick(float reactionTime);
	bool isRunning() const;
	void drawText(sf::RenderWindow& window, const std::string& line, float y, unsigned int size);

public:
	ReacTScreen(std::function<void(TestResult)> resultFunc);

	void draw(sf::RenderWindow& window) override;
	void update(sf::Vector2f mouseCoords, bool isMouseLeftPressed) override;
	void release(sf::Vector2f mouseCoords) override;
	void tick();			// called every frame, shows the stimulus once the delay ran out

	void startTest();
	void cancelTest();

};
