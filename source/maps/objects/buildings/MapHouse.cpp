#include "MapHouse.h"

MapHouse::MapHouse(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                   Map* mapHandle, std::vector<MapTile *> &tilesUnder, PlayerData* owner)
        : MapBuilding(type, uniqueId, texture, position, mapHandle, tilesUnder, owner) {
    this->loadLuaValues(texture);
}

MapHouse::~MapHouse() {
    owner->addMaxPeople(-5);
}

void MapHouse::update() {
    MapBuilding::update();
}

void MapHouse::updatePlayer() {
    owner->addMaxPeople(5);
}

void MapHouse::updateWork() {
}

void MapHouse::loadLuaValues(const ExTexture &texture) {
    //MapBuilding::loadLuaValues(texture);
}

