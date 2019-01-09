#include "MapBuilding.h"
#include "MapCityHall.h"

MapBuilding::MapBuilding(const std::string &id, const ExTexture &texture, sf::Vector2f position,
        std::vector<MapTile*> &tilesUnder, PlayerData* owner)
        : MapPlant(id, texture, position, tilesUnder) {
    this->loadLuaValues(texture);

    this->owner = owner;
}

MapBuilding::~MapBuilding() {
    std::cout << "MapBuilding::~MapBuilding()\n";
}

void MapBuilding::update() {
    MapPlant::update();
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

void MapBuilding::loadLuaValues(const ExTexture &texture) {
    //MapPlant::loadLuaValues(texture);

    if (ResourceManager::getRawAttribute(id, "name") != sol::nil)
        name = ResourceManager::getRawAttribute(id, "name").as<std::string>();

    if (ResourceManager::getRawAttribute(id, "description") != sol::nil)
        desc = ResourceManager::getRawAttribute(id, "description").as<std::string>();

    if (ResourceManager::getRawAttribute(id, "hp") != sol::nil)
        hp = ResourceManager::getRawAttribute(id, "hp").as<int>();
}
