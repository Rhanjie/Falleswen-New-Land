#include "MapTile.h"
#include "utilities/Logger.h"

MapTile::MapTile(const std::string &id, const sf::Texture &texture, int posX, int posY, int colorBase[3],
                 int colorVar[3])
        : id(id), posX(posX), posY(posY) {
    this->sprite.setTexture(texture);
    this->sprite.setPosition(this->posX, this->posY);

    sf::Color col(colorBase[0], colorBase[1], colorBase[2]);
    col.r += (rand()%colorVar[0]/2) - colorVar[0]/2;
    col.g += (rand()%colorVar[1]/2) - colorVar[1]/2;
    col.b += (rand()%colorVar[2]/2) - colorVar[2]/2;
    this->sprite.setColor(col);
}

std::string MapTile::getId() const {
    return this->id;
}

void MapTile::setId(const std::string &id) {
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
