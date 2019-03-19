#ifndef IZOGAME_MAPHOUSE_H
#define IZOGAME_MAPHOUSE_H

#include "MapBuilding.h"
#include "MapCityHall.h"

class MapHouse final: public MapBuilding {
public:
    MapHouse(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
             Map* mapHandle, std::vector<MapTile*> &tilesUnder, PlayerData* owner);

    ~MapHouse() final;

    void update() override;
    void updatePlayer() override;
    void updateWork() override;

protected:
    void loadLuaValues(const ExTexture &texture) override;

    //float timer = 0;
};

#endif //IZOGAME_MAPHOUSE_H
