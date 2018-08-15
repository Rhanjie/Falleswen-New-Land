#include "MapBuilding.h"

MapBuilding::MapBuilding(const std::string &id, const ExTexture &texture, int posX, int posY, MapTile* tileUnder, bool centerPos)
        : MapPlant(id, texture, posX, posY, tileUnder, centerPos) {


}
