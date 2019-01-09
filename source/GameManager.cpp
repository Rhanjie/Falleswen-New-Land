#include "GameManager.h"

#include "stages/StageMenu.h"
#include "stages/StageGameplay.h"

GameManager::GameManager(unsigned int w, unsigned int h, const std::string& title) {
    Logger::setDebugMode(true);

    ResourceManager::getInstance().loadAll();

    settings.antialiasingLevel = 8;

    window.create(sf::VideoMode(w, h), title, sf::Style::Default, settings);
	//stage = new StageMenu(&window);

	menu = new StageMenu(&window);
	gameplay = new StageGameplay(&window, "SMALL", "ISLANDS", "LITTLE");

	stage = nullptr;
	setStage(gameplay);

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
	if (stage)
	    stage->exit();

    stage = newStage;
	stage->start();
}

Stage* GameManager::getStage() {
    return stage;
}

void GameManager::switchToMenu(void) {
	setStage(menu);
}

void GameManager::switchToGameplay(std::string mapSize, std::string terrainType,
	std::string numofResources) {
	setStage(gameplay);
}