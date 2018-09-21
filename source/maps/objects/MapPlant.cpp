#include "MapPlant.h"
#include "../Map.h"

MapPlant::MapPlant(const std::string &id, const ExTexture &texture, int posX, int posY, int tiledW, int tiledH, std::vector<MapTile*> tilesUnder, bool buildBlock, bool centerPos)
    : MapRenderedObject(id, texture, posX, posY) {
    sizeW = texture.getWFrame();
    sizeH = texture.getHFrame();

    this->tilesUnder  = tilesUnder;
    this->buildBlock  = buildBlock;
    this->tiledWidth  = tiledW;
    this->tiledHeight = tiledH;

    for(auto tile : this->tilesUnder)
        tile->setObjectOnTile(this);

    setCenteredPosition(posX, posY, centerPos);
}

void MapPlant::setCenteredPosition(int x, int y, bool centered) {
    int newX = x - sizeW / 2;
    int newY = y - sizeH;

    int yAdjustment = 0;

    //TODO: Choice the smallest height
    for(auto tile : this->tilesUnder) {
        std::cout << yAdjustment << " > " << tile->getHeight() << std::endl;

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

//TODO: Improve this method
bool MapPlant::isHigherThanFirst(MapPlant *first, MapPlant *second) {
    return (((*(first->getTilesUnder().end() - 1))->getPosition().y <  ((*(second->getTilesUnder().end() - 1))->getPosition().y))
        || (((*(first->getTilesUnder().end() - 1))->getPosition().y == ((*(second->getTilesUnder().end() - 1))->getPosition().y))
                    && first->tiledWidth > second->tiledWidth && first->tiledHeight > second->tiledHeight));
}
