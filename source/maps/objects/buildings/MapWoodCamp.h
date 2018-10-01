#ifndef IZOGAME_MAPWOODCAMP_H
#define IZOGAME_MAPWOODCAMP_H

#include "MapBuilding.h"
#include "MapCityHall.h"

class MapWoodCamp: public MapBuilding {
public:
    MapWoodCamp(const std::string &id, const ExTexture &texture, int posX, int posY,
                int tiledW, int tiledH, std::vector<MapTile*> &tilesUnder, PlayerData* owner, bool centerPos = false);

    void update() override;
    void updatePlayer() override;
    void updateWork() override;

private:
    sf::Clock timeToReceive;

    int woodAmount = 0;

};

#endif //IZOGAME_MAPWOODCAMP_H
