#include "MapWoodCamp.h"

MapWoodCamp::MapWoodCamp(const std::string &id, const ExTexture &texture, int posX, int posY,
                         int tiledW, int tiledH, std::vector<MapTile *> &tilesUnder, PlayerData* owner, bool centerPos)
        : MapBuilding(id, texture, posX, posY, tiledW, tiledH, tilesUnder, owner, centerPos) {
}


void MapWoodCamp::update() {
    MapBuilding::update();
}

void MapWoodCamp::updatePlayer() {
    owner->getCityHall()->addResource("wood", -5);
}

void MapWoodCamp::updateWork() {
    if (timeToReceive.getElapsedTime().asSeconds() >= randInt(1, 3)) {
        Logger::debug("+1 wood! (" + std::to_string(woodAmount) + ")");

        woodAmount += 1;
        timeToReceive.restart();
    }

    if (woodAmount >= 10) {
        Logger::debug("Wood sent to the stockpile");
        owner->getCityHall()->addResource("wood", woodAmount);

        woodAmount = 0;
    }
}
