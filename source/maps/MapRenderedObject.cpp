#include "MapRenderedObject.h"

MapRenderedObject::MapRenderedObject(const std::string &id, const ExTexture &texture, int posX, int posY)
    : id(id), posX(posX), posY(posY) {

    if(texture.getType() == "multi")
        sprite = ResourceManager::getMultiSprite(id).getRandomSprite();

    else sprite.setTexture(texture);

    sprite.setPosition(posX, posY);
}

sf::Sprite &MapRenderedObject::getSprite() {
    return sprite;
}

/*void MapRenderedObject::setSprite(const sf::Texture &texture) {
    //sprite.setTexture(texture);
    //sprite = ResourceManager::getMultiSprite(id).getRandomSprite();
}*/

std::string MapRenderedObject::getId() const {
    return id;
}

void MapRenderedObject::setId(const std::string &id) {
    this->id = id;
}

sf::Vector2i MapRenderedObject::getPosition() const{
    return sf::Vector2i(posX, posY);
}

void MapRenderedObject::setPosition(sf::Vector2i pos) {
    posX = pos.x;
    posY = pos.y;
    getSprite().setPosition(posX, posY);
}

void MapRenderedObject::render(sf::RenderWindow &window) {
    window.draw(this->sprite);
}

void MapRenderedObject::setDefaultColor() {
    normalColor = sprite.getColor();
}

void MapRenderedObject::resetColor() {
    sprite.setColor(normalColor);
}
