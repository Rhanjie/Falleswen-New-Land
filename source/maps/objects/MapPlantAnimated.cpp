#include "MapPlantAnimated.h"

MapPlantAnimated::MapPlantAnimated(const std::string &id, const ExTexture &texture, int posX, int posY,
        sf::Time frameTime, std::vector<MapTile*> tilesUnder, bool buildBlock, bool centerPos)
        : MapPlant(id, texture, posX, posY, tilesUnder, buildBlock) {

    animation = new Animation(texture, frameTime);
    animation->addSprite(&sprite);

    sizeW = texture.getWFrame();
    sizeH = texture.getHFrame();
    setCenteredPosition(posX, posY, centerPos);
}

MapPlantAnimated::MapPlantAnimated(const std::string &id, const ExTexture &texture, int posX, int posY,
        Animation &synchronizedAnimation, std::vector<MapTile*> tilesUnder, bool buildBlock, bool centerPos)
    : MapPlant(id, texture, posX, posY, tilesUnder, buildBlock) {

    animation = &synchronizedAnimation;
    animation->addSprite(&sprite);

    sizeW = texture.getWFrame();
    sizeH = texture.getHFrame();
    setCenteredPosition(posX, posY, centerPos);
}

void MapPlantAnimated::update() {
    MapPlant::update();

    animation->play();
}

Animation &MapPlantAnimated::getAnimation() {
    return *animation;
}
