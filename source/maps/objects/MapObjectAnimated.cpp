#include "MapObjectAnimated.h"

MapObjectAnimated::MapObjectAnimated(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                                     Map* mapHandle, std::vector<MapTile*> &tilesUnder, bool registerOnTile, bool synchronized)
        : MapObject(type, uniqueId, texture, position, mapHandle, tilesUnder, registerOnTile) {
    this->loadLuaValues(texture);

    if (synchronized)
        animation = &ResourceManager::getSyncAnimation(type);

    else this->loadLuaAnimations(texture);

    if (texture.getType() == "animation") {
        animation->addSprite(&sprite);
    }

    this->textureSize = sf::Vector2i(texture.getWFrame(), texture.getHFrame());
}

void MapObjectAnimated::update() {
    MapObject::update();

    animation->play();
}

Animation &MapObjectAnimated::getAnimation() {
    return *animation;
}

void MapObjectAnimated::loadLuaValues(const ExTexture &texture) {
    //MapObject::loadLuaValues(texture);
}

void MapObjectAnimated::loadLuaAnimations(const ExTexture &texture) {
    animation = new Animation(texture);
    animation->loadAnimationsFromLua(type);
}
