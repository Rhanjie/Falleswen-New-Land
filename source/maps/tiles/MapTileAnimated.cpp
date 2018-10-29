#include "MapTileAnimated.h"

MapTileAnimated::MapTileAnimated(const std::string &id, const ExTexture &texture, int posX, int posY,
                                 int *colorBase, int *colorVar, bool synchronized, int height)
        : MapTile(id, texture, posX, posY, colorBase, colorVar, height) {
    this->loadLuaValues(texture);

    sprite.setTexture(texture);

    if (synchronized)
        animation = &ResourceManager::getSyncAnimation(id);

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
    float animSpeed = 1;
    if (ResourceManager::getRawAttribute(id, "animSpeed") != sol::nil)
        animSpeed = ResourceManager::getRawAttribute(id, "animSpeed").as<float>();

    //TODO: Load columns
    animation = new Animation(texture, 2, sf::seconds(animSpeed));
}
