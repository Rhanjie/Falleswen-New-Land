#include "MapBuilding.h"
#include "MapCityHall.h"

MapBuilding::MapBuilding(const std::string &id, const ExTexture &texture, int posX, int posY, int tiledW, int tiledH,
        std::vector<MapTile*> &tilesUnder, PlayerData* owner, bool centerPos)
        : MapPlant(id, texture, posX, posY, tiledW, tiledH, tilesUnder, true, centerPos) {

    this->owner = owner;
    this->loadConfigValues();
}

void MapBuilding::update() {
    MapPlant::update();
}

void MapBuilding::loadConfigValues() {
    if (!ResourceManager::getAttribute(id, "name").empty())
        name = ResourceManager::getAttribute(id, "name");

    if (!ResourceManager::getAttribute(id, "description").empty())
        desc = ResourceManager::getAttribute(id, "description");

    if (!ResourceManager::getAttribute(id, "hp").empty())
        hp = std::stoi(ResourceManager::getAttribute(id, "hp"));

    if (!ResourceManager::getAttribute(id, "money_cost").empty())
        moneyCost = std::stoi(ResourceManager::getAttribute(id, "money_cost"));

    if (!ResourceManager::getAttribute(id, "wood_cost").empty())
        woodCost = std::stoi(ResourceManager::getAttribute(id, "wood_cost"));

    if (!ResourceManager::getAttribute(id, "stone_cost").empty())
        stoneCost = std::stoi(ResourceManager::getAttribute(id, "stone_cost"));
}

std::string MapBuilding::getName() {
    return name;
}

std::string MapBuilding::getDesc() {
    return desc + furtherDesc;
}

int MapBuilding::getHp() {
    return hp;
}

int MapBuilding::getMoneyCost() {
    return moneyCost;
}

int MapBuilding::getWoodCost() {
    return woodCost;
}

int MapBuilding::getStoneCost() {
    return stoneCost;
}

bool MapBuilding::checkNeededResources() {
    //if (owner->getCityHall()->getResource("wooden"))

    return true;
}
