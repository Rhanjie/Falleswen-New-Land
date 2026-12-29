#include "GameManager.h"

#include "stages/StageMenu.h"
#include "stages/StageGameplay.h"
#include "utilities/Logger.h"
#include "utilities/graphics/ResourceManager.h"

GameManager::GameManager(unsigned int w, unsigned int h, const std::string& title) :
	menu(&window), gameplay(&window) {
    Logger::setDebugMode(true);

    ResourceManager::getInstance().loadAll();

    settings.antialiasingLevel = 4;
    window.create(sf::VideoMode(w, h), title, sf::Style::Default, settings);
    //window.setFramerateLimit(120);

	//this->switchToMenu();
    auto temporary = GameplayOptions();
    this->switchToGameplay(temporary);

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

void GameManager::switchToMenu() {
	this->setStage(&menu);
}

void GameManager::switchToGameplay(GameplayOptions &options) {
    //gameplay.setMapSettings(options);

	this->setStage(&gameplay);
}