#ifndef IZOGAME_MAPWOODCAMP_H
#define IZOGAME_MAPWOODCAMP_H

#include "MapBuilding.h"

class MapWoodCamp: public MapBuilding {
public:
    MapWoodCamp(const std::string &id, const ExTexture &texture, int posX, int posY,
                        int tiledW, int tiledH, std::vector<MapTile*> &tilesUnder, PlayerData* owner, bool centerPos = false);

    void update() override;
    void updatePlayer() override;

private:
    sf::Clock timeToReceive;
    sf::Clock timeToSend;

    int wood = 0;

};

#endif //IZOGAME_MAPWOODCAMP_H
