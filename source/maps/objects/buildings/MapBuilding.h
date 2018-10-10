#ifndef IZOGAME_MAP_BUILDING_H
#define IZOGAME_MAP_BUILDING_H

#include "cmath"
#include <SFML/Graphics.hpp>
#include "../MapPlant.h"
#include "../../../players/PlayerData.h"

class MapBuilding: public MapPlant {
public:
    MapBuilding(const std::string &id, const ExTexture &texture, int posX, int posY,
                int tiledW, int tiledH, std::vector<MapTile*> &tilesUnder, PlayerData* owner, bool centerPos = false);

    void update() override;
    virtual void updatePlayer() = 0;
    virtual void updateWork() = 0;

    std::string getName();
    std::string getDesc();

protected:
    PlayerData* owner = nullptr;
    bool isActive = true;
    std::string name = "";
    std::string desc = "";

    int hp = 100;
    int cost = 0;

    //TODO: Workers

    sf::Time buildTime = sf::seconds(0);
    sf::Vector2i tileSize;

};

#endif //IZOGAME_MAP_BUILDING_H
