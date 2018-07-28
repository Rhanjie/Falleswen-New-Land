#include "MapTileAnimated.h"

MapTileAnimated::MapTileAnimated(const std::string &id, const ExTexture &texture, int posX, int posY, int *colorBase,
                                 int *colorVar, sf::Time frameTime)
        : MapTile(id, texture, posX, posY, colorBase, colorVar)
        , animation(texture, &sprite, frameTime) {

    if(texture.getType() == "animation")
        sprite.setTexture(texture);
}

void MapTileAnimated::update() {
    MapTile::update();

    animation.play();
}

Animation &MapTileAnimated::getAnimation() {
    return animation;
}
