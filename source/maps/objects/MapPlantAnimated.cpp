#include "MapPlantAnimated.h"

MapPlantAnimated::MapPlantAnimated(const std::string &id, const ExTexture &texture, int posX, int posY,
        std::vector<MapTile*> tilesUnder, bool synchronized)
        : MapPlant(id, texture, posX, posY, tilesUnder) {
    this->loadLuaValues(texture);

    if (synchronized)
        animation = &ResourceManager::getSyncAnimation(id);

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
    float animSpeed = 1;
    if (ResourceManager::getRawAttribute(id, "animSpeed") != sol::nil)
        animSpeed = ResourceManager::getRawAttribute(id, "animSpeed").as<float>();

    //TODO: Load columns
    animation = new Animation(texture, 2, sf::seconds(animSpeed));
}
