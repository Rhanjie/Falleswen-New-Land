#include "GameManager.h"

#include "stages/StageMenu.h"
#include "stages/StageGameplay.h"

GameManager::GameManager(unsigned int w, unsigned int h, const std::string& title) :
	menu(&window), gameplay(&window), editor(&window) {
#ifdef _DEBUG
    Logger::setDebugMode(true);
#endif

    ResourceManager::getInstance().loadAll();

    settings.antialiasingLevel = 8;
    window.create(sf::VideoMode(w, h), title, sf::Style::Default, settings);
    //window.setFramerateLimit(120);

#ifdef _DEBUG
	{
#if 0
		GameplayOptions options = {};
		options.mapSize = Map::SMALL;
		options.terrainType = Map::LAKES;
		options.resourcesNum = Map::LITTLE;

		this->switchToGameplay(options);
#else
		this->switchToEditor();
#endif
	}
#else
	this->switchToMenu();
#endif
    Logger::info("Window was created!");
}

void GameManager::runGame() {
    while(window.isOpen()) {
		if (stage) {
			stage->pollEvent(*this);
			stage->serve(*this);
		}
    }
};

void GameManager::setStage(Stage* newStage) {
	// TODO(Arc) IMPORTANT??? The actual state change should propably be defered
	// to the end of the frame. It can cause issues with the function call order otherwise.
	if (stage)
	    stage->exit();

    stage = newStage;
	stage->start();
}

Stage* GameManager::getStage() {
    return stage;
}

void GameManager::switchToMenu() {
	this->setStage(&menu);
}

void GameManager::switchToGameplay(GameplayOptions &options, const CustomScenario* scenario_to_copy) {
    gameplay.setMapSettings(options);
	gameplay.ScenarioToCopy = scenario_to_copy;
	this->setStage(&gameplay);
}

void GameManager::switchToGameplayFromEditor(const CustomScenario* scenario_to_copy) {
	GameplayOptions options;
	options.mapSize = Map::SMALL;
	options.terrainType = Map::CONTINENTS;
	options.resourcesNum = Map::NORMAL;
	switchToGameplay(options, scenario_to_copy);
}

void GameManager::switchToEditor()
{
	this->setStage(&editor);
}