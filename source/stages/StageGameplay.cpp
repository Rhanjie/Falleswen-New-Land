#include "StageGameplay.h"

StageGameplay::StageGameplay(sf::RenderWindow *window) : Stage(window) {
    camera.getView().setSize(window->getSize().x, window->getSize().y);

    //TODO: Add loader fonts in the ResourceManager class
    font.loadFromFile("assets/fonts/Romanica.ttf");
    label.setFont(font);
    label.setCharacterSize(20);
    label.setPosition(5, 0);
    label.setColor(sf::Color::Black);

    Logger::debug("Stage changed to gameplay!");

    hud.generateImage(map, window->getSize());
}

void StageGameplay::pollEvent(GameManager &gameManager) {
    DeltaTime::get().update();

    //TODO: Move code below to HUD class
    label.setString("FPS: " + std::to_string(DeltaTime::getFps())
                + "\nDT: " + std::to_string(DeltaTime::getDt()));

    while (window->pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window->close();
        }

        windowMousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), window->getDefaultView());
        if (hud.getImage().getGlobalBounds().contains(windowMousePosition)) {
            if (event.type == sf::Event::MouseWheelMoved) {
                if (event.mouseWheel.delta == 1)
                    hud.scale(0.9);
                if (event.mouseWheel.delta == -1)
                    hud.scale(1.1);
            }
        }

        else camera.handleEvent(event);

        //TODO: Need HUD and panel with buidings
        map.getInteraction().setChosenObject("big_house");

        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            map.interact(hud);
        }
    }
}

void StageGameplay::serve(GameManager &gameManager) {
    camera.handleInput();

    mousePosition = window->mapPixelToCoords(sf::Mouse::getPosition(*window), camera.getView());

    sf::Vector2i centerTilePosition = Camera::getMapPosition(sf::Vector2f(camera.getView().getCenter()));
    hud.moveMinimap(centerTilePosition.x, centerTilePosition.y);

    map.update(mousePosition, camera.getView());


    window->clear(sf::Color(0, 150, 255));

    window->setView(camera.getView());
    map.render(*window);

    window->setView(window->getDefaultView());
    window->draw(label);

    window->draw(hud.getImage());
    window->display();
}

