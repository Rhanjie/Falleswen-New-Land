#ifndef IZOGAME_PLAYERDATA_H
#define IZOGAME_PLAYERDATA_H

#include <SFML/Graphics.hpp>

class MapBuilding;
class PlayerData {
public:
    PlayerData(sf::Color color, int money);
    void registerBuilding(MapBuilding* building);
    void deleteBuilding(MapBuilding* building);

    void update();

    void addMoney(int money);
    void addPeople(int people);
    void addMaxPeople(int people);

    sf::Color getColor();
    int getMoney();
    int getPeople();
    int getMaxPeople();
protected:
    std::vector<MapBuilding*>buildings;
    sf::Color color = sf::Color::White;

    //TODO:
    bool createdCityHall = false;

    int money = 0;
    int people = 0;
    int maxPeople = 5;

    //TODO: Research Class
};

#endif //IZOGAME_PLAYERDATA_H
