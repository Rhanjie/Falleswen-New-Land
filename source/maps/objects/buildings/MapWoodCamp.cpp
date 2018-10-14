#include "MapWoodCamp.h"

MapWoodCamp::MapWoodCamp(const std::string &id, const ExTexture &texture, int posX, int posY,
                         int tiledW, int tiledH, std::vector<MapTile *> &tilesUnder, PlayerData* owner, bool centerPos)
        : MapBuilding(id, texture, posX, posY, tiledW, tiledH, tilesUnder, owner, centerPos) {

    furtherDesc = "\n\nCollected woods: " + std::to_string(woodAmount) + "/10";
}


void MapWoodCamp::update() {
    MapBuilding::update();
}

void MapWoodCamp::updatePlayer() {
    owner->getCityHall()->addResource("wood", -5);
}

void MapWoodCamp::updateWork() {
    furtherDesc = "\n\nCollected woods: " + std::to_string(woodAmount) + "/10";

    if (timeToReceive.getElapsedTime().asSeconds() >= randInt(1, 3)) {
        woodAmount += 1;

        timeToReceive.restart();
    }

    if (woodAmount >= 10) {
        owner->getCityHall()->addResource("wood", woodAmount);

        woodAmount = 0;
    }
}
