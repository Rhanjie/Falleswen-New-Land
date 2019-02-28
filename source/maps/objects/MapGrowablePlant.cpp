#include "MapGrowablePlant.h"
#include "../../utilities/Extensions.h"

MapGrowablePlant::MapGrowablePlant(const std::string &type, const std::string &uniqueId, const ExTexture &texture,
                  sf::Vector2f position, Map *mapHandle, std::vector<MapTile *> &tilesUnder, float seconds)
        : MapObject(type, uniqueId, texture, position, mapHandle, tilesUnder) {

    this->timeToGrow = randInt(seconds, seconds * 2);
}

MapGrowablePlant::~MapGrowablePlant() = default;

void MapGrowablePlant::update() {
    MapObject::update();

    if (currentLevel < maxLevel) {
        timer += 1 * DeltaTime::getDt();

        if (timer >= timeToGrow) {
            levelUp();

            timer = 0;
        }
    }
}
