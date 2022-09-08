#include "MapTile.h"
#include "../objects/MapObject.h"
#include "../Map.h"
#include "../objects/people/Human.h"

MapTile::MapTile(uint32_t index, RenderObjectProperties* properties,
    sf::Vector2f position, float height, float height_multiplier, Map* map)
    : MapRenderedObject(properties, position, map)
{
    this->index = index;
    this->heightMultipler = heightMultipler;
    this->setHeight(height);

    mapCoordsMin = mapCoordsMax = mapHandle->getMapCoordsFromIndex(index);

    // loadLuaValues
    colorMultipler = properties->ColorMultiplier;
    colorReversed = properties->ColorReversed;

    buildBlock = properties->Block;
    if (buildBlock)
    {
        state = State::Collision;
    }

    if (properties->HasAnimation)
    {
        synchronized = properties->HasExclusiveAnimation;
    }

    colorBase = properties->BaseColor;   
    sf::Color colorScatter = properties->ScatterColor;
    sf::Color colorMinLimit = properties->MinColor;
    sf::Color colorMaxLimit = properties->MaxColor;

    int colorReversedInt = colorReversed ? -1 : 1;

    ExColor color(colorBase, colorMinLimit, colorMaxLimit);
    color.r += (randInt(-colorScatter.r / 2, colorScatter.r / 2) - (int)(height * colorMultipler) * colorReversedInt) / heightMultipler;
    color.g += (randInt(-colorScatter.g / 2, colorScatter.g / 2) - (int)(height * colorMultipler) * colorReversedInt) / heightMultipler;
    color.b += (randInt(-colorScatter.b / 2, colorScatter.b / 2) - (int)(height * colorMultipler) * colorReversedInt) / heightMultipler;

    this->setColor(color.getColor());
    defaultColor = color.getColor();

    //

    if (properties->HasAnimation)
    {
        if (properties->SharedAnimation)
        {
            assert(0);
            animation = properties->SharedAnimation;
        }
        else
        {
            animation = new Animation(*properties->ExclusiveAnimation); // TODO(Arc) Is this being freed somewhere?
        }

        animation->addSprite(&sprite);
    }

    TileType = map->GetTileTypeIDFromString(type);
}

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

    TileType = mapHandle->GetTileTypeIDFromString(type);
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
    colorBase       = mapTile.colorBase;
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

MapTile::~MapTile() {
    if (animation != nullptr)
        animation->removeSprite(&sprite);
}

#if 0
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
    TileType = mapTile.TileType;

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
#endif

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

int MapTile::getHeight() {
    return height;
}

void MapTile::setHeight(float newHeight) {
    sprite.move(0, height);

    this->height = (int)newHeight;
    sprite.move(0, -height);
}

MapObject *MapTile::getObjectOnTile() {
    MapObject* result = mapHandle->getObject(ObjectStr);
    return result;
}

void MapTile::setObjectOnTile(MapObject *object) {
    //this->object = object;
    if (!object)
    {
        ObjectStr.clear();
    }
    else
    {
        ObjectStr = object->getUniqueId();
    }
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

    updateSeasonsState(data);
}

SeasonState* MapTile::loadSeasonState(sol::table& data, const std::string& type) {
    SeasonState* state = new SeasonState();

    sol::table anySeasonTable = data.get_or<sol::table>(type, sol::nil);

    if (anySeasonTable == sol::nil) {
        return nullptr;
    }

    state->customTextureName = anySeasonTable.get_or<std::string>("customTextureName", "");

    state->colorBase = getColorFromLua(anySeasonTable, "colorBase");
    sf::Color colorScatter = getColorFromLua(anySeasonTable, "colorVariation");
    sf::Color colorMinLimit = getColorFromLua(anySeasonTable, "colorMin", sf::Color::Black);
    sf::Color colorMaxLimit = getColorFromLua(anySeasonTable, "colorMax");

    int colorReversedInt = colorReversed ? -1 : 1;

    ExColor* color = new ExColor(state->colorBase, colorMinLimit, colorMaxLimit);
    color->r += (randInt(-colorScatter.r / 2, colorScatter.r / 2) - (int)(height * colorMultipler) * colorReversedInt) / heightMultipler;
    color->g += (randInt(-colorScatter.g / 2, colorScatter.g / 2) - (int)(height * colorMultipler) * colorReversedInt) / heightMultipler;
    color->b += (randInt(-colorScatter.b / 2, colorScatter.b / 2) - (int)(height * colorMultipler) * colorReversedInt) / heightMultipler;

    state->color = color;

    return state;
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
    this->setColor(defaultColor);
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
            sprite.getPosition().x + sprite.getGlobalBounds().width / 2 - sprite.getOrigin().x,
            sprite.getPosition().y + 16 - sprite.getOrigin().y);
}

sf::Vector2f MapTile::getSurfaceCenter() const {
    return sf::Vector2f(
            sprite.getPosition().x + sprite.getGlobalBounds().width / 2,
            sprite.getPosition().y + 16);
}

sf::Color MapTile::getBaseColor() {
    return colorBase;
}

void MapTile::Write(ByteStream* stream) const
{
    stream->WriteU8(TileType);
    stream->WriteI32(height);
}

int32_t MapTile::CanBuild()
{
    MapObject* object = getObjectOnTile();

    int32_t result =
        state == MapTile::NotCollision &&
        LastTimeVisited != FOG_TIMESTAMP_OBSCURED &&
        (!object || !object->getBuildBlock());
    return result;
}