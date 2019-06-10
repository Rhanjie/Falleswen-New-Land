#include "PlayerData.h"
#include "../maps/objects/buildings/MapBuilding.h"
#include "../maps/objects/buildings/MapCityHall.h"
#include "../gui/hud/Hud.h"

PlayerData::PlayerData(sf::Color color, int money, Map* mapHandle, Hud* hudHandle) {
    this->color = color;
    this->money = money;

    this->mapHandle = mapHandle;
    this->hudHandle = hudHandle;

    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    lua->new_usertype<PlayerData>(
            "PlayerData", sol::constructors<>(),
            "cityHall", sol::readonly_property(&PlayerData::getCityHall),
            "addNewBuilding", &PlayerData::addNewBuilding,
            "levelUpBuildings", &PlayerData::levelUpBuildings,
            "updateEfficiency", &PlayerData::updateEfficiency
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

        std::string type = building->getType();
        if (buildingsData.find(type) != buildingsData.end()) {
            buildings.back()->setLevel(buildingsData[type].level);
            buildings.back()->setEfficiency(buildingsData[type].efficiency);
        }
    }

    else if (cityHall == nullptr && building->getType() == "cityHall") {
        cityHall = dynamic_cast<MapCityHall*>(building);

        if (cityHall != nullptr) {
            building->updatePlayer();

            buildings.emplace_back(building);

            this->addBasicBuildings();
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
    humans.clear();
    buildingsData.clear();

    cityHall = nullptr;
}

MessageLog &PlayerData::GetMessageLog() {
    return messageLog;
}

void PlayerData::levelUpBuildings(const std::string &type) {
    if (type.empty()) {
        for(auto& [id, data] : buildingsData) {
            data.level++;
        }
    }

    else if (buildingsData.find(type) != buildingsData.end()) {
        buildingsData[type].level++;
    }

    for (auto& building : buildings) {
        if(type.empty() || building->getType() == type) {
            building->levelUp();
        }
    }
}

void PlayerData::updateEfficiency(const std::string &type, int value) {
    if (buildingsData.find(type) != buildingsData.end()) {
        buildingsData[type].efficiency = value;
    }

    for (auto& building : buildings) {
        if (type.empty() || type == building->getType()) {
            building->modifyEfficiency(value);
        }
    }
}

void PlayerData::addNewBuilding(const std::string& type) {
    if (buildingsData.find(type) == buildingsData.end()) {
        buildingsData[type] = ModifiableData();

        std::string iconId = "icon";
        if (ResourceManager::getRawAttribute(type, "iconTexture") != sol::nil)
            iconId = ResourceManager::getRawAttribute(type, "iconTexture").as<std::string>();

        hudHandle->pushBuildMenuItem(type, iconId);
    }
}

void PlayerData::addBasicBuildings() {
    hudHandle->resetBuildingsList();

    this->addNewBuilding("house");
    this->addNewBuilding("woodCamp");
}
