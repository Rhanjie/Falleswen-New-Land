#ifndef IZOGAME_PLAYERDATA_H
#define IZOGAME_PLAYERDATA_H

#include <SFML/Graphics.hpp>
#include "../maps/objects/people/Human.h"
#include "../gui/hud/MessageLog.h"

class MapBuilding;
class MapCityHall;
class Map;
class PlayerData {
public:
    PlayerData(sf::Color color, int money, Map* mapHandle);
    void registerBuilding(MapBuilding* building);
    void deleteBuilding(MapBuilding* building);

    void update();
    void reset();

    void addHuman(const std::string& id, Human* human);
    void removeHuman(const std::string& id);
    void addMoney(int money);
    void addPeople(int people);
    void addMaxPeople(int people);

    void levelUpBuildings(const std::string& id = "");

    sf::Color getColor();
    int getMoney();
    int getPeople();
    int getMaxPeople();

    MapCityHall* getCityHall();
    Map* getMapHandle();

    //TODO: Add getter
    //std::vector<Human*>humans;
    std::map<std::string, Human*>humans;

    MessageLog &GetMessageLog();
protected:
    MessageLog messageLog;
    //std::vector<Human*>humans;
    std::vector<MapBuilding*>buildings;
    sf::Color color = sf::Color::White;

    MapCityHall* cityHall = nullptr;
    Map* mapHandle = nullptr;

    int money = 0;
    int people = 0;
    int maxPeople = 5;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const;
};

#endif //IZOGAME_PLAYERDATA_H
