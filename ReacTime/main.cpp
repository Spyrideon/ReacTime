#include "Constants.h"
#include "ApplicationManager.h"

int main()
{
	sf::RenderWindow window(sf::VideoMode({ WindowWidth, WindowHeight }), "ReacTime", sf::Style::Default);
	window.setFramerateLimit(60);		// don't combine with setVerticalSyncEnabled, SFML says use one or the other

	ApplicationManager applicationManager;

	while (window.isOpen())
	{
		applicationManager.update(window);
	}
	return 0;
}
