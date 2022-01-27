#include "SeasonsManager.h"
#include "../maps/Map.h"

SeasonsManager::SeasonsManager(Map* mapHandle, SeasonType startSeason, sf::Time timeToChange) {
	this->mapHandle = mapHandle;
	this->currentSeason = startSeason;
	this->timeToChange = timeToChange;

	clock.restart();
}

void SeasonsManager::update() {
	if (clock.getElapsedTime().asSeconds() >= timeToChange.asSeconds()) {
		changeSeason();

		clock.restart();
	}

	for (int i = mapHandle->getFirstVisibleTileIndex(); i <= mapHandle->getLastVisibleTileIndex(); i++)
	{
		MapTile* tile = mapHandle->getTile(i);

		if (tile == nullptr || !mapHandle->isObjectVisible(tile->getPosition()))
			continue;

		tile->changeSeason(currentSeason);

		MapObject* object = tile->getObjectOnTile();

		if (object == nullptr)
			continue;

		object->changeSeason(currentSeason);
	}
}

void SeasonsManager::changeSeason() {
	currentSeason = getNextSeason();
}

SeasonType SeasonsManager::getCurrentSeason() {
	return currentSeason;
}

SeasonType SeasonsManager::getNextSeason() {
	switch (currentSeason) {
		case SPRING:
			return SUMMER;
		case SUMMER:
			return AUTUMN;
		case AUTUMN:
			return WINTER;
		case WINTER:
			return SPRING;
	}
}

std::string SeasonsManager::getCurrentSeasonName() {
	switch (currentSeason) {
		case SPRING:
			return "Spring";
		case SUMMER:
			return "Summer";
		case AUTUMN:
			return "Autumn";
		case WINTER:
			return "Winter";
	}
}

float SeasonsManager::getCurrentTime() {
	return (float)clock.getElapsedTime().asMilliseconds() / (float)timeToChange.asMilliseconds();
}
