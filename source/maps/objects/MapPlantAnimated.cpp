#include "MapPlantAnimated.h"

MapPlantAnimated::MapPlantAnimated(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
        std::vector<MapTile*> &tilesUnder, bool synchronized)
        : MapPlant(type, uniqueId, texture, position, tilesUnder) {
    this->loadLuaValues(texture);

    if (synchronized)
        animation = &ResourceManager::getSyncAnimation(type);

    else this->loadLuaAnimations(texture);

    if (texture.getType() == "animation") {
        animation->addSprite(&sprite);
    }

    sizeW = texture.getWFrame();
    sizeH = texture.getHFrame();
}

void MapPlantAnimated::update() {
    MapPlant::update();

    animation->play();
}

Animation &MapPlantAnimated::getAnimation() {
    return *animation;
}

void MapPlantAnimated::loadLuaValues(const ExTexture &texture) {
    //MapPlant::loadLuaValues(texture);
}

void MapPlantAnimated::loadLuaAnimations(const ExTexture &texture) {
    animation = new Animation(texture);
    animation->loadAnimationsFromLua(type);
}
