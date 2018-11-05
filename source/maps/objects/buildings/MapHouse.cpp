#include "MapHouse.h"

MapHouse::MapHouse(const std::string &id, const ExTexture &texture, sf::Vector2f position,
                   std::vector<MapTile *> &tilesUnder, PlayerData* owner)
        : MapBuilding(id, texture, position, tilesUnder, owner) {
    this->loadLuaValues(texture);

    name = "House";
    desc = "A house for your five people.";
}


void MapHouse::update() {
    MapBuilding::update();

}

void MapHouse::updatePlayer() {
    owner->getCityHall()->addResource("wood", -5);
    owner->addMaxPeople(5);
}

void MapHouse::updateWork() {

}

void MapHouse::loadLuaValues(const ExTexture &texture) {
    //MapBuilding::loadLuaValues(texture);
}

