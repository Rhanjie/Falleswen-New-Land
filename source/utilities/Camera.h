#ifndef IZOGAME_CAMERA_H
#define IZOGAME_CAMERA_H

#include <SFML/Graphics.hpp>

class Camera {
public:
    void handleEvent(sf::Event &event);
    void handleInput();

    sf::View &getView();

private:
    sf::View view;

    float speed = 20;

};

#endif //IZOGAME_CAMERA_H
