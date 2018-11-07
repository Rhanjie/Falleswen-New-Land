#ifndef IZOGAME_MAPWOODCAMP_H
#define IZOGAME_MAPWOODCAMP_H

#include "MapBuilding.h"
#include "MapCityHall.h"

class MapWoodCamp final: public MapBuilding {
public:
    MapWoodCamp(const std::string &id, const ExTexture &texture, sf::Vector2f position,
                std::vector<MapTile*> &tilesUnder, PlayerData* owner);

    void update() override;
    void updatePlayer() override;
    void updateWork() override;

protected:
    sf::Clock timeToReceive;

    int woodAmount = 0;

    void loadLuaValues(const ExTexture &texture) override;

};

#endif //IZOGAME_MAPWOODCAMP_H
