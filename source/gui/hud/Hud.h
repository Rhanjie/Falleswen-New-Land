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

    void setScale(float scale);
    void moveMinimap(int x, int y);

    void setWindowSize(sf::Vector2u windowSize);
    void setMinimapSize(sf::Vector2u minimapSize);

    sf::Sprite& getImage();

private:
    sf::Image image;
    sf::Texture texture;
    sf::Sprite sprite;

    sf::Vector2u windowSize;
    sf::Vector2u minimapSize;
    sf::Uint8 alpha = 200;

    void update();
};

#endif //IZOGAME_HUD_H
