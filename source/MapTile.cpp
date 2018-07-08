#include "MapTile.h"

MapTile::MapTile(std::string id, const sf::Texture &texture, int posX, int posY)
        : id(id), posX(posX), posY(posY) {
    this->sprite.setTexture(texture);
    this->sprite.setPosition(this->posX, this->posY);
}

std::string MapTile::getId() const {
    return this->id;
}

void MapTile::setId(std::string id) {
    this->id = id;
}

sf::Sprite &MapTile::getSprite() {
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
