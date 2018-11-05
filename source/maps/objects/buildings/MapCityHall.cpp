#include "MapCityHall.h"

MapCityHall::MapCityHall(const std::string &id, const ExTexture &texture, sf::Vector2f position,
        std::vector<MapTile *> &tilesUnder, PlayerData* owner)
        : MapBuilding(id, texture, position, tilesUnder, owner) {
    this->loadLuaValues(texture);

    money = 1000;
    resources["wood"] = 10;
    resources["stone"] = 10;
    resources["wheat"] = 0;
    resources["flour"] = 0;
    resources["food"] = 20;

    name = "City Hall";
    desc = "A heart of the settlement \n\nPeople: "  + std::to_string(owner->getPeople()) + "/" + std::to_string(owner->getMaxPeople()) +
           "\nWood: "  + std::to_string(resources["wood"]) +
           "\nStone: " + std::to_string(resources["stone"]) +
           "\nFood: "  + std::to_string(resources["food"]);
}

void MapCityHall::update() {
    MapBuilding::update();
}

void MapCityHall::updateWork() {
    desc = "A heart of the settlement \n\nPeople: "  + std::to_string(owner->getPeople()) + "/" + std::to_string(owner->getMaxPeople()) +
           "\nWood: "  + std::to_string(resources["wood"]) +
           "\nStone: " + std::to_string(resources["stone"]) +
           "\nFood: "  + std::to_string(resources["food"]);

    if (clock.getElapsedTime().asSeconds() >= 1) {
        if(owner->getPeople() < owner->getMaxPeople()) {
            owner->addPeople(1);

            clock.restart();
        }
    }
}

void MapCityHall::updatePlayer() {
    owner->addMaxPeople(5);
}

int MapCityHall::getResource(const std::string& id) {
    return resources[id];
}

void MapCityHall::addResource(const std::string& id, int amount) {
    if (resources.find(id) != resources.end())
        resources[id] += amount;
}

void MapCityHall::setResource(const std::string& id, int amount) {
    if (resources.find(id) != resources.end())
        resources[id] = amount;
}

void MapCityHall::addMoney(int money) {
    this->money += money;
}

int MapCityHall::getMoney() {
    return money;
}

void MapCityHall::loadLuaValues(const ExTexture &texture) {
    //MapBuilding::loadLuaValues(texture);
}
