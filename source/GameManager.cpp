#include "GameManager.h"

#include "stages/StageMenu.h"
#include "stages/StageGameplay.h"

GameManager::GameManager(unsigned int w, unsigned int h, const std::string& title) {
    Logger::setDebugMode(true);

    window.create(sf::VideoMode(w, h), title, sf::Style::Close);
    stage = new StageMenu(&window);

    //TODO: Temporary. Add const-step loop
    window.setFramerateLimit(60);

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

Stage* GameManager::getStage() {
    return stage;
}
