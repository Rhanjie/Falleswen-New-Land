#include "GameManager.h"

#include "MenuStage.h"
#include "GameplayStage.h"

GameManager::GameManager(unsigned int w, unsigned int h, const std::string& title) {
    Logger::setDebugMode(true);

    window.create(sf::VideoMode(w, h), title);
    stage = new MenuStage(&window);

    Logger::info("Window was created!");
}

void GameManager::runGame() {
    while(window.isOpen()) {
        stage->pollEvent(*this);
        stage->serve(*this);
    }
};

void GameManager::setStage(Stage* newStage) {
    stage = newStage;
}
