#ifndef FALLESWEN_SEASONSMANAGER_H
#define FALLESWEN_SEASONSMANAGER_H

#include <SFML/Graphics/RenderWindow.hpp>
#include "../utilities/Logger.h"
#include "../maps/Map.h"
#include "SeasonType.h"

class SeasonsManager
{
public:
	SeasonsManager(Map* mapHandle, SeasonType startSeason, sf::Time timeToChange);

	void update();
	SeasonType getCurrentSeason();
	SeasonType getNextSeason();

protected:

private:
	Map* mapHandle;
	SeasonType currentSeason;

	sf::Time timeToChange;
	sf::Clock clock;

	void changeSeason();
};

#endif //FALLESWEN_SEASONSMANAGER_H

