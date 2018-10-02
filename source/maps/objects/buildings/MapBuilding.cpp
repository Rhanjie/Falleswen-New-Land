#include "MapBuilding.h"

MapBuilding::MapBuilding(const std::string &id, const ExTexture &texture, int posX, int posY, int tiledW, int tiledH,
        std::vector<MapTile*> &tilesUnder, PlayerData* owner, bool centerPos)
        : MapPlant(id, texture, posX, posY, tiledW, tiledH, tilesUnder, true, centerPos) {

    this->owner = owner;
}

void MapBuilding::update() {
    MapPlant::update();
}

std::string MapBuilding::getName() {
    return name;
}

std::string MapBuilding::getDesc() {
    return desc;
}