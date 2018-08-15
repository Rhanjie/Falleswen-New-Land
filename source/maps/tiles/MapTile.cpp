#include "MapTile.h"
#include "../objects/MapPlant.h"
#include "../Map.h"

MapTile::MapTile(const std::string &id, const ExTexture &texture, int posX, int posY,
                 int colorBase[3], int colorVar[3], bool buildBlock, int height)
        : MapRenderedObject(id, texture, posX, posY) {
    sf::Color col(colorBase[0], colorBase[1], colorBase[2]);

    if (colorVar[0]) col.r += (rand()%colorVar[0]/2) - colorVar[0]/2;
    if (colorVar[1]) col.g += (rand()%colorVar[1]/2) - colorVar[1]/2;
    if (colorVar[2]) col.b += (rand()%colorVar[2]/2) - colorVar[2]/2;

    this->buildBlock = buildBlock;
    //this->object = Map::nullObject;

    getSprite().setColor(col);
    setHeight(height);
}

void MapTile::update() {
    MapRenderedObject::update();
}

bool MapTile::getBuildBlock() {
    return buildBlock;
}

int MapTile::getHeight() {
    return height;
}

void MapTile::setHeight(int height) {
    this->height = height;
}

void MapTile::setObjectOnTile(MapPlant* object) {
    this->object = object;
}

MapPlant* MapTile::getObjectOnTile() {
    return object;
}
