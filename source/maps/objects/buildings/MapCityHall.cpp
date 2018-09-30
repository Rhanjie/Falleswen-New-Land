#include "MapCityHall.h"

MapCityHall::MapCityHall(const std::string &id, const ExTexture &texture, int posX, int posY,
        int tiledW, int tiledH, std::vector<MapTile *> &tilesUnder, PlayerData* owner, bool centerPos)
        : MapBuilding(id, texture, posX, posY, tiledW, tiledH, tilesUnder, owner, centerPos) {

    money = 1000;
    resources["wood"] = 10;
    resources["stone"] = 10;
    resources["wheat"] = 0;
    resources["flour"] = 0;
    resources["food"] = 20;
}

void MapCityHall::update() {
    MapBuilding::update();
}

void MapCityHall::updateWork() {
    if (clock.getElapsedTime().asSeconds() >= 1) {
        if(owner->getPeople() < owner->getMaxPeople()) {
            owner->addPeople(1);

            //TODO: Move information below to HUD
            Logger::debug("Amount of people: " + std::to_string(owner->getPeople()) + "/" + std::to_string(owner->getMaxPeople()));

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
    if (resources.find(id) != resources.end()) {
        resources[id] += amount;

        Logger::debug(id + "'s amount: " + std::to_string(resources[id]));
    }
}

void MapCityHall::setResource(const std::string& id, int amount) {
    if (resources.find(id) != resources.end()) {
        resources[id] = amount;

        Logger::debug(id + "'s amount: " + std::to_string(resources[id]));
    }
}

void MapCityHall::addMoney(int money) {
    this->money += money;
}

int MapCityHall::getMoney() {
    return money;
}
