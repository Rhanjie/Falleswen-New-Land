#include "MapBuilding.h"

MapBuilding::MapBuilding(const std::string &id, const ExTexture &texture, int posX, int posY, std::vector<MapTile*> tilesUnder, bool centerPos)
        : MapPlant(id, texture, posX, posY, tilesUnder, centerPos) {


}
