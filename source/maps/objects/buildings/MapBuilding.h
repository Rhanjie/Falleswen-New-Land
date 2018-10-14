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

    bool checkNeededResources();

    std::string getName();
    std::string getDesc();

    int getHp();
    int getMoneyCost();
    int getWoodCost();
    int getStoneCost();

protected:
    PlayerData* owner = nullptr;
    sf::Vector2i tileSize = sf::Vector2i(1, 1);
    bool isActive = true;

    std::string name = "";
    std::string desc = "";
    std::string furtherDesc = "";

    int hp = 100;
    int moneyCost = 0;
    int woodCost  = 0;
    int stoneCost = 0;

    //TODO: Workers

    void loadConfigValues();
};

#endif //IZOGAME_MAP_BUILDING_H
