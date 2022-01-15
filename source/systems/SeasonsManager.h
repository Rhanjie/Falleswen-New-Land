#ifndef FALLESWEN_SEASONSMANAGER_H
#define FALLESWEN_SEASONSMANAGER_H

#include <SFML/Graphics/RenderWindow.hpp>
#include "../utilities/Logger.h"
#include "../maps/Map.h"

class SeasonsManager
{
public:
	enum Season {
		SPRING, SUMMER, AUTUMN, WINTER
	};

	SeasonsManager(Map* mapHandle, Season startSeason, sf::Time timeToChange);

	void update();
	Season getCurrentSeason();
	Season getNextSeason();

protected:

private:
	Map* mapHandle;
	Season currentSeason;

	sf::Time timeToChange;
	sf::Clock clock;

	void changeSeason();
};

#endif //FALLESWEN_SEASONSMANAGER_H

