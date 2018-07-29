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

        //TODO: Move this code into Map's method when building will be implemented
        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), camera.getView());

            /*auto tile = dynamic_cast<MapTileAnimated*>(map.getTile(mousePosition));

            if (tile != nullptr) {
                for (auto it : tile->getAnimation().data)
                    Logger::debug(it.first + " -> " + std::to_string(it.second.col));

            } else Logger::debug("Object is not animated!");*/

            auto object = map.getObjectIterator(mousePosition);
            map.setObject(object, "city_hall");
        }

        camera.handleEvent(event);
    }
}

void StageGameplay::serve(GameManager &gameManager) {
    camera.handleInput();
    map.update(camera.getView());

    window->clear(sf::Color(0, 150, 255));

    window->setView(camera.getView());
    map.render(*window);

    window->setView(window->getDefaultView());

    window->display();
}

