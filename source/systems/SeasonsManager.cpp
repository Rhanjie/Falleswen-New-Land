#include "SeasonsManager.h"

SeasonsManager::SeasonsManager(Map* mapHandle, Season startSeason, sf::Time timeToChange) {
	this->mapHandle = mapHandle;
	this->currentSeason = startSeason;
	this->timeToChange = timeToChange;

	clock.restart();
}

void SeasonsManager::update() {
	if (clock.getElapsedTime() >= timeToChange) {
		changeSeason();

		clock.restart();
	}
}

void SeasonsManager::changeSeason() {
	currentSeason = getNextSeason();

	//TODO: Change textures for all visible tiles and objects;
}

SeasonsManager::Season SeasonsManager::getCurrentSeason() {
	return currentSeason;
}

SeasonsManager::Season SeasonsManager::getNextSeason() {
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
