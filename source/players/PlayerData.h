#ifndef IZOGAME_PLAYERDATA_H
#define IZOGAME_PLAYERDATA_H

#include <SFML/Graphics.hpp>
#include "../maps/objects/buildings/MapBuilding.h"

class PlayerData {
public:
    PlayerData(sf::Color color, int money);
    void registerBuilding(MapBuilding* building);
    void deleteBuilding(MapBuilding* building);

    sf::Color getColor();
protected:
    std::vector<MapBuilding*>buildings;
    sf::Color color = sf::Color::White;

    int money = 0;
    int people = 0;
    int maxPeople = 0;

    //TODO: Research Class
};

#endif //IZOGAME_PLAYERDATA_H
