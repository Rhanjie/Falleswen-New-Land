#ifndef IZOGAME_HUD_H
#define IZOGAME_HUD_H

#include <SFML/Graphics/RenderWindow.hpp>
#include "../../maps/Map.h"

class Hud {
public:
    void generateImage(Map& map);
    sf::Sprite& getImage();

    Hud() = default;

private:
    sf::Image image;
    sf::Texture texture;
    sf::Sprite sprite;


};

#endif //IZOGAME_HUD_H
