#include "GameplayStage.h"

GameplayStage::GameplayStage(sf::RenderWindow *window) : Stage(window) {
    view.setSize(window->getSize().x, window->getSize().y);

    Logger::debug("Stage changed to gameplay!");
}

void GameplayStage::pollEvent(GameManager &gameManager) {
    while (window->pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window->close();
        }

        //TODO: Move this code into Map's method when building will be implemented
        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), view);

            MapTile* tile = map.getTile(mousePosition);

            if (tile != nullptr)
                map.setTile(tile, "terrain_grass_forest");
        }

        //TODO: Temporary. Delete this code when Camera will be ready
        if (event.type == sf::Event::MouseWheelMoved) {
            if (event.mouseWheel.delta == 1)
                view.zoom(0.9);
            if (event.mouseWheel.delta == -1)
                view.zoom(1.1);
        }
    }
}

void GameplayStage::serve(GameManager &gameManager) {
    map.update(view);

    window->clear(sf::Color(0, 150, 255));

    window->setView(view);
    map.render(*window);

    window->setView(window->getDefaultView());

    window->display();
}

