#pragma once
#include "Button.h"
#include "Screen.h"
#include "Constants.h"
#include <random>

// capture current screen state (reaction test running, finished etc.)
enum class State {
	Idle,
	Waiting,
	Stimulus,
	TooEarly,
	Finished
};

// result of one reaction test
struct TestResult {
	float delay;			// random delay before the stimulus (seconds)
	float reactionTime;		// time from stimulus to click (milliseconds)
};

class ReacTScreen : public Screen {
private:
	Button startButton;		// button to start a reaction test
	State state = State::Idle;

	sf::RectangleShape background{ sf::Vector2f(float(WindowWidth), float(WindowHeight)) };	// colored screen, acts as the click cue
	sf::Clock clock;		// measures the delay first, then the reaction time
	float delay = 0.f;		// random delay of the current test (seconds)
	std::mt19937 rng{ std::random_device{}() };

	std::function<void(TestResult)> resultFunction;		// called with the result of every valid test

public:
	ReacTScreen(std::function<void(TestResult)> resultFunc);

	void draw(sf::RenderWindow& window) override;
	void update(sf::Vector2f mouseCoords, bool isMouseLeftPressed) override;
	void tick();			// called every frame, shows the stimulus once the delay ran out

	void startTest();
	void cancelTest();

};
