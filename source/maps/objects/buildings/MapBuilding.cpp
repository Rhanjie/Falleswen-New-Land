#include "MapBuilding.h"
#include "MapCityHall.h"

MapBuilding::MapBuilding(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                         Map* mapHandle, std::vector<MapTile*> &tilesUnder, PlayerData* owner)
        : MapObject(type, uniqueId, texture, position, mapHandle, tilesUnder) {
    this->loadLuaValues(texture);

    this->owner = owner;

    if(texture.getType() == "multi")
        maxLevel = ResourceManager::getMultiSprite(type).getColumns();
    else maxLevel = 1;

    this->setLevel(1);
}

MapBuilding::~MapBuilding() {
}

void MapBuilding::update() {
    MapObject::update();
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

void MapBuilding::levelUp() {
    if (currentLevel < maxLevel) {
        currentLevel++;

        this->updateLevel();
    }
}

void MapBuilding::setLevel(unsigned int newLevel) {
    if (newLevel <= maxLevel) {
        currentLevel = newLevel;

        this->updateLevel();
    }
}

int MapBuilding::getCurrentLevel() {
    return currentLevel;
}

void MapBuilding::updateLevel() {
    auto position = getPosition();

    if (maxLevel > 1) {
        this->sprite = *ResourceManager::getMultiSprite(type).getSprite(currentLevel - 1, 0);
        this->sprite.setPosition(position);
    }

    else this->sprite.setTexture(ResourceManager::getTexture(type));
}
