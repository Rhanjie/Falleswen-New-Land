#include "Camera.h"
#include <cmath>

void Camera::handleEvent(sf::Event &event) {
    event.type;
    if (event.type == sf::Event::MouseWheelMoved) {
        if (event.mouseWheel.delta == 1)
            view.zoom(0.9);
        if (event.mouseWheel.delta == -1)
            view.zoom(1.1);
    }
}

void Camera::handleInput() {
    //TODO: Add deltaTime support and some Speed variable
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        view.move(0, -speed * DeltaTime::getDt());

    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        view.move(0, speed * DeltaTime::getDt());

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        view.move(speed * DeltaTime::getDt(), 0);

    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        view.move(-speed * DeltaTime::getDt(), 0);
}

sf::View &Camera::getView() {
    return view;
}

sf::Vector2i Camera::getIsoPosition(sf::Vector2i mapPosition) {
    return sf::Vector2i(
            (mapPosition.x - mapPosition.y) * Map::TILE_WIDTH  / 2,
            (mapPosition.x + mapPosition.y) * Map::TILE_HEIGHT / 2
    );
}

sf::Vector2i Camera::getMapPosition(sf::Vector2f isoPosition) {
    return sf::Vector2i(
            (int)((isoPosition.x / (Map::TILE_WIDTH  / 2) + (isoPosition.y / (Map::TILE_HEIGHT / 2)) + 1) / 2),
            (int)((isoPosition.y / (Map::TILE_HEIGHT / 2) - (isoPosition.x / (Map::TILE_WIDTH  / 2)) + 1) / 2)
    );
}