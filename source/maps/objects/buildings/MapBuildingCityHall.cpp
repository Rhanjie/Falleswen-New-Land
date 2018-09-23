#include "MapBuildingCityHall.h"

MapBuildingCityHall::MapBuildingCityHall(const std::string &id, const ExTexture &texture, int posX, int posY,
        int tiledW, int tiledH, std::vector<MapTile *> &tilesUnder, PlayerData* owner, bool centerPos)
        : MapBuilding(id, texture, posX, posY, tiledW, tiledH, tilesUnder, owner, centerPos) {

    this->updatePlayer();
}


void MapBuildingCityHall::update() {
    MapPlant::update();

    if (clock.getElapsedTime() == sf::seconds(5)) {
        if(owner->getPeople() < owner->getMaxPeople()) {
            owner->addMaxPeople(1);
        }
    }
}

void MapBuildingCityHall::updatePlayer() {
    owner->addMaxPeople(5);
}
