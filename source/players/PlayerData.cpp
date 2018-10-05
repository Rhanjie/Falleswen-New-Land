#include "PlayerData.h"
#include "../maps/objects/buildings/MapBuilding.h"
#include "../maps/objects/buildings/MapCityHall.h"

PlayerData::PlayerData(sf::Color color, int money) {
    this->color = color;
    this->money = money;
}

void PlayerData::update() {
    for(auto building : buildings)
        building->updateWork();
}

void PlayerData::registerBuilding(MapBuilding* building) {
    if (cityHall != nullptr) {
        building->updatePlayer();

        buildings.emplace_back(building);
    }

    else if (building->getId() == "city_hall") {
        cityHall = dynamic_cast<MapCityHall*>(building);

        if (cityHall != nullptr) {
            building->updatePlayer();

            buildings.emplace_back(building);
        }
    }
}

void PlayerData::deleteBuilding(MapBuilding *building) {
    for(auto iterator = buildings.begin(); iterator != buildings.end(); iterator++) {
        if(*iterator == building) {
            buildings.erase(iterator);
            delete building;

            return;
        }
    }
}

void PlayerData::addMoney(int money) {
    this->money += money;
}

void PlayerData::addPeople(int people) {
    this->people += people;
}

void PlayerData::addMaxPeople(int people) {
    this->maxPeople += people;
}

sf::Color PlayerData::getColor() {
    return color;
}

int PlayerData::getMoney() {
    return money;
}

int PlayerData::getPeople() {
    return people;
}

int PlayerData::getMaxPeople() {
    return maxPeople;
}

MapCityHall* PlayerData::getCityHall() {
    return cityHall;
}
