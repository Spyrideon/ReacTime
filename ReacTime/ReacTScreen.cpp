#include "ReacTScreen.h"

ReacTScreen::ReacTScreen(std::function<void(TestResult)> resultFunc) : startButton(
	{ WindowWidth/2.f,WindowHeight - 150.f }, 
	"assets/textures/StartButton.png", 
	[this]() {startTest(); },
	{15.f,0.f}) {

	resultFunction = resultFunc;
}

void ReacTScreen::draw(sf::RenderWindow& window) {
	switch (state) {
	case State::Idle:
		startButton.draw(window);
		break;
	case State::Waiting:				// red: wait for the cue
		background.setFillColor(sf::Color(170, 40, 40));
		window.draw(background);
		break;

	case State::Stimulus:				// green: click now
		background.setFillColor(sf::Color(40, 170, 70));
		window.draw(background);
		break;

	case State::TooEarly:				// orange: clicked before the cue, test not recorded
		background.setFillColor(sf::Color(210, 130, 30));
		window.draw(background);
		startButton.draw(window);
		break;

	case State::Finished:				// blue: result recorded, ready for the next test
		background.setFillColor(sf::Color(50, 90, 160));
		window.draw(background);
		startButton.draw(window);
		break;

	default:
		printf("Unknown ReacTScreen state!");
	}
}

void ReacTScreen::update(sf::Vector2f mouseCoords, bool isMouseLeftPressed) {
	bool clicked = isMouseLeftPressed && mouseCoords.y > NavBarHeight;	// ignore clicks on the navigation bar

	switch (state) {
	case State::Idle:
		startButton.update(mouseCoords, isMouseLeftPressed);
		break;
	case State::Waiting:
		if (clicked) {
			state = State::TooEarly;
			printf("Too early!\n");
		}
		break;

	case State::Stimulus:
		if (clicked) {
			float reactionTime = clock.getElapsedTime().asMicroseconds() / 1000.f;
			state = State::Finished;
			printf("Delay: %.2f s, reaction time: %.0f ms\n", delay, reactionTime);
			resultFunction({ delay, reactionTime });
		}
		break;

	case State::TooEarly:
	case State::Finished:
		startButton.update(mouseCoords, isMouseLeftPressed);
		break;

	default:
		printf("Unknown ReacTScreen state!");
	}
}

void ReacTScreen::tick() {
	if (state == State::Waiting && clock.getElapsedTime().asSeconds() >= delay) {
		state = State::Stimulus;
		clock.restart();
	}
}

void ReacTScreen::startTest() {
	std::uniform_real_distribution<float> distribution(MinDelay, MaxDelay);
	delay = distribution(rng);
	clock.restart();
	state = State::Waiting;
}

void ReacTScreen::cancelTest() {		// abort a running test, e.g. when switching screens
	if (state == State::Waiting || state == State::Stimulus)
		state = State::Idle;
}
