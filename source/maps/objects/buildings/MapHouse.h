#ifndef IZOGAME_MAPHOUSE_H
#define IZOGAME_MAPHOUSE_H

#include "MapBuilding.h"

class MapHouse: public MapBuilding {
public:
    MapHouse(const std::string &id, const ExTexture &texture, int posX, int posY,
                        int tiledW, int tiledH, std::vector<MapTile*> &tilesUnder, PlayerData* owner, bool centerPos = false);

    void update() override;
    void updatePlayer() override;

private:
    sf::Clock clock;

};


#endif //IZOGAME_MAPHOUSE_H
