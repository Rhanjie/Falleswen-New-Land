#include "PlayerData.h"
#include "../maps/objects/buildings/MapBuilding.h"

PlayerData::PlayerData(sf::Color color, int money) {
    this->color = color;
    this->money = money;
}

void PlayerData::update() {
    for(MapBuilding* building : buildings)
        building->update();
}

void PlayerData::registerBuilding(MapBuilding* building) {
    buildings.emplace_back(building);
}

void PlayerData::deleteBuilding(MapBuilding *building) {
    for(auto iterator = buildings.begin(); iterator != buildings.end(); iterator++) {
        if(*iterator == building) {
            buildings.erase(iterator);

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
