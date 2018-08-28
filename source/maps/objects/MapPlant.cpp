#include "MapPlant.h"
#include "../Map.h"

MapPlant::MapPlant(const std::string &id, const ExTexture &texture, int posX, int posY, std::vector<MapTile*> tilesUnder, bool buildBlock, bool centerPos)
    : MapRenderedObject(id, texture, posX, posY) {
    sizeW = texture.getWFrame();
    sizeH = texture.getHFrame();

    this->tilesUnder = tilesUnder;
    this->buildBlock = buildBlock;

    for(auto tile : this->tilesUnder)
        tile->setObjectOnTile(this);

    setCenteredPosition(posX, posY, centerPos);
}

void MapPlant::setCenteredPosition(int x, int y, bool centered) {
    int newX = x - sizeW / 2;
    int newY = y - sizeH;

    //if (centered) newY += sizeH / 2 - tileUnder->getHeight();

    //TODO: Choice the smallest height
    /*for(auto tile : this->tilesUnder)
        tile->setObjectOnTile(this);*/
    newY += tilesUnder[0]->getHeight();

    setPosition(sf::Vector2i(newX, newY));
}

void MapPlant::update() {
    MapRenderedObject::update();
}

bool MapPlant::getBuildBlock() {
    return buildBlock;
}

std::vector<MapTile*> MapPlant::getTilesUnder() {
    return tilesUnder;
}

bool MapPlant::isHigherThanFirst(MapPlant *first, MapPlant *second) {
    bool isHigher = false;

    for(auto &firstTile : first->getTilesUnder()) {
        for(auto &secondTile : second->getTilesUnder()) {
            isHigher = (firstTile->getPosition().y < secondTile->getPosition().y);
        }
    }

    return isHigher;

    //return (first->getTileUnder()->getPosition().y < second->getTileUnder()->getPosition().y);
}
