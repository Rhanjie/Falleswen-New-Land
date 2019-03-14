#include "MapTile.h"
#include "../objects/MapObject.h"
#include "../Map.h"

MapTile::MapTile(const std::string &stype, int index, sf::Vector2f position, Map* mapHandle, sf::Vector2i size, int height)
    : type(stype), index(index), position(position), mapHandle(mapHandle), size(size) {
    this->loadLuaValues();
    this->setHeight(height);
}

MapTile::~MapTile() {
}

MapTile::MapTile(const MapTile &mapTile) {
    type        = mapTile.type;
    position    = mapTile.position;
    mapHandle   = mapTile.mapHandle;
    size        = mapTile.size;
    buildBlock  = mapTile.buildBlock;
    state       = mapTile.state;
    height      = mapTile.height;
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

MapObject *MapTile::getObjectOnTile() {
    return object;
}

void MapTile::setObjectOnTile(MapObject *object) {
    this->object = object;
}

void MapTile::addNewPathfind(const std::string &id) {
    if (nodes.find(id) == nodes.end()) {
        nodes.insert(std::make_pair(id, Node(this->getPosition())));
        this->setState(state);
    }
}

Node* MapTile::getNode(const std::string &id) {
    auto foundNode = nodes.find(id);

    if (foundNode != nodes.end())
        return &foundNode->second;

    return nullptr;
}

void MapTile::setNodeState(const std::string &id, Node::State newState) {
    auto foundNode = nodes.find(id);

    if (foundNode != nodes.end())
        foundNode->second.setState(newState);
}

void MapTile::setState(MapTile::State newState) {
    state = newState;
}

MapTile::State MapTile::getState() {
    return (this->getObjectOnTile() != nullptr && this->getObjectOnTile()->getMovingBlock()) ? State::Collision : state;
}

void MapTile::setParent(const std::string &id, MapTile *newParent) {
    parents[id] = newParent;
}

MapTile* MapTile::getParent(const std::string &id) {
    if (nodes.find(id) != nodes.end())
        return parents[id];
    return nullptr;
}

sf::Vector2f MapTile::getPosition() const {
    return position;
}

sf::Vector2f MapTile::getCenterPosition() const {
    return sf::Vector2f(getPosition().x + getSize().x / 2, getPosition().y + getSize().y / 2);
}

std::string MapTile::getType() {
    return type;
}

sf::Vector2i MapTile::getSize() const {
    return size;
}

bool MapTile::containsPos(sf::Vector2f pos) {
    return (pos.x >= getPosition().x && pos.x <= getPosition().x+getSize().x &&
        pos.y >= getPosition().y && pos.y <= getPosition().y+getSize().y);
}

void MapTile::loadLuaValues() {
    if (ResourceManager::getRawAttribute(type, "buildBlock") != sol::nil)
        buildBlock = (ResourceManager::getRawAttribute(type, "buildBlock").as<std::string>() == "true");

    if (buildBlock)
        state = State::Collision;
}

int MapTile::getIndex() {
    return index;
}
