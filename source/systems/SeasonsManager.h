#ifndef FALLESWEN_SEASONSMANAGER_H
#define FALLESWEN_SEASONSMANAGER_H

#include <SFML/Graphics/RenderWindow.hpp>
#include "../utilities/Logger.h"
#include "SeasonType.h"

class Map;
class SeasonsManager {
public:
	SeasonsManager(Map* mapHandle, SeasonType startSeason, sf::Time timeToChange);

	void update();
	SeasonType getCurrentSeason();
	SeasonType getNextSeason();

	static SeasonType getNextSeason(SeasonType type);
	
	std::string getCurrentSeasonName();

	float getCurrentTime();

	static void registerForLua();

protected:

private:
	Map* mapHandle;
	SeasonType currentSeason;

	sf::Time timeToChange;
	double clock;

	void changeSeason();
};

#endif //FALLESWEN_SEASONSMANAGER_H

