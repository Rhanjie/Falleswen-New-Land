#ifndef IZOGAME_HUD_H
#define IZOGAME_HUD_H

#include <SFML/Graphics/RenderWindow.hpp>
#include "../../maps/Map.h"
#include "../../utilities/Extensions.h"

class Hud {
public:
    void generateImage(Map& map, sf::Vector2u windowSize);
    void setPixel(unsigned int x, unsigned int y, sf::Color color);
    void setAlpha(unsigned int alpha);

    sf::Sprite& getImage();

private:
    sf::Image image;
    sf::Texture texture;
    sf::Sprite sprite;

    sf::Uint8 alpha = 200;
};

#endif //IZOGAME_HUD_H
