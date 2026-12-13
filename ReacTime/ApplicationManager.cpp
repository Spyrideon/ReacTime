#include "ApplicationManager.h"
#include "Assets.h"

ApplicationManager::ApplicationManager() :
	graphButton(
		{ (WindowWidth / 2) - 120.f,20.f },
		"assets/textures/GraphButton.png",
		[this]() {changeScreen(AppScreen::Graph); },
		{ 30.f, 0.f }),
	reacButton(
		{ (WindowWidth / 2) + 120.f,20.f },
		"assets/textures/ReacTButton.png",
		[this]() {changeScreen(AppScreen::ReacT); }),
	reacT([this](TestResult result) {addResult(result); }),
	current(&reacT),
	navBarTexture(loadTexture("assets/textures/NavigationBanner.png", { 200, 20 }, sf::Color(50, 50, 50))),
	navBar(navBarTexture) {

	navBar.setTextureRect(sf::IntRect({ 0,0 }, { 200,20 }));
	navBar.setScale({ 6.f,6.f });		// 200x20 * 6 = full window width, NavBarHeight tall
}

void ApplicationManager::update(sf::RenderWindow& window) {
	while (const std::optional event = window.pollEvent()) {
		if (event->is<sf::Event::Closed>())
			window.close();
		if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
			if (mousePressed->button != sf::Mouse::Button::Left)
				continue;			// only the left button counts as a click
			sf::Vector2f mouseWorldPos = window.mapPixelToCoords(mousePressed->position);
			graphButton.update(mouseWorldPos, true);
			reacButton.update(mouseWorldPos, true);
			current->update(mouseWorldPos, true);
		}
		else if (const auto* mouseMoved = event->getIf<sf::Event::MouseMoved>()) {
			sf::Vector2f mouseWorldPos = window.mapPixelToCoords(mouseMoved->position);
			graphButton.update(mouseWorldPos, false);
			reacButton.update(mouseWorldPos, false);
			current->update(mouseWorldPos, false);
		}
		else if (const auto* mouseReleased = event->getIf<sf::Event::MouseButtonReleased>()) {
			if (mouseReleased->button != sf::Mouse::Button::Left)
				continue;
			sf::Vector2f mouseWorldPos = window.mapPixelToCoords(mouseReleased->position);
			current->release(mouseWorldPos);
			graphButton.release(mouseWorldPos);	// may switch screens, so after current->release
			reacButton.release(mouseWorldPos);
		}
	}

	reacT.tick();

	draw(window);
}

void ApplicationManager::draw(sf::RenderWindow& window) {
	window.clear();

	current->draw(window);
	window.draw(navBar);
	graphButton.draw(window);
	reacButton.draw(window);

	window.display();
}

void ApplicationManager::changeScreen(AppScreen changeTo) {		// point current to the screen that should be drawn
	switch (changeTo) {
	case AppScreen::Graph:
		reacT.cancelTest();			// a running test can't be finished on the graph screen
		current = &graph;
		break;
	case AppScreen::ReacT:
		current = &reacT;
		break;
	default:
		printf("Not accepted AppScreen state!\n");
		break;
	}
}

void ApplicationManager::addResult(TestResult result) {		// store result and add its vertex to the graph
	results.push_back(result);
	graph.addResult(result.delay, result.reactionTime);
}
