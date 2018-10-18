#ifndef IZOGAME_MAPCITYHALL_H
#define IZOGAME_MAPCITYHALL_H

#include "MapBuilding.h"

class MapCityHall: public MapBuilding {
public:
    MapCityHall(const std::string &id, const ExTexture &texture, int posX, int posY,
                int tiledW, int tiledH, std::vector<MapTile*> &tilesUnder, PlayerData* owner, bool centerPos = false);

    void update() override;
    void updatePlayer() override;
    void updateWork() override;

    //TODO: Better resource system
    int getResource(const std::string& id);
    void addResource(const std::string& id, int amount);
    void setResource(const std::string& id, int amount);

    void addMoney(int money);
    int getMoney();

private:
    sf::Clock clock;

    int money = 0;
    std::map<std::string, int>resources;

    void setInitialResources();
};

#endif //IZOGAME_MAPCITYHALL_H
