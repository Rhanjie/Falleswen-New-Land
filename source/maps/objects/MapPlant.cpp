#include "MapPlant.h"
#include "../Map.h"

MapPlant::MapPlant(const std::string &id, const ExTexture &texture,
                   sf::Vector2f position, std::vector<MapTile*> &tilesUnder)
    : MapRenderedObject(id, texture, position) {
    this->loadLuaValues(texture);
    this->sizeW = texture.getWFrame();
    this->sizeH = texture.getHFrame();
    this->tilesUnder = tilesUnder;

    for(auto tile : this->tilesUnder)
        tile->setObjectIdOnTile(id);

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

    if (ResourceManager::getRawAttribute(id, "buildBlock") != sol::nil)
        buildBlock = (ResourceManager::getRawAttribute(id, "buildBlock").as<std::string>() == "true");

    if (ResourceManager::getRawAttribute(id, "tileWidth") != sol::nil)
        size.x = ResourceManager::getRawAttribute(id, "tileWidth").as<int>();

    if (ResourceManager::getRawAttribute(id, "tileHeight") != sol::nil)
        size.y = ResourceManager::getRawAttribute(id, "tileHeight").as<int>();

    if (ResourceManager::getRawAttribute(id, "centerPos") != sol::nil)
        centerPosition = (ResourceManager::getRawAttribute(id, "centerPos").as<std::string>() == "true");

    if (ResourceManager::getRawAttribute(id, "useShadow") != sol::nil &&
        ResourceManager::getRawAttribute(id, "useShadow").as<std::string>() == "true") {
        if (ResourceManager::getRawAttribute(id, "shadowX") != sol::nil &&
            ResourceManager::getRawAttribute(id, "shadowY") != sol::nil) {
            shadow = new Shadow(ResourceManager::getTexture(id + "_shadow"), sf::Vector2f(
                    sprite.getPosition().x + ResourceManager::getRawAttribute(id, "shadowX").as<int>(),
                    sprite.getPosition().y + ResourceManager::getRawAttribute(id, "shadowY").as<int>()));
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
