#ifndef IZOGAME_MAPCITYHALL_H
#define IZOGAME_MAPCITYHALL_H

#include "MapBuilding.h"

class MapCityHall: public MapBuilding {
public:
    MapCityHall(const std::string &id, const ExTexture &texture, int posX, int posY,
                int tiledW, int tiledH, std::vector<MapTile*> &tilesUnder, PlayerData* owner, bool centerPos = false);

    void update() override;
    void updatePlayer() override;

private:
    sf::Clock clock;

};

#endif //IZOGAME_MAPCITYHALL_H
