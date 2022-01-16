#include "SeasonsManager.h"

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
}

void SeasonsManager::changeSeason() {
	currentSeason = getNextSeason();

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
