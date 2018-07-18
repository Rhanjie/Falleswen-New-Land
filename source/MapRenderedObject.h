#ifndef IZOGAME_MAPRENDEREDOBJECT_H
#define IZOGAME_MAPRENDEREDOBJECT_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include "utilities/ExTexture.h"
#include "utilities/ManySprites.h"
#include "utilities/ResourceManager.h"

class MapRenderedObject {
protected:
    std::string id = "";
    int posX = 0, posY = 0;
    sf::Sprite sprite;

public:
    MapRenderedObject(const std::string &id, const ExTexture &texture, int posX, int posY);

    sf::Sprite &getSprite();
    //void setSprite(const sf::Texture &texture);

    std::string getId() const;
    void setId(const std::string &id);

    sf::Vector2i getPosition();
    void setPosition(sf::Vector2i pos);

    virtual void update(){};
    void render(sf::RenderWindow &window);
};

#endif //IZOGAME_MAPRENDEREDOBJECT_H
