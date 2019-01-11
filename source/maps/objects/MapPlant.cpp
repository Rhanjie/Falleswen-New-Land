#include "MapPlant.h"
#include "../Map.h"

MapPlant::MapPlant(const std::string &type, const std::string &uniqueId, const ExTexture &texture,
                   sf::Vector2f position, std::vector<MapTile*> &tilesUnder)
    : MapRenderedObject(type, texture, position) {
    this->loadLuaValues(texture);

    this->uniqueId = uniqueId;
    this->sizeW = texture.getWFrame();
    this->sizeH = texture.getHFrame();
    this->tilesUnder = tilesUnder;

    for(auto tile : this->tilesUnder)
        tile->setObjectIdOnTile(uniqueId);

    setCenteredPosition(sprite.getPosition(), centerPosition);
}

void MapPlant::setCenteredPosition(sf::Vector2f position, bool centered) {
    float newX = sprite.getPosition().x - sizeW / 2;
    float newY = sprite.getPosition().y - sizeH;
    int yAdjustment = 0;

    for(auto tile : this->tilesUnder) {
        if (yAdjustment > tile->getHeight())
            yAdjustment = tile->getHeight();
    }

    setPosition(sf::Vector2f(newX, newY + yAdjustment));
}

void MapPlant::update() {
    MapRenderedObject::update();
}

std::string MapPlant::getUniqueId() {
    return uniqueId;
}

sf::Vector2i MapPlant::getTiledSize() {
    return size;
}

bool MapPlant::getBuildBlock() {
    return buildBlock;
}

std::vector<MapTile*> MapPlant::getTilesUnder() {
    return tilesUnder;
}

//TODO: Optimize sort method
/*bool MapPlant::isHigherThanFirst(MapPlant *first, MapPlant *second) {
    float  firstY = (*( first->getTilesUnder().end() - 1))->getPosition().y + (*( first->getTilesUnder().end() - 1))->getHeight() * 3;
    float secondY = (*(second->getTilesUnder().end() - 1))->getPosition().y + (*(second->getTilesUnder().end() - 1))->getHeight() * 3;

    return ((firstY  < secondY) || (firstY == secondY &&
            (first->size.x > second->size.x || first->size.y > second->size.y)));
}*/

void MapPlant::loadLuaValues(const ExTexture &texture) {
    //MapRenderedObject::loadLuaValues(texture);

    if (ResourceManager::getRawAttribute(type, "buildBlock") != sol::nil)
        buildBlock = (ResourceManager::getRawAttribute(type, "buildBlock").as<std::string>() == "true");

    if (ResourceManager::getRawAttribute(type, "tileWidth") != sol::nil)
        size.x = ResourceManager::getRawAttribute(type, "tileWidth").as<int>();

    if (ResourceManager::getRawAttribute(type, "tileHeight") != sol::nil)
        size.y = ResourceManager::getRawAttribute(type, "tileHeight").as<int>();

    if (ResourceManager::getRawAttribute(type, "centerPos") != sol::nil)
        centerPosition = (ResourceManager::getRawAttribute(type, "centerPos").as<std::string>() == "true");

    if (ResourceManager::getRawAttribute(type, "useShadow") != sol::nil &&
        ResourceManager::getRawAttribute(type, "useShadow").as<std::string>() == "true") {
        if (ResourceManager::getRawAttribute(type, "shadowX") != sol::nil &&
            ResourceManager::getRawAttribute(type, "shadowY") != sol::nil) {
            shadow = new Shadow(ResourceManager::getTexture(type + "_shadow"), sf::Vector2f(
                    sprite.getPosition().x + ResourceManager::getRawAttribute(type, "shadowX").as<int>(),
                    sprite.getPosition().y + ResourceManager::getRawAttribute(type, "shadowY").as<int>()));
        }
    }
}

void MapPlant::setShadowAlpha(sf::Uint8 alpha) {
    if (shadow != nullptr) {
        sf::Color newColor = shadow->getSprite().getColor();
        newColor.a = alpha;

        shadow->getSprite().setColor(newColor);
    }
}

void MapPlant::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    if (shadow != nullptr)
        target.draw(*shadow);

    MapRenderedObject::draw(target, states);
}