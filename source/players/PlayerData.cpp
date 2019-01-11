#include "PlayerData.h"
#include "../maps/objects/buildings/MapBuilding.h"
#include "../maps/objects/buildings/MapCityHall.h"

PlayerData::PlayerData(sf::Color color, int money, Map* mapHandle) {
    this->color = color;
    this->money = money;

    this->mapHandle = mapHandle;
}

void PlayerData::update() {
    for(auto building : buildings)
        building->updateWork();
}

void PlayerData::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    /*for(auto human : humans)
        target.draw(*human);*/
}

void PlayerData::registerBuilding(MapBuilding* building) {
    if (cityHall != nullptr) {
        building->updatePlayer();

        buildings.emplace_back(building);
    }

    else if (building->getType() == "cityHall") {
        cityHall = dynamic_cast<MapCityHall*>(building);

        if (cityHall != nullptr) {
            building->updatePlayer();

            buildings.emplace_back(building);
        }
    }
}

void PlayerData::deleteBuilding(MapBuilding *building) {
    /*for(auto iterator = buildings.begin(); iterator != buildings.end(); iterator++) {
        if(*iterator == building) {

            buildings.erase(iterator);
            delete building;

            return;
        }
    }*/

    for (int i = 0; i < buildings.size(); i++) {
        if (buildings[i] == building) {
            //delete buildings[i];
            (*(buildings.begin() + i))->deleteBuilding();
            buildings.erase(buildings.begin() + i);
            //delete building;

            return;
        }
    }
}

void PlayerData::addHuman(const std::string& id, Human* human) {
    humans[id] = human;
}

void PlayerData::removeHuman(const std::string& id) {
    if (humans.find(id) != humans.end())
        humans.erase(id);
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

Map *PlayerData::getMapHandle() {
    return mapHandle;
}
