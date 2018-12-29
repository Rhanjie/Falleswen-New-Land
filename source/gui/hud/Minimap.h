#ifndef IZOGAME_MINIMAP_H
#define IZOGAME_MINIMAP_H

#include <SFML/Graphics.hpp>
#include "../../utilities/Extensions.h"
#include "../../maps/Map.h"

class Minimap {
public:
    void generateImage(Map& map, sf::Vector2u windowSize);
    void setPixel(unsigned int x, unsigned int y, sf::Color color);
    void clearPixel(unsigned int x, unsigned int y, const std::string& id);
    void setAlpha(unsigned int alpha);

    void scale(float scale);
    void moveMinimap(unsigned int x, unsigned int y);

    void setWindowSize(sf::Vector2u windowSize);
    void setMinimapSize(sf::Vector2u minimapSize);

    sf::Sprite& getImage();
    sf::Sprite getConstImage() const;

private:
    sf::Image image;
    sf::Texture texture;
    sf::Sprite sprite;

    sf::Vector2u windowSize;
    sf::Vector2u minimapSize;
    sf::Uint8 alpha = 200;

    void update();
};

#endif //IZOGAME_MINIMAP_H
