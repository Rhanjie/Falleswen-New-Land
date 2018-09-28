#include "MapWoodCamp.h"

MapWoodCamp::MapWoodCamp(const std::string &id, const ExTexture &texture, int posX, int posY,
                         int tiledW, int tiledH, std::vector<MapTile *> &tilesUnder, PlayerData* owner, bool centerPos)
        : MapBuilding(id, texture, posX, posY, tiledW, tiledH, tilesUnder, owner, centerPos) {

    this->updatePlayer();
}


void MapWoodCamp::update() {
    MapBuilding::update();

    if (timeToReceive.getElapsedTime().asSeconds() >= randInt(1, 3)) {
        wood += 1;

        Logger::debug("+1 wood (" + std::to_string(wood) + ")");

        timeToReceive.restart();
    }

    if (timeToSend.getElapsedTime().asSeconds() >= 10) {
        //if(owner->getCityHall()->magazineIsNotFull()) {
            //owner->getCityHall->addWood(wood);
            wood = 0;

            Logger::debug("Wood sent to the stockpile");
            timeToSend.restart();
        }
    //}
}

void MapWoodCamp::updatePlayer() {
    //owner->getCityHall()->setWood(-5);
}
