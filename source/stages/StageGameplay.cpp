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
        sf::Vector2f mousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), camera.getView());

        if (tile != nullptr)
            tile->getSprite().setColor(normalColor);

        tile = map.getTile(mousePosition);

        if (tile != nullptr) {
            normalColor = tile->getSprite().getColor();

            tile->getSprite().setColor(sf::Color::Yellow);
        }

        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {

            auto tile   = map.getTile(mousePosition);
            auto object = map.getObject(mousePosition);

            map.setObject(tile, object, "city_hall", tile->getPosition());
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

