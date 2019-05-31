#include "PlayerData.h"
#include "../maps/objects/buildings/MapBuilding.h"
#include "../maps/objects/buildings/MapCityHall.h"

PlayerData::PlayerData(sf::Color color, int money, Map* mapHandle) {
    this->color = color;
    this->money = money;

    this->mapHandle = mapHandle;


    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    lua->new_usertype<PlayerData>(
            "PlayerData", sol::constructors<>(),
            "cityHall", sol::readonly_property(&PlayerData::getCityHall),
            "levelUpBuildings", &PlayerData::levelUpBuildings
            //TODO: Register all properties and methods
    );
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
    if (cityHall != nullptr && building->getType() != "cityHall") {
        building->updatePlayer();

        buildings.emplace_back(building);
        buildings.back()->setLevel(buildingsLevel);
    }

    else if (cityHall == nullptr && building->getType() == "cityHall") {
        cityHall = dynamic_cast<MapCityHall*>(building);

        if (cityHall != nullptr) {
            building->updatePlayer();

            buildings.emplace_back(building);
        }
    }
}

void PlayerData::deleteBuilding(MapBuilding *building) {
    for (int i = 0; i < buildings.size(); i++) {
        if (buildings[i] == building) {
            buildings.erase(buildings.begin() + i);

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

    if(cityHall != nullptr) {
        cityHall->addMoney(this->money);
    }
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

void PlayerData::reset() {
    buildings.clear();

    cityHall = nullptr;
}

MessageLog &PlayerData::GetMessageLog() {
    return messageLog;
}

void PlayerData::levelUpBuildings(const std::string &id) {
    buildingsLevel++;

    for (auto& building : buildings) {
        if(id.empty() || building->getUniqueId() == id) {
            building->levelUp();
        }
    }
}
