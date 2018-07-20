#include "MapPlant.h"
#include "Map.h"

MapPlant::MapPlant(const std::string &id, const ExTexture &texture, int posX, int posY, bool centerPos)
    : MapRenderedObject(id, texture, posX, posY) {
    sizeW = texture.getSize().x;
    sizeH = texture.getSize().y;
    setCenteredPosition(posX, posY, centerPos);
}

void MapPlant::setCenteredPosition(int x, int y, bool centered) {
    int newX = x - sizeW / 2;
    int newY = y - sizeH;

    if (centered) newY += sizeH / 2 - 3;
    else newY += 3;

    setPosition(sf::Vector2i(newX, newY));
}

void MapPlant::update() {
    MapRenderedObject::update();

    //...
}
