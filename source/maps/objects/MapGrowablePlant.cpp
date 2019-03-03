#include "MapGrowablePlant.h"
#include "../../utilities/Extensions.h"

MapGrowablePlant::MapGrowablePlant(const std::string &type, const std::string &uniqueId, const ExTexture &texture,
                  sf::Vector2f position, Map *mapHandle, std::vector<MapTile *> &tilesUnder, float seconds)
        : MapObject(type, uniqueId, texture, position, mapHandle, tilesUnder) {

    this->timeToGrow = (float)randInt((int)seconds * 10, (int)seconds * 20) / 10;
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
}
