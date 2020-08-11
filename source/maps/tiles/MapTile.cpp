#include "MapTile.h"
#include "../objects/MapObject.h"
#include "../Map.h"
#include "../objects/people/Human.h"

MapTile::MapTile(unsigned int index, const std::string &type, const ExTexture &texture,
        sf::Vector2f position, Map* mapHandle, float height, float heightMultipler)
        : MapRenderedObject(type, texture, position, mapHandle) {

    this->index = index;
    this->heightMultipler = heightMultipler;
    this->setHeight(height);
    this->loadLuaValues(texture);

    if (texture.getType() == "animation") {
        if (!synchronized) {
            animation = new Animation(texture);
            animation->loadAnimationsFromLua(type);
        }

        else animation = &ResourceManager::getSyncAnimation(type);

        animation->addSprite(&sprite);
    }
}

MapTile::~MapTile() {
    if (animation != nullptr)
        animation->removeSprite(&sprite);
}

MapTile::MapTile(const MapTile &mapTile)
    : MapRenderedObject(mapTile){
    index           = mapTile.index;
    type            = mapTile.type;
    sprite          = mapTile.sprite;
    synchronized    = mapTile.synchronized;
    buildBlock      = mapTile.buildBlock;
    state           = mapTile.state;
    height          = mapTile.height;
    defaultColor    = mapTile.defaultColor;


    if (mapTile.animation != nullptr) {
        if ((mapTile.animation)->texture.getType() == "animation") {
            if (!synchronized) {
                animation = new Animation((mapTile.animation)->texture);
                animation->loadAnimationsFromLua(type);
            }

            else animation = &ResourceManager::getSyncAnimation(type);

            animation->addSprite(&sprite);
        }
    }
}

void MapTile::registerForLua() {
    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    lua->new_usertype<MapTile>(
            "MapTile", sol::constructors<>(),
            "centerPosition", sol::readonly_property(&MapTile::getCenterPosition),
            "index", sol::readonly_property(&MapTile::index),
            "setDefaultColor", &MapTile::setDefaultColor,
            sol::base_classes, sol::bases<MapRenderedObject>()

            //TODO: Register all properties and methods
    );
}

void MapTile::update(bool exactUpdate) {
    if (exactUpdate) {
        if (humans.size() > 1) {
            std::sort(humans.begin(), humans.end(), [](Human *first, Human *second) {
                return first->getPosition().y < second->getPosition().y;
            });
        }

        if (animation != nullptr)
            animation->play();
    }
}

bool MapTile::getBuildBlock() {
    return buildBlock;
}

float MapTile::getHeight() {
    return height;
}

void MapTile::setHeight(float height) {
    sprite.move(0, this->height);

    this->height = height;
    sprite.move(0, -this->height);
}

MapObject *MapTile::getObjectOnTile() {
    return object;
}

void MapTile::setObjectOnTile(MapObject *object) {
    this->object = object;
}

void MapTile::loadLuaValues(const ExTexture &texture) {
    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();
    if (lua[type] == sol::nil)
        return;

    sol::table data = lua[type];

    colorMultipler = data.get_or("colorHeightMultipler", 0.0f);
    colorReversed = data.get_or("colorReversed", false);
    buildBlock = data.get_or("buildBlock", false);

    if (buildBlock)
        state = State::Collision;

    std::string textureType = data.get_or<std::string>("textureType", "");
    if (textureType == "animation") {
        synchronized = data.get_or("synchronizedAnim", false);
    }

    colorBase = sf::Color::White;
    sol::table rawColorBase = data.get_or<sol::table>("colorBase", sol::nil);
    if (rawColorBase != sol::nil && rawColorBase.size() == 3) {
        colorBase.r = rawColorBase[1];
        colorBase.g = rawColorBase[2];
        colorBase.b = rawColorBase[3];
    }

    sf::Color colorScatter = sf::Color::White;
    sol::table rawColorScatter = data.get_or<sol::table>("colorVariation", sol::nil);
    if (rawColorScatter != sol::nil && rawColorScatter.size() == 3) {
        colorScatter.r = rawColorScatter[1];
        colorScatter.g = rawColorScatter[2];
        colorScatter.b = rawColorScatter[3];
    }

    sf::Color colorMinLimit = sf::Color::Black;
    sol::table rawMinColorLimit = data.get_or<sol::table>("colorMin", sol::nil);
    if (rawMinColorLimit != sol::nil && rawMinColorLimit.size() == 3) {
        colorMinLimit.r = rawMinColorLimit[1];
        colorMinLimit.g = rawMinColorLimit[2];
        colorMinLimit.b = rawMinColorLimit[3];
    }

    sf::Color colorMaxLimit = sf::Color::White;
    sol::table rawMaxColorLimit = data.get_or<sol::table>("colorMax", sol::nil);
    if (rawMaxColorLimit != sol::nil && rawMaxColorLimit.size() == 3) {
        colorMaxLimit.r = rawMaxColorLimit[1];
        colorMaxLimit.g = rawMaxColorLimit[2];
        colorMaxLimit.b = rawMaxColorLimit[3];
    }

    int colorReversedInt = colorReversed ? -1 : 1;

    ExColor color(colorBase, colorMinLimit, colorMaxLimit);
    color.r += (randInt(-colorScatter.r / 2, colorScatter.r / 2) - (int)(height * colorMultipler) * colorReversedInt) / heightMultipler;
    color.g += (randInt(-colorScatter.g / 2, colorScatter.g / 2) - (int)(height * colorMultipler) * colorReversedInt) / heightMultipler;
    color.b += (randInt(-colorScatter.b / 2, colorScatter.b / 2) - (int)(height * colorMultipler) * colorReversedInt) / heightMultipler;

    this->setColor(color.getColor());
}

Animation *MapTile::getAnimation() {
    return animation;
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

    else return nullptr;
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

    else return nullptr;
}

void MapTile::setDefaultColor() {
    this->setColorLua((int)defaultColor.r, (int)defaultColor.g, (int)defaultColor.b);
}

unsigned int MapTile::getIndex() {
    return index;
}

void MapTile::addHuman(Human *human) {
    if (std::find(humans.begin(), humans.end(), human) == std::end(humans))
        humans.emplace_back(human);
}

void MapTile::removeHuman(Human *human) {
    auto it = std::find(humans.begin(), humans.end(), human);
    if (it != std::end(humans))
        humans.erase(it);
}

std::vector<Human*>& MapTile::getHumans() {
    return humans;
}

sf::Vector2f MapTile::getCenterPosition() const {
    //sprite.getPosition().x + sprite.getGlobalBounds().width / 2,
    //sprite.getPosition().y + sprite.getGlobalBounds().height / 2 - 16);

    return sf::Vector2f(
            sprite.getPosition().x + sprite.getGlobalBounds().width / 2,
            sprite.getPosition().y + 16);
}

sf::Vector2f MapTile::getSurfaceCenter() const {
    return sf::Vector2f(
            sprite.getPosition().x + sprite.getGlobalBounds().width / 2,
            sprite.getPosition().y + 16);
}

sf::Color MapTile::getBaseColor() {
    return colorBase;
}
