#include "MapPlant.h"
#include "Map.h"

MapPlant::MapPlant(const std::string &id, const sf::Texture &texture, int posX, int posY)
    : MapRenderedObject(id, texture, posX, posY) {
    sizeW = texture.getSize().x;
    sizeH = texture.getSize().y;
    setCenteredPosition(posX, posY);
}

void MapPlant::setCenteredPosition(int x, int y) {
    int newX = x - sizeW / 2;
    int newY = y - sizeH;
    if (sizeH < Map::TILE_HEIGHT) newY += sizeH / 2;
    else newY += 3;
    setPosition(sf::Vector2i(newX, newY));
}
