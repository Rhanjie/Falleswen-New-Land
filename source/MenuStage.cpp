#include "MenuStage.h"

MenuStage::MenuStage(sf::RenderWindow *window): Stage(window) {
    Logger::debug("Stage changed to menu!");
}

void MenuStage::pollEvent(GameManager &gameManager) {
    while (window->pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window->close();
        }
    }
}

void MenuStage::serve(GameManager &gameManager) {
    //TODO: Add menu
    gameManager.setStage(new GameplayStage(window));

    /*window->clear(sf::Color(0, 150, 255));
    window->display();*/
}