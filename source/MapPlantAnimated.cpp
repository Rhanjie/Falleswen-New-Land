#include "MapPlantAnimated.h"

MapPlantAnimated::MapPlantAnimated(const std::string &id, const ExTexture &texture, int posX, int posY, sf::Time frameTime, bool centerPos)
        : MapPlant(id, texture, posX, posY)
        , animation(texture, &sprite, frameTime) {

    sizeW = animation.texture.getWFrame();
    sizeH = animation.texture.getHFrame();
    setCenteredPosition(posX, posY, centerPos);
}

void MapPlantAnimated::update() {
    MapPlant::update();

    animation.play();
}

Animation &MapPlantAnimated::getAnimation() {
    return animation;
}
