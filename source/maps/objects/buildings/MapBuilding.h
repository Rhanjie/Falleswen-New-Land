#ifndef IZOGAME_MAP_BUILDING_H
#define IZOGAME_MAP_BUILDING_H

#include "cmath"
#include <SFML/Graphics.hpp>
#include "../MapObject.h"
#include "../../../players/PlayerData.h"

class MapBuilding: public MapObject {
public:
    MapBuilding(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                Map* mapHandle, std::vector<MapTile*> &tilesUnder, PlayerData* owner);
    ~MapBuilding() override;

    void update() override;
    virtual void updatePlayer() = 0;
    virtual void updateWork() = 0;

    void setEfficiency(float multiplier);
    void modifyEfficiency(float multiplier);

    std::string getName();
    std::string getDesc();
    std::string getFullDesc();
    MapTile* getEntranceTile();

    int getHp();

protected:
    PlayerData* owner = nullptr;
    sf::Vector2i tileSize = sf::Vector2i(1, 1);
    bool isActive = true;
    Human* worker = nullptr;

    std::string name = "";
    std::string desc = "";
    std::string furtherDesc = "";

    float efficiency = 2;

    int hp = 100;
    //TODO: Workers

    void loadLuaValues(const ExTexture &texture) override;
};

#endif //IZOGAME_MAP_BUILDING_H
