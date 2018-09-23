#include "MapBuildingCityHall.h"

MapBuildingCityHall::MapBuildingCityHall(const std::string &id, const ExTexture &texture, int posX, int posY,
                                         int tiledW, int tiledH, std::vector<MapTile *> &tilesUnder, bool centerPos)
        : MapBuilding(id, texture, posX, posY, tiledW, tiledH, tilesUnder, centerPos) {

    Logger::debug("City hall is created");
}


void MapBuildingCityHall::update() {
    MapPlant::update();


}
