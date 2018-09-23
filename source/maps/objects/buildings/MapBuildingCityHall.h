#ifndef IZOGAME_MAPBUILDINGCITYHALL_H
#define IZOGAME_MAPBUILDINGCITYHALL_H

#include "MapBuilding.h"

class MapBuildingCityHall: public MapBuilding {
public:
    MapBuildingCityHall(const std::string &id, const ExTexture &texture, int posX, int posY,
                int tiledW, int tiledH, std::vector<MapTile*> &tilesUnder, PlayerData* owner, bool centerPos = false);

    void update() override;
    void updatePlayer() override;

private:
    sf::Clock clock;

};

#endif //IZOGAME_MAPBUILDINGCITYHALL_H
