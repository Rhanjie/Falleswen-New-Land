#include "MapTile.h"
#include "../objects/MapObject.h"
#include "../Map.h"

MapTile::MapTile(const std::string &type, const ExTexture &texture, sf::Vector2f position,
                 int colorBase[3], int colorVar[3], int height)
        : MapRenderedObject(type, texture, position)
        /*, node(position)*/ {
    this->loadLuaValues(texture);
    sf::Color col(colorBase[0], colorBase[1], colorBase[2]);

    if (colorVar[0]) col.r += (rand()%colorVar[0]/2) - colorVar[0]/2;
    if (colorVar[1]) col.g += (rand()%colorVar[1]/2) - colorVar[1]/2;
    if (colorVar[2]) col.b += (rand()%colorVar[2]/2) - colorVar[2]/2;

    //this->object = Map::nullObject;

    this->getSprite().setColor(col);
    this->setHeight(height);
}

void MapTile::update() {
    MapRenderedObject::update();
}

bool MapTile::getBuildBlock() {
    return buildBlock;
}

int MapTile::getHeight() {
    return height;
}

void MapTile::setHeight(int height) {
    this->height = height;
}

void MapTile::setObjectIdOnTile(const std::string &objectId) {
    this->objectId = objectId;
}

std::string MapTile::getObjectIdOnTile() {
    return objectId;
}

/*void MapTile::setNodeState(Node::State newState) {
    node.setState(newState);
}

void MapTile::setState(MapTile::State newState) {
    state = newState;
}

MapTile::State& MapTile::getState() {
    return state;
}

Node* MapTile::getNode() {
    return &node;
}

void MapTile::setParent(MapTile *newParent) {
    parent = newParent;
}

MapTile* MapTile::getParent() {
    return parent;
}*/

void MapTile::loadLuaValues(const ExTexture &texture) {
    //MapRenderedObject::loadLuaValues(texture);

    if (ResourceManager::getRawAttribute(type, "buildBlock") != sol::nil)
        buildBlock = (ResourceManager::getRawAttribute(type, "buildBlock").as<std::string>() == "true");
}