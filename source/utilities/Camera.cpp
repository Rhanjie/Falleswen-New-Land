#include "Camera.h"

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
        view.move(0, -speed);

    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        view.move(0, speed);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        view.move(speed, 0);

    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        view.move(-speed, 0);
}

sf::View &Camera::getView() {
    return view;
}
