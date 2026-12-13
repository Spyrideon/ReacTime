#include "ReacTScreen.h"
#include "Assets.h"
#include <algorithm>
#include <numeric>
#include <cmath>

namespace {
	constexpr float FalseStartPause = 0.8f;		// seconds the orange screen shows before the click is retried
}

ReacTScreen::ReacTScreen(std::function<void(TestResult)> resultFunc) :
	font(loadFont("assets/font/ByteBounce.ttf")),
	menu(settings, font),
	startButton(
		{ WindowWidth / 2.f,WindowHeight - 150.f },
		"assets/textures/StartButton.png",
		[this]() {startTest(); },
		{ 15.f,0.f }),
	backgroundTexture(loadTexture("assets/textures/ReacTBackground.png", { WindowWidth, WindowHeight }, sf::Color(30, 32, 44))),
	background(backgroundTexture),
	targetTexture(loadTexture("assets/textures/Target.png", { 16, 16 }, sf::Color(230, 60, 60))),
	target(targetTexture),
	text(font, "", 32) {

	resultFunction = resultFunc;
	text.setFillColor(sf::Color::White);
	text.setOutlineColor(sf::Color(20, 20, 20));
	text.setOutlineThickness(2.f);
}

bool ReacTScreen::isRunning() const {
	return state == TestState::Waiting || state == TestState::Stimulus || state == TestState::FalseStart;
}

void ReacTScreen::drawText(sf::RenderWindow& window, const std::string& line, float y, unsigned int size) {
	text.setCharacterSize(size);
	text.setString(line);
	sf::FloatRect bounds = text.getLocalBounds();
	text.setOrigin({ std::round(bounds.position.x + bounds.size.x / 2.f), 0.f });	// centered horizontally
	text.setPosition({ WindowWidth / 2.f, y });
	window.draw(text);
}

void ReacTScreen::draw(sf::RenderWindow& window) {
	window.draw(background);

	bool targetMode = active.mode == TestMode::Target;
	std::string progress = "Click " + std::to_string(std::min(clicksDone + 1, active.clicks)) + " / " + std::to_string(active.clicks);

	switch (state) {
	case TestState::Idle:
		drawText(window, "Pick a test in the menu and press start", 160.f, 32);
		startButton.draw(window);
		break;

	case TestState::Waiting:				// red: wait for the cue (target mode: wait for the target)
		if (!targetMode) {
			cue.setFillColor(sf::Color(170, 40, 40));
			window.draw(cue);
		}
		drawText(window, targetMode ? "Wait for the target..." : "Wait for green...", 160.f, 32);
		if (active.clicks > 1)
			drawText(window, progress, 210.f, 24);
		break;

	case TestState::Stimulus:				// green: click now (target mode: click the target)
		if (targetMode) {
			window.draw(target);
		}
		else {
			cue.setFillColor(sf::Color(40, 170, 70));
			window.draw(cue);
			drawText(window, "CLICK!", 160.f, 32);
		}
		if (active.clicks > 1)
			drawText(window, progress, 210.f, 24);
		break;

	case TestState::FalseStart:				// orange: too early, the same click comes again
		cue.setFillColor(sf::Color(210, 130, 30));
		window.draw(cue);
		drawText(window, "Too early! Again...", 160.f, 32);
		if (active.clicks > 1)
			drawText(window, progress, 210.f, 24);
		break;

	case TestState::TooEarly:				// orange: clicked before the cue, test not recorded
		cue.setFillColor(sf::Color(210, 130, 30));
		window.draw(cue);
		drawText(window, "Too early! Press start to try again", 160.f, 32);
		startButton.draw(window);
		break;

	case TestState::Finished: {				// summary of the test, ready for the next one
		float average = std::accumulate(reactionTimes.begin(), reactionTimes.end(), 0.f) / reactionTimes.size();
		if (reactionTimes.size() == 1) {
			drawText(window, "Reaction time: " + std::to_string(int(std::round(average))) + " ms", 160.f, 32);
		}
		else {
			auto [best, worst] = std::minmax_element(reactionTimes.begin(), reactionTimes.end());
			drawText(window, "Average: " + std::to_string(int(std::round(average))) + " ms", 160.f, 32);
			drawText(window, "Best: " + std::to_string(int(std::round(*best))) + " ms    Worst: "
				+ std::to_string(int(std::round(*worst))) + " ms", 210.f, 24);
			std::string extra = "False starts: " + std::to_string(falseStarts);
			if (targetMode)
				extra += "    Misses: " + std::to_string(misses);
			drawText(window, extra, 250.f, 24);
		}
		startButton.draw(window);
		break;
	}

	default:
		printf("Unknown ReacTScreen state!\n");
	}

	if (!isRunning())				// the menu only shows between tests
		menu.draw(window);
}

void ReacTScreen::update(sf::Vector2f mouseCoords, bool isMouseLeftPressed) {
	if (!isRunning() && menu.update(mouseCoords, isMouseLeftPressed))
		return;					// the menu used this mouse event

	bool clicked = isMouseLeftPressed && mouseCoords.y > NavBarHeight;	// ignore clicks on the navigation bar

	switch (state) {
	case TestState::Idle:
	case TestState::TooEarly:
	case TestState::Finished:
		startButton.update(mouseCoords, isMouseLeftPressed);
		break;

	case TestState::Waiting:
		if (clicked) {
			if (active.mode == TestMode::Single) {
				state = TestState::TooEarly;
			}
			else {
				falseStarts++;
				state = TestState::FalseStart;
				clock.restart();
			}
			printf("Too early!\n");
		}
		break;

	case TestState::Stimulus:
		if (clicked) {
			float reactionTime = clock.getElapsedTime().asMicroseconds() / 1000.f;
			if (active.mode == TestMode::Target && !target.getGlobalBounds().contains(mouseCoords)) {
				misses++;		// missed the target, keep waiting for a hit
				break;
			}
			recordClick(reactionTime);
		}
		break;

	case TestState::FalseStart:
		break;

	default:
		printf("Unknown ReacTScreen state!\n");
	}
}

void ReacTScreen::release(sf::Vector2f mouseCoords) {
	menu.release();
	if (!isRunning())
		startButton.release(mouseCoords);	// starts the test
}

void ReacTScreen::tick() {
	if (state == TestState::Waiting && clock.getElapsedTime().asSeconds() >= delay) {
		state = TestState::Stimulus;
		clock.restart();
	}
	else if (state == TestState::FalseStart && clock.getElapsedTime().asSeconds() >= FalseStartPause) {
		startRound();
	}
}

void ReacTScreen::startTest() {
	active = settings;
	if (active.mode == TestMode::Single)
		active.clicks = 1;
	clicksDone = 0;
	falseStarts = 0;
	misses = 0;
	reactionTimes.clear();
	menu.release();
	startRound();
}

void ReacTScreen::startRound() {
	std::uniform_real_distribution<float> distribution(active.minDelay, std::max(active.minDelay, active.maxDelay));
	delay = distribution(rng);

	if (active.mode == TestMode::Target) {		// put the target somewhere new, below the navigation bar
		sf::Vector2u textureSize = targetTexture.getSize();
		float scale = active.targetSize / float(textureSize.x);
		target.setScale({ scale, scale });
		float size = active.targetSize;
		std::uniform_real_distribution<float> x(20.f, WindowWidth - size - 20.f);
		std::uniform_real_distribution<float> y(NavBarHeight + 20.f, WindowHeight - size - 20.f);
		target.setPosition({ std::round(x(rng)), std::round(y(rng)) });
	}

	clock.restart();
	state = TestState::Waiting;
}

void ReacTScreen::recordClick(float reactionTime) {
	printf("Delay: %.2f s, reaction time: %.0f ms\n", delay, reactionTime);
	reactionTimes.push_back(reactionTime);
	resultFunction({ delay, reactionTime });
	clicksDone++;

	if (clicksDone >= active.clicks)
		state = TestState::Finished;
	else
		startRound();			// new random delay before the next click
}

void ReacTScreen::cancelTest() {		// abort a running test, e.g. when switching screens
	if (isRunning())
		state = TestState::Idle;
}
