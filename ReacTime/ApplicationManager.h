#pragma once
#include "Constants.h"
#include "ReacTScreen.h"
#include "GraphScreen.h"
#include "Button.h"
#include <vector>

// to capture the active screen (adjustable)
enum class AppScreen {
	Graph,
	ReacT
};

class ApplicationManager {
private:
	Button graphButton;
	Button reacButton;

	GraphScreen graph;
	ReacTScreen reacT;
	Screen* current;		// pointer to current screen, only switch with button logic

	sf::Texture navBarTexture;	// declared before navBar: the sprite needs the loaded texture
	sf::Sprite navBar;

	std::vector<TestResult> results;		// results of all tests, in order
public:

	ApplicationManager();

	void update(sf::RenderWindow& window);
	void draw(sf::RenderWindow& window);
	void changeScreen(AppScreen changeTo);
	void addResult(TestResult result);

};
