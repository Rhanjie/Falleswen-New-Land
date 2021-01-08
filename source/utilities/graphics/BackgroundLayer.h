#ifndef FALLESWEN_BACKGROUNDLAYER_H
#define FALLESWEN_BACKGROUNDLAYER_H

#include <SFML/Graphics.hpp>
#include "../Logger.h"
#include "ResourceManager.h"

class BackgroundLayer : public sf::Drawable{
public:
    BackgroundLayer(std::string textureId, sf::Vector2f offset, sf::Vector2f scrollingSpeed);

    void setSize(sf::Vector2f viewSize);
    void setPosition(sf::Vector2f viewSize);
    void updatePosition(sf::Vector2f viewSize, sf::Vector2f mousePosition);

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

private:
    //sf::Sprite sprite;
    sf::Texture texture;
    sf::RectangleShape shape;

    sf::Vector2f offset;
    sf::Vector2f scrollingSpeed;

    sf::Vector2f currentScroll;
};


#endif //FALLESWEN_BACKGROUNDLAYER_H
