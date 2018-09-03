#include "MapPlant.h"
#include "../Map.h"

MapPlant::MapPlant(const std::string &id, const ExTexture &texture, int posX, int posY, int tiledW, int tiledH, std::vector<MapTile*> tilesUnder, bool buildBlock, bool centerPos)
    : MapRenderedObject(id, texture, posX, posY) {
    sizeW = texture.getWFrame();
    sizeH = texture.getHFrame();

    this->tilesUnder  = tilesUnder;
    this->buildBlock  = buildBlock;
    this->tiledWidth  = tiledW;
    this->tiledHeight = tiledH;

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

sf::Vector2i MapPlant::getTiledSize() {
    return sf::Vector2i(tiledWidth, tiledHeight);
}

bool MapPlant::getBuildBlock() {
    return buildBlock;
}

std::vector<MapTile*> MapPlant::getTilesUnder() {
    return tilesUnder;
}

//TODO: Improve this method
bool MapPlant::isHigherThanFirst(MapPlant *first, MapPlant *second) {
    return (((*(first->getTilesUnder().end() - 1))->getPosition().y <  ((*(second->getTilesUnder().end() - 1))->getPosition().y))
        || (((*(first->getTilesUnder().end() - 1))->getPosition().y == ((*(second->getTilesUnder().end() - 1))->getPosition().y))
                    && first->tiledWidth > second->tiledWidth && first->tiledHeight > second->tiledHeight));
}
