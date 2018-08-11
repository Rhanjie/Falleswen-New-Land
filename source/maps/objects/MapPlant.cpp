#include "MapPlant.h"
#include "../Map.h"

MapPlant::MapPlant(const std::string &id, const ExTexture &texture, int posX, int posY, MapTile* tileUnder, bool buildBlock, bool centerPos)
    : MapRenderedObject(id, texture, posX, posY) {
    sizeW = texture.getWFrame();
    sizeH = texture.getHFrame();

    this->tileUnder = tileUnder;
    this->buildBlock = buildBlock;

    this->tileUnder->setObjectOnTile(this);

    setCenteredPosition(posX, posY, centerPos);
}

void MapPlant::setCenteredPosition(int x, int y, bool centered) {
    int newX = x - sizeW / 2;
    int newY = y - sizeH;

    //if (centered) newY += sizeH / 2 - tileUnder->getHeight();
    newY += tileUnder->getHeight();

    setPosition(sf::Vector2i(newX, newY));
}

void MapPlant::update() {
    MapRenderedObject::update();
}

bool MapPlant::getBuildBlock() {
    return buildBlock;
}

MapTile* MapPlant::getTileUnder() {
    return tileUnder;
}

bool MapPlant::isHigherThanFirst(MapPlant *first, MapPlant *second) {
    return (first->getTileUnder()->getPosition().y < second->getTileUnder()->getPosition().y);
}
