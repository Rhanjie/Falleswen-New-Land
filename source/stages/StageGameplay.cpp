#include "StageGameplay.h"

StageGameplay::StageGameplay(sf::RenderWindow *window) : Stage(window) {
    camera.getView().setSize(window->getSize().x, window->getSize().y);

    Logger::debug("Stage changed to gameplay!");
}

void StageGameplay::pollEvent(GameManager &gameManager) {
    while (window->pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window->close();
        }

        mousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), camera.getView());

        //TODO: Need HUD and panel with buidings
        map.getInteraction().setChosenObject("city_hall");

        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            map.getInteraction().buildObject(mousePosition); //terrain_water
        }

        camera.handleEvent(event);
    }
}

void StageGameplay::serve(GameManager &gameManager) {
    camera.handleInput();
    map.update(mousePosition, camera.getView());

    window->clear(sf::Color(0, 150, 255));

    window->setView(camera.getView());
    map.render(*window);

    window->setView(window->getDefaultView());
    window->display();
}

