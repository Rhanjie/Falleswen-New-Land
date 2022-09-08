#include "SeasonsManager.h"
#include "../maps/Map.h"
#include "../debugInfrastructure/Debug.h"

SeasonsManager::SeasonsManager(Map* mapHandle, SeasonType startSeason, sf::Time timeToChange) {
	this->mapHandle = mapHandle;
	this->currentSeason = startSeason;
	this->timeToChange = timeToChange;

	clock = 0.0f;
}

void SeasonsManager::update() {
	Debug::Print("SeasonsManager::clock=%f\n", (float)clock);

	if (Debug::Begin("Seasons"))
	{
		{
			// NONE = 0, SPRING = 1, SUMMER = 2, AUTUMN = 3, WINTER = 4
			const char* season_names[5] =
			{
				"NONE", "SPRING","SUMMER","AUTUMN","WINTER"
			};

			int32_t season = (int32_t)currentSeason;
			season = Debug::ComboBox("Season", season_names, 5, season);
			currentSeason = (SeasonType)season;
		}
		Debug::End();
	}

	if (clock >= timeToChange.asSeconds()) {
		changeSeason();

		clock = 0.0f;
	}

    float transitionTime = (currentSeason == SeasonType::WINTER || currentSeason == SeasonType::SPRING)
            ? 1.5f : 0.7f;

	mapHandle->updateSeasons(currentSeason, (float) clock / transitionTime);
}

void SeasonsManager::changeSeason() {
	currentSeason = getNextSeason();
	mapHandle->ChangeSnowDistributionSeed(rand());
}

SeasonType SeasonsManager::getCurrentSeason() {
	return currentSeason;
}

SeasonType SeasonsManager::getNextSeason() {
	switch (currentSeason) {
		case SeasonType::SPRING:
			return SeasonType::SUMMER;
		case SeasonType::SUMMER:
			return SeasonType::AUTUMN;
		case SeasonType::AUTUMN:
			return SeasonType::WINTER;
		case SeasonType::WINTER:
		case SeasonType::NONE: //default value set before updating the new object
			return SeasonType::SPRING;
	}
}

std::string SeasonsManager::getCurrentSeasonName() {
	switch (currentSeason) {
		case SeasonType::SPRING:
			return "Spring";
		case SeasonType::SUMMER:
			return "Summer";
		case SeasonType::AUTUMN:
			return "Autumn";
		case SeasonType::WINTER:
			return "Winter";
		default:
			return "Unknown";
	}
}

float SeasonsManager::getCurrentTime() {
	return (clock * 1000.0) / (float)timeToChange.asMilliseconds();
}

void SeasonsManager::registerForLua() {
	sol::state* lua = ResourceManager::getInstance().getLuaHandle();

	lua->new_usertype<SeasonsManager>(
		"SeasonsManager", sol::constructors<>(),
		"currentSeason", sol::readonly_property(&SeasonsManager::getCurrentSeason),
		"nextSeason", sol::readonly_property(&SeasonsManager::getNextSeason),
		"currentSeasonName", sol::readonly_property(&SeasonsManager::getCurrentSeasonName),
		"currentTime", sol::readonly_property(&SeasonsManager::getCurrentTime)
	);
}
