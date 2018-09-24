#include "MapBuildingCityHall.h"

MapBuildingCityHall::MapBuildingCityHall(const std::string &id, const ExTexture &texture, int posX, int posY,
        int tiledW, int tiledH, std::vector<MapTile *> &tilesUnder, PlayerData* owner, bool centerPos)
        : MapBuilding(id, texture, posX, posY, tiledW, tiledH, tilesUnder, owner, centerPos) {

    this->updatePlayer();
}


void MapBuildingCityHall::update() {
    MapBuilding::update();

    if (clock.getElapsedTime().asSeconds() >= 1) {
        if(owner->getPeople() < owner->getMaxPeople()) {
            owner->addPeople(1);

            //TODO: Move information below to HUD
            Logger::debug("Amount of people: " + std::to_string(owner->getPeople()) + "/" + std::to_string(owner->getMaxPeople()));

            clock.restart();
        }
    }
}

void MapBuildingCityHall::updatePlayer() {
    owner->addMaxPeople(5);
}
