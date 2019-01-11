#include "MapTileAnimated.h"

MapTileAnimated::MapTileAnimated(const std::string &type, const ExTexture &texture, sf::Vector2f position,
                                 int *colorBase, int *colorVar, bool synchronized, int height)
        : MapTile(type, texture, position, colorBase, colorVar, height) {
    this->loadLuaValues(texture);

    if (synchronized)
        animation = &ResourceManager::getSyncAnimation(type);

    else this->loadLuaAnimations(texture);

    if (texture.getType() == "animation") {
        animation->addSprite(&sprite);
    }
}

void MapTileAnimated::update() {
    MapTile::update();

    animation->play();
}

Animation& MapTileAnimated::getAnimation() {
    return *animation;
}

void MapTileAnimated::loadLuaValues(const ExTexture &texture) {
    //MapTile::loadLuaValues(texture);
}

void MapTileAnimated::loadLuaAnimations(const ExTexture &texture) {
    animation = new Animation(texture);
    animation->loadAnimationsFromLua(type);
}
