#ifndef FALLESWEN_CAMERA_H
#define FALLESWEN_CAMERA_H

#include <SFML/Graphics.hpp>
#include "DeltaTime.h"
#include "../maps/Map.h"

class Camera {
public:
    void init(sf::Vector2f size, sf::Vector2f center);
    void updateSize(sf::Vector2f size);

    void handleEvent(sf::Event &event);
    void handleInput(sf::Vector2f mousePosition);

    sf::View &getView();

    static sf::Vector2f getIsoPosition(sf::Vector2i xy);
    static sf::Vector2i getMapPosition(sf::Vector2f xy);

    sf::Vector2f getPosition();
    sf::Vector2f getCenter();
    float getZoom();

private:
    sf::View view;

    float speed = 800;
    float currentZoom = 1.0f;

    sf::Vector2f defaultSize;
};

#endif //FALLESWEN_CAMERA_H
