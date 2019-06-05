#ifndef IZOGAME_PLAYERDATA_H
#define IZOGAME_PLAYERDATA_H

#include <SFML/Graphics.hpp>
#include "../maps/objects/people/Human.h"
#include "../gui/hud/MessageLog.h"

class MapBuilding;
class MapCityHall;
class Map;
class Hud;

struct ModifiableData {
    unsigned int level = 1;
    int efficiency = 100;
};

class PlayerData {
public:
    PlayerData(sf::Color color, int money, Map* mapHandle, Hud* hudHandle);

    void update();
    void reset();

    void addMoney(int money);
    void addPeople(int people);
    void addMaxPeople(int people);
    void addBasicBuildings();

    void registerBuilding(MapBuilding* building);
    void deleteBuilding(MapBuilding* building);

    void addHuman(const std::string& id, Human* human);
    void removeHuman(const std::string& id);

    void levelUpBuildings(const std::string& type = "");
    void updateEfficiency(const std::string& type, int value);
    void addNewBuilding(const std::string& type);

    sf::Color getColor();
    int getMoney();
    int getPeople();
    int getMaxPeople();

    MapCityHall* getCityHall();
    Map* getMapHandle();
    MessageLog &GetMessageLog();

    //TODO: Add getter
    std::map<std::string, Human*>humans;
protected:
    MessageLog messageLog;
    std::vector<MapBuilding*>buildings;
    //std::map<std::string, Human*>humans;
    sf::Color color = sf::Color::White;

    MapCityHall* cityHall = nullptr;
    Map* mapHandle = nullptr;
    Hud* hudHandle = nullptr;

    int money = 0;
    int people = 0;
    int maxPeople = 5;

    std::map<std::string, ModifiableData>buildingsData;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const;
};

#endif //IZOGAME_PLAYERDATA_H
