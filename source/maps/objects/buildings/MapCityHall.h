#ifndef IZOGAME_MAPCITYHALL_H
#define IZOGAME_MAPCITYHALL_H

#include "MapBuilding.h"

class MapCityHall final: public MapBuilding {
public:
    MapCityHall(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                Map* mapHandle, std::vector<MapTile*> &tilesUnder, PlayerData* owner);

    void update() override;
    void updatePlayer() override;
    void updateWork() override;

    //TODO: Better resource system
    int getResource(const std::string& id);
    void addResource(const std::string& id, int amount);
    void setResource(const std::string& id, int amount);

    void addMoney(int money);
    int getMoney();

    void modifyFoodConsuming(int percent);
    void modifyFoodConsumingInWinter(int percent);

    void DrawUI(UIWindow *window, UILayout *layout) override;
protected:
    sf::Clock clock;
    sf::Clock foodClock;

    float normalMultiplier = 4;
    float winterMultiplier = 0.2;

    int money = 0;
    std::map<std::string, int>resources;

    void loadLuaValues(const ExTexture &texture) override;
    void setInitialResources();
};

#endif //IZOGAME_MAPCITYHALL_H
