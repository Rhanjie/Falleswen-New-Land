#include "StageGameplay.h"

StageGameplay::StageGameplay(sf::RenderWindow *window)
    : Stage(window)
    , player(sf::Color::Blue, 100) {
    camera.getView().setSize(window->getSize().x, window->getSize().y);

    Logger::debug("Stage changed to gameplay!");

    hud.init(map, window->getSize());
}

void StageGameplay::pollEvent(GameManager &gameManager) {
    DeltaTime::get().update();

    while (window->pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window->close();
        }

        windowMousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), window->getDefaultView());
        if (hud.getMinimap().getImage().getGlobalBounds().contains(windowMousePosition)) {
            if (event.type == sf::Event::MouseWheelMoved) {
                if (event.mouseWheel.delta == 1)
                    hud.getMinimap().scale(0.9);
                if (event.mouseWheel.delta == -1)
                    hud.getMinimap().scale(1.1);
            }
        }

        else camera.handleEvent(event);

        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            if (hud.interact(map, windowMousePosition) == false)
                map.interact(hud, player);
        }

        else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Right) {
            map.getInteraction().setChosenObject("");
        }
    }
}

void StageGameplay::serve(GameManager &gameManager) {
    camera.handleInput();

    mousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), camera.getView());

    sf::Vector2i centerTilePosition = Camera::getMapPosition(sf::Vector2f(camera.getView().getCenter()));
    hud.getMinimap().moveMinimap(centerTilePosition.x, centerTilePosition.y);

    hud.update(map, windowMousePosition);
    map.update(mousePosition, camera.getView());


    window->clear(sf::Color(0, 150, 255));

    window->setView(camera.getView());
    map.render(*window);

    window->setView(window->getDefaultView());

    window->draw(hud);
    window->display();
}

