#include "MapBuilding.h"

MapBuilding::MapBuilding(const std::string &id, const ExTexture &texture, int posX, int posY,
        std::vector<MapTile*> &tilesUnder, PlayerData* owner)
        : MapPlant(id, texture, posX, posY, tilesUnder) {
    this->loadLuaValues(texture);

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

void MapBuilding::loadLuaValues(const ExTexture &texture) {
    //MapPlant::loadLuaValues(texture);
}
