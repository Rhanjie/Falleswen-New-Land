#ifndef IZOGAME_MAPRENDEREDOBJECT_H
#define IZOGAME_MAPRENDEREDOBJECT_H

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include "../utilities/graphics/ExTexture.h"
#include "../utilities/graphics/ManySprites.h"
#include "../utilities/graphics/ResourceManager.h"

class MapRenderedObject {
public:
    MapRenderedObject(const std::string &id, const ExTexture &texture, int posX, int posY);

    sf::Sprite &getSprite();
    //void setSprite(const sf::Texture &texture);

    std::string getId() const;
    void setId(const std::string &id);

    sf::Vector2i getPosition() const;
    void setPosition(sf::Vector2i pos);

    virtual void update(){};
    void render(sf::RenderWindow &window);

    void setDefaultColor();
    void resetColor();

protected:
    std::string id = "";
    int posX = 0, posY = 0;

    sf::Sprite sprite;
    sf::Color normalColor = sf::Color::White;

    virtual void loadLuaValues(const ExTexture &texture);
};

#endif //IZOGAME_MAPRENDEREDOBJECT_H
