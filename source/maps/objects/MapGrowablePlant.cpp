#include "MapGrowablePlant.h"
#include "../../utilities/Extensions.h"

MapGrowablePlant::MapGrowablePlant(const std::string &type, const std::string &uniqueId, const ExTexture &texture,
                  sf::Vector2f position, Map *mapHandle, std::vector<MapTile *> &tilesUnder)
        : MapObject(type, uniqueId, texture, position, mapHandle, tilesUnder) {
    this->loadLuaValues(texture);

    sprite.setOrigin(sprite.getGlobalBounds().width / 2, sprite.getGlobalBounds().height);
    sprite.move(sprite.getOrigin());
}

MapGrowablePlant::~MapGrowablePlant() = default;

void MapGrowablePlant::update() {
    MapObject::update();

    if (currentLevel < maxLevel) {
        timer += 1 * DeltaTime::getDt();

        if (timer >= timeToGrow) {
            this->levelUp();

            timer = 0;
        }
    }

    rotation += rotationSpeed / rotationPower * DeltaTime::getDt();
    if (currentLevel > 1 || currentLevel == maxLevel)
        sprite.setRotation((float) sin(rotation) * rotationPower);
}

sf::Vector2f MapGrowablePlant::getPosition() const {
    return MapRenderedObject::getPosition() - sprite.getOrigin();
}

void MapGrowablePlant::loadLuaValues(const ExTexture &texture) {
    if (ResourceManager::getRawAttribute(type, "rotationSpeed") != sol::nil)
        rotationSpeed = ResourceManager::getRawAttribute(type, "rotationSpeed").as<float>();

    if (ResourceManager::getRawAttribute(type, "rotationPower") != sol::nil)
        rotationPower = ResourceManager::getRawAttribute(type, "rotationPower").as<float>();

    if (ResourceManager::getRawAttribute(type, "rotationRandomize") != sol::nil &&
        ResourceManager::getRawAttribute(type, "rotationRandomize").as<std::string>() == "true")
            rotation = randInt(30);

    float growMinTime = 10.0f;
    float growMaxTime = 10.0f;

    if (ResourceManager::getRawAttribute(type, "growMinTime") != sol::nil)
        growMinTime = ResourceManager::getRawAttribute(type, "growMinTime").as<float>();

    if (ResourceManager::getRawAttribute(type, "growMaxTime") != sol::nil)
        growMaxTime = ResourceManager::getRawAttribute(type, "growMaxTime").as<float>();

    //Todo: Needed randFloat() function
    timeToGrow = (float)randInt((int)(growMinTime * 100), (int)(growMaxTime * 100)) / 100;
}
