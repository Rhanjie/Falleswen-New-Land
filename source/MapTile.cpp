#include "MapTile.h"

MapTile::MapTile(int id, const sf::Texture &texture, int posX, int posY)
        : id(id), posX(posX), posY(posY) {
    this->sprite.setTexture(texture);
    this->sprite.setPosition(this->posX, this->posY);
}

int MapTile::getId() const {
    return this->id;
}

void MapTile::setId(int id) {
    this->id = id;
}

const sf::Sprite &MapTile::getSprite() const {
    return this->sprite;
}

void MapTile::setSprite(const sf::Texture &texture) {
    this->sprite.setTexture(texture);
}

void MapTile::setPosition(int x, int y) {
    this->posX = x;
    this->posY = y;
}

void MapTile::render(sf::RenderWindow &window) {
    window.draw(this->sprite);
}
