#include "MapHouse.h"

MapHouse::MapHouse(const std::string &id, const ExTexture &texture, int posX, int posY,
                                         int tiledW, int tiledH, std::vector<MapTile *> &tilesUnder, PlayerData* owner, bool centerPos)
        : MapBuilding(id, texture, posX, posY, tiledW, tiledH, tilesUnder, owner, centerPos) {

    name = "House";
    desc = "A house for your five people.";
}


void MapHouse::update() {
    MapBuilding::update();

}

void MapHouse::updatePlayer() {
    owner->getCityHall()->addResource("wood", -5);
    owner->addMaxPeople(5);
}

void MapHouse::updateWork() {

}

