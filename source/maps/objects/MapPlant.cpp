#include "MapPlant.h"
#include "../Map.h"

MapPlant::MapPlant(const std::string &id, const ExTexture &texture,
                   int posX, int posY, std::vector<MapTile*> tilesUnder)
    : MapRenderedObject(id, texture, posX, posY) {
    this->loadLuaValues(texture);
    sizeW = texture.getWFrame();
    sizeH = texture.getHFrame();

    this->tilesUnder = tilesUnder;

    for(auto tile : this->tilesUnder)
        tile->setObjectOnTile(this);

    setCenteredPosition(this->posX, this->posY, centerPosition);
}

void MapPlant::setCenteredPosition(int x, int y, bool centered) {
    int newX = x - sizeW / 2;
    int newY = y - sizeH;
    int yAdjustment = 0;

    for(auto tile : this->tilesUnder) {
        if (yAdjustment > tile->getHeight())
            yAdjustment = tile->getHeight();
    }

    setPosition(sf::Vector2i(newX, newY + yAdjustment));
}

void MapPlant::update() {
    MapRenderedObject::update();
}

sf::Vector2i MapPlant::getTiledSize() {
    return sf::Vector2i(tiledWidth, tiledHeight);
}

bool MapPlant::getBuildBlock() {
    return buildBlock;
}

std::vector<MapTile*> MapPlant::getTilesUnder() {
    return tilesUnder;
}

//TODO: Optimize sort method
bool MapPlant::isHigherThanFirst(MapPlant *first, MapPlant *second) {
    int  firstY = (*( first->getTilesUnder().end() - 1))->getPosition().y + (*( first->getTilesUnder().end() - 1))->getHeight() * 3;
    int secondY = (*(second->getTilesUnder().end() - 1))->getPosition().y + (*(second->getTilesUnder().end() - 1))->getHeight() * 3;

    return ((firstY  < secondY) || (firstY == secondY &&
            (first->tiledWidth > second->tiledWidth || first->tiledHeight > second->tiledHeight)));
}

void MapPlant::loadLuaValues(const ExTexture &texture) {
    //MapRenderedObject::loadLuaValues(texture);

    if (ResourceManager::getRawAttribute(id, "buildBlock") != sol::nil) {
        if (ResourceManager::getRawAttribute(id, "buildBlock").as<std::string>() == "true")
            buildBlock = true;
    }

    if (ResourceManager::getRawAttribute(id, "tileWidth") != sol::nil)
        this->tiledWidth = ResourceManager::getRawAttribute(id, "tileWidth").as<int>();

    if (ResourceManager::getRawAttribute(id, "tileHeight") != sol::nil)
        this->tiledHeight = ResourceManager::getRawAttribute(id, "tileHeight").as<int>();

    if (ResourceManager::getRawAttribute(id, "centerPos") != sol::nil)
        centerPosition = (ResourceManager::getRawAttribute(id, "centerPos").as<std::string>() == "true");
}
