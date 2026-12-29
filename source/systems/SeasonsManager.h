#ifndef FALLESWEN_SEASONSMANAGER_H
#define FALLESWEN_SEASONSMANAGER_H

#include "SeasonType.h"
#include <string>
#include <SFML/System/Time.hpp>

class Map;
class SeasonsManager {
public:
	SeasonsManager(Map* mapHandle, SeasonType startSeason, sf::Time timeToChange);

	void update();
	SeasonType getCurrentSeason();
	SeasonType getNextSeason();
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

