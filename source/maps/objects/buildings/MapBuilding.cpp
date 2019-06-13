#include "MapBuilding.h"
#include "MapCityHall.h"

MapBuilding::MapBuilding(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                         Map* mapHandle, std::vector<MapTile*> &tilesUnder, PlayerData* owner)
        : MapObject(type, uniqueId, texture, position, mapHandle, tilesUnder) {
    this->loadLuaValues(texture);

    this->owner = owner;

    if (texture.getType() == "multi")
        maxLevel = ResourceManager::getMultiSprite(type).getColumns();
    else maxLevel = 1;

    this->setLevel(1);
}

MapBuilding::~MapBuilding() {
    delete worker;
}

void MapBuilding::update() {
    MapObject::update();
}

std::string MapBuilding::getName() {
    return name;
}

std::string MapBuilding::getDesc() {
    return desc;
}

std::string MapBuilding::getFullDesc() {
    return desc + furtherDesc;
}

int MapBuilding::getHp() {
    return hp;
}

void MapBuilding::loadLuaValues(const ExTexture &texture) {
    //MapObject::loadLuaValues(texture);

    if (ResourceManager::getRawAttribute(type, "name") != sol::nil)
        name = ResourceManager::getRawAttribute(type, "name").as<std::string>();

    if (ResourceManager::getRawAttribute(type, "description") != sol::nil)
        desc = ResourceManager::getRawAttribute(type, "description").as<std::string>();

    if (ResourceManager::getRawAttribute(type, "hp") != sol::nil)
        hp = ResourceManager::getRawAttribute(type, "hp").as<int>();

    //TODO: Load entrance tile's index
}

MapTile *MapBuilding::getEntranceTile() {
    return tilesUnder[tilesUnder.size() - 1];
}


void MapBuilding::setEfficiency(float multiplier) {
    this->efficiency = multiplier;

    if (efficiency < 0.2)
        efficiency = 0.2;

    if (worker != nullptr) {
        for (auto& [id, task] : worker->getTasks()) {
            task->setMultiplier(efficiency);
        }
    }
}

void MapBuilding::modifyEfficiency(float multiplier) {
    efficiency += multiplier;

    if (efficiency < 0.2)
        efficiency = 0.2;

    if (worker != nullptr) {
        for (auto& [id, task] : worker->getTasks()) {
            task->setMultiplier(efficiency);
        }
    }
}
