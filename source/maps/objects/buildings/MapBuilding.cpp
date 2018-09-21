#include "MapBuilding.h"

MapBuilding::MapBuilding(const std::string &id, const ExTexture &texture, int posX, int posY, int tiledW, int tiledH, std::vector<MapTile*> tilesUnder, bool centerPos)
        : MapPlant(id, texture, posX, posY, tiledW, tiledH, tilesUnder, centerPos) {

    std::cout << "TETWEREREWR'n";
}
