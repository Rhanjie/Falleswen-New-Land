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

	static bool StopTime = 0;
	if (Debug::Begin("Seasons"))
	{
		{
			Debug::BeginLine();
			Debug::CheckBox("stop time", &StopTime);

			static bool DisableTransitions = 0;
			Debug::CheckBox("disable transitions", &DisableTransitions);

			if (Debug::Button("Set Default Settings"))
			{
				DisableTransitions = 0;
				StopTime = 0;
			}
			Debug::EndLine();
		}

		static float TimeToChange = 1.0f;
		Debug::BeginLine();
		Debug::ScrollBarH("timeToChange", &TimeToChange);
		Debug::Text("timeToChange = %f", timeToChange.asSeconds());
		timeToChange = sf::seconds(30.0f * TimeToChange);
		Debug::EndLine();

		{
			Debug::BeginLine();

			if (Debug::Button("Button 2"))
			{

			}
			if (Debug::Button("Button 3"))
			{

			}
			Debug::EndLine();
		}

		static int32_t A = 4, B = 55, C = 33, D = 234;
		Debug::BeginLine();
		Debug::I32(&A, "A");
		Debug::I32(&B, "B");
		Debug::I32(&C, "C");
		Debug::I32(&D, "D");
		Debug::EndLine();

		Debug::BeginLine();
		static std::string TextBuffer = "Hello, World!";
		Debug::InputField("ABC", TextBuffer);

		static std::string TextBuffer2 = "TextBuffer2";
		Debug::InputField("TextBuffer2", TextBuffer2);
		Debug::EndLine();

		static std::string TextBuffer3 = "TextBuffer3";
		Debug::InputField("DEF", TextBuffer3);

		Debug::End();
	}

	if (!StopTime)
	{
		clock += DeltaTime::getDt();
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
