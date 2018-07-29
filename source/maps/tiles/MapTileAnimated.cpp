#include "MapTileAnimated.h"

MapTileAnimated::MapTileAnimated(const std::string &id, const ExTexture &texture, int posX, int posY, int *colorBase,
                                 int *colorVar, sf::Time frameTime, int height)
        : MapTile(id, texture, posX, posY, colorBase, colorVar, height) {

    animation = new Animation(texture, frameTime);

    if(texture.getType() == "animation") {
        sprite.setTexture(texture);

        animation->addSprite(&sprite);
    }
}

MapTileAnimated::MapTileAnimated(const std::string &id, const ExTexture &texture, int posX, int posY, int *colorBase,
                                 int *colorVar, Animation &synchronizedAnimation, int height)
        : MapTile(id, texture, posX, posY, colorBase, colorVar, height) {

    animation = &synchronizedAnimation;

    if(texture.getType() == "animation") {
        sprite.setTexture(texture);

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
