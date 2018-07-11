#include "MapRenderedObject.h"

MapRenderedObject::MapRenderedObject(const std::string &id, const sf::Texture &texture, int posX, int posY)
    : id(id), posX(posX), posY(posY) {
    setSprite(texture);
    getSprite().setPosition(posX, posY);
}

sf::Sprite &MapRenderedObject::getSprite() {
    return sprite;
}

void MapRenderedObject::setSprite(const sf::Texture &texture) {
    sprite.setTexture(texture);
}

std::string MapRenderedObject::getId() const {
    return id;
}

void MapRenderedObject::setId(const std::string &id) {
    this->id = id;
}

sf::Vector2i MapRenderedObject::getPosition() {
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
