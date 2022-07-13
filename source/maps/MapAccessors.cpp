#include "Map.h"
#include "../gui/hud/Hud.h"
#include "../players/Player.h"

#include "../utilities/utilities.h"
#include "../utilities/TileIterator.h"
#include "../systems/SeasonsManager.h"

/* ---------------- [MAP TILES] ---------------- */

/**
 * Get the map tile index from the given screen position (in px)
 * @param sf::Vector2f position
 * @return unsigned int
 */
unsigned int Map::getTileIndex(sf::Vector2f position) {
    sf::Vector2i tiledPosition = Camera::getMapPosition(position);
    tiledPosition.x -= 1;

    int index = (tiledPosition.y * this->getMapSize().x + tiledPosition.x);

    index = toRange(index, 0, (int)(tiles.size() - 1));

    if (&tiles[index] == nullptr) {
        return -1;
    }

    float height = tiles[index].getHeight();
    position.x += height / 2;
    position.y += height;

    tiledPosition = Camera::getMapPosition(position);
    tiledPosition.x -= 1;

    index = (tiledPosition.y * this->getMapSize().x + tiledPosition.x);
    index = toRange(index, 0, (int)(tiles.size() - 1));

    return (unsigned int)index;
}

sf::Vector2i Map::getTileIndex2D(sf::Vector2f position)
{
    sf::Vector2i result = getMapCoordsFromIndex(getTileIndex(position));
    return result;
}

sf::IntRect Map::getBounds(void)
{
    sf::IntRect result(sf::Vector2i(0, 0), getMapSize());
    return result;
}

/**
 * Get the map tile from the given screen position (in px)
 * @param sf::Vector2f position
 * @return MapTile*|nullptr
 */
MapTile* Map::getTile(sf::Vector2f position, CheckType checkType) { //TODO: Deprecated
    for (int i = lastIndex; i >= firstIndex; i--) {
        if (this->ifTileIsOnThePos(position, &tiles[i], checkType))
            return &tiles[i];
    }

    return nullptr;
}

/**
 * Get the map tile from the given index
 * @param unsigned int index
 * @return MapTile*|nullptr
 */
MapTile* Map::getTile(unsigned int index) {
    if (index < tiles.size() - 1)
        return &tiles[index];

    return nullptr;
}

bool Map::ifTileIsOnThePos(sf::Vector2f position, MapTile *tile, CheckType checkType) {
    if (tile != nullptr && tile->getSprite().getGlobalBounds().contains(position)) {
        switch(checkType) {
            case RECT:
                return true;

            case WHOLE: {
                sf::Image image = tile->getSprite().getTexture()->copyToImage();

                sf::Vector2i tileCoords = Map::getMapCoordsFromIndex(tile->getIndex());
                if (tileCoords.x > sizeX || tileCoords.y > sizeY) {
                    return false;
                }

                sf::Color color = image.getPixel(
                        (unsigned int) (position.x - tile->getPosition().x),
                        (unsigned int) (position.y - tile->getPosition().y));

                return ((int) color.a != 0);
            }

            case SURFACE: {
                sf::Vector2f fixedPos = position;
                fixedPos.x -= tile->getSprite().getPosition().x;
                fixedPos.y -= tile->getSprite().getPosition().y;

                return (fixedPos.x + fixedPos.y * 2 >= 32 &&
                        fixedPos.x - fixedPos.y * 2 <= 32 &&
                        fixedPos.y * 2 - fixedPos.x <= 32 &&
                        fixedPos.y * 2 + fixedPos.x <= 96);
            }
        }
    }

    return false;
}

/**
 * Change selected map tile
 * @param const std::string newId
 */
/*void Map::setChosenTile(const std::string newId) {
    if (chosenTiles[0] == nullptr)
        return;

    int index = this->getTileIndex(chosenTiles[0]->getPosition());
    if (index >= tiles.size())
        return;

    MapTile &tile = tiles[index];

    sf::Vector2f position;
    position.x = tile.getSprite().getPosition().x;
    position.y = tile.getSprite().getPosition().y;

    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();
    if (lua[tile.getType()] != sol::nil) {
        sol::table data = lua[tile.getType()];

        if (data["positionDiffY"] != sol::nil)
            position.y -= (int)data["positionDiffY"];

        if (data["positionDiffY"] != sol::nil)
            position.x -= (int)data["positionDiffX"];
    }

    sol::table colors;
    sol::table colorsVar;
    int colorsInt[3];
    int colorsVarInt[3];

    if (lua[newId] != sol::nil) {
        sol::table data = lua[newId];

        if (data["colorBase"] != sol::nil) {
            colors = data["colorBase"];

            if (colors != sol::nil) {
                for (unsigned int i = 0; i < colors.size() && i < 3; i++) {
                    colorsInt[i] = colors[i + 1];
                }
            }
        }

        if (data["colorVariation"] != sol::nil) {
            colorsVar = data["colorVariation"];

            if (colorsVar != sol::nil) {
                for (unsigned int i = 0; i < colorsVar.size() && i < 3; i++) {
                    colorsVarInt[i] = colorsVar[i + 1];
                }
            }
        }

        bool isSynchronized = false;
        if (data["textureType"] != sol::nil && data["textureType"] == (const char *)"animation") {
            if (data["synchronizedAnim"] != sol::nil)
                isSynchronized = data["synchronizedAnim"];
        }

        tile = MapTile(index, newId, ResourceManager::getTexture(newId), position, this, colorsInt, colorsVarInt, isSynchronized);
        tile.saveCurrentColor();
    }
}*/

/**
 * Change map tile from the given index
 * @param const std::string newId
 * @param unsigned int index
 */
/*void Map::setTile(const std::string newId, unsigned int index) {
    if (index >= tiles.size())
        return;

    MapTile &tile = tiles[index];

    sf::Vector2f position;
    position.x = tile.getSprite().getPosition().x;
    position.y = tile.getSprite().getPosition().y;

    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();
    if (lua[tile.getType()] != sol::nil) {
        sol::table data = lua[tile.getType()];

        if (data["positionDiffY"] != sol::nil)
            position.y -= (int)data["positionDiffY"];

        if (data["positionDiffY"] != sol::nil)
            position.x -= (int)data["positionDiffX"];
    }

    sol::table colors;
    sol::table colorsVar;
    int colorsInt[3];
    int colorsVarInt[3];

    if (lua[newId] != sol::nil) {
        sol::table data = lua[newId];

        if (data["colorBase"] != sol::nil) {
            colors = data["colorBase"];

            if (colors != sol::nil) {
                for (unsigned int i = 0; i < colors.size() && i < 3; i++) {
                    colorsInt[i] = colors[i + 1];
                }
            }
        }

        if (data["colorVariation"] != sol::nil) {
            colorsVar = data["colorVariation"];

            if (colorsVar != sol::nil) {
                for (unsigned int i = 0; i < colorsVar.size() && i < 3; i++) {
                    colorsVarInt[i] = colorsVar[i + 1];
                }
            }
        }

        bool isSynchronized = false;
        if (data["textureType"] != sol::nil && data["textureType"] == (const char *)"animation") {
            if (data["synchronizedAnim"] != sol::nil)
                isSynchronized = data["synchronizedAnim"];
        }

        tiles[index] = MapTile(index, newId, ResourceManager::getTexture(newId), position, this, colorsInt, colorsVarInt, isSynchronized);
        tiles[index].saveCurrentColor();
    }
}*/

/* ---------------- [MAP OBJECTS] ---------------- */

/**
 * Get the map object id from the given screen position
 * @param sf::Vector2f position
 * @return std::string
 */
std::string Map::getObjectIdFromAll(sf::Vector2f position) {
    for(auto object = objects.rbegin(); object != objects.rend(); object++) {
        if ((object->second)->getSprite().getGlobalBounds().contains(position)) {
            sf::Image image = (object->second)->getSprite().getTexture()->copyToImage();
            sf::Color color = image.getPixel(
                    (unsigned int)(position.x - (object->second)->getPosition().x),
                    (unsigned int)(position.y - (object->second)->getPosition().y));

            if (color.a != 0)
                return object->first;
        }
    }

    return "";
}

/**
 * Get the map object id from the given screen position
 * @param sf::Vector2f position
 * @return std::string
 */
std::string Map::getObjectId(sf::Vector2f position) {
    /*for(auto object = drawable.rbegin(); object != drawable.rend(); object++) {
        if ((*object)->getSprite().getGlobalBounds().contains(position)) {
            sf::Image image = (*object)->getSprite().getTexture()->copyToImage();
            sf::Color color = image.getPixel(
                    (unsigned int)(position.x - (*object)->getPosition().x),
                    (unsigned int)(position.y - (*object)->getPosition().y));

            if (color.a != 0)
                return (*object)->getUniqueId();
        }
    }*/

    return "";
}

/**
 * Get the map object from the given screen position
 * @param sf::Vector2f position
 * @return MapObject*
 */
MapObject *Map::getObjectFromAll(sf::Vector2f position) {
    for(auto object = objects.rbegin(); object != objects.rend(); object++) {
        if (object->second == nullptr)
            continue;

        if ((object->second)->getSprite().getGlobalBounds().contains(position)) {
            sf::Image image = (object->second)->getSprite().getTexture()->copyToImage();
            sf::Color color = image.getPixel(
                    (unsigned int)(position.x - (object->second)->getPosition().x),
                    (unsigned int)(position.y - (object->second)->getPosition().y));

            if (color.a != 0)
                return object->second;
        }
    }

    return nullptr;
}

/**
 * Get only the visible and sorted map object from the given screen position
 * @param sf::Vector2f position
 * @return MapObject*
 */
MapObject *Map::getObject(sf::Vector2f position) {
    for (int i = lastIndex; i >= firstIndex; i--) {
        MapObject* object = tiles[i].getObjectOnTile();

        if (object == nullptr)
            continue;

        sf::Vector2i tileCoords = Map::getMapCoordsFromIndex(tiles[i].getIndex());
        if (tileCoords.x > sizeX || tileCoords.y > sizeY) {
            return nullptr;
        }

        sf::Vector2f objectPosition = object->getPosition();
        if (this->isObjectVisible(objectPosition)) {
            if (object->getSprite().getGlobalBounds().contains(position)) {
                sf::Image image = object->getSprite().getTexture()->copyToImage();
                sf::FloatRect rect = object->getSprite().getLocalBounds();

                if ((unsigned int) (position.x - object->getPosition().x) <= rect.width - 1 &&
                    (unsigned int) (position.y - object->getPosition().y) <= rect.height - 1) {
                    sf::Color color = image.getPixel(
                            (unsigned int) (position.x - object->getPosition().x),
                            (unsigned int) (position.y - object->getPosition().y));

                    if (color.a != 0)
                        return object;
                }
            }
        }
    }

    return nullptr;
}

/**
 * Get the map object from the given id
 * @param const std::string &id
 * @return MapObject*
 */
MapObject *Map::getObject(const std::string &id) {
    auto foundObject = objects.find(id);

    return (foundObject != objects.end()) ? foundObject->second : nullptr;
}

/**
 * Set the new map object on chosen tile
 * @param const std::string &id
 * @param PlayerData& owner
 * @return MapObject*
 */
MapObject* Map::setObject(const std::string &newId, PlayerData& owner) {
    for(auto &tile : *owner.getChosenTiles()) {
        if (tile == nullptr || tile->getBuildBlock())
            return nullptr;
    }

    if (owner.getLowestTile() == nullptr) {
        return nullptr;
    }

    sf::Vector2f position = owner.getLowestTile()->getSurfaceCenter();

    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();
    std::string lowestTileType = owner.getLowestTile()->getType();

    if (lua[lowestTileType] != sol::nil) {
        sol::table data = lua[lowestTileType];

        if (data["positionDiffY"] != sol::nil)
            position.y -= (int)data["positionDiffY"];

        if (data["positionDiffY"] != sol::nil)
            position.x -= (int)data["positionDiffX"];
    }

    float averageHeight = 0;
    for (auto &tile : *owner.getChosenTiles()) {
        MapObject* object = tile->getObjectOnTile();

        if (object != nullptr) {
            if (object == owner.getChosenObject())
                owner.setChosenObject(nullptr);

            std::string temp = object->getUniqueId();
            objects.erase(temp);
            delete object;
        }

        tile->setObjectOnTile(nullptr);

        averageHeight += tile->getHeight();
    }

    position.y += owner.getLowestTile()->getHeight();

    averageHeight /= owner.getChosenTiles()->size();
    for (auto &tile : *owner.getChosenTiles()) {
        tile->setHeight(averageHeight);
    }

    position.y -= averageHeight;

    std::string uniqueId = newId + std::to_string(objectIndex++);
    this->choiceGoodObjectType(newId, uniqueId, position, *owner.getChosenTiles(), &owner);

    for (auto& tile : *owner.getChosenTiles()) {
        auto tilePosition = this->getMapCoordsFromIndex(tile->getIndex());

        if (tile->LastTimeVisited == FOG_TIMESTAMP_PERMANENT) {
            hud->getMinimap().clearPixel(tilePosition.x, tilePosition.y, tile);
        }
    }

    return objects.find(uniqueId)->second;
}

MapObject *Map::setObjectOnPosition(const std::string &newId, PlayerData &owner, sf::Vector2f position) {
    MapTile* tile = this->getTile(position, Map::WHOLE);

    if (tile == nullptr)
        return nullptr;

    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();
    std::string tileType = tile->getType();

    if (lua[tileType] != sol::nil) {
        sol::table data = lua[tileType];

        if (data["positionDiffY"] != sol::nil)
            position.y -= (int)data["positionDiffY"];

        if (data["positionDiffY"] != sol::nil)
            position.x -= (int)data["positionDiffX"];
    }

    MapObject* object = tile->getObjectOnTile();
    if (object != nullptr) {
        objects.erase(object->getUniqueId());

        tile->setObjectOnTile(nullptr);
    }

    std::vector<MapTile*>tilesContainer;
    tilesContainer.emplace_back(tile);

    auto tilePosition = this->getMapCoordsFromIndex(tile->getIndex());

    std::string uniqueId = newId + std::to_string(objectIndex++);
    this->choiceGoodObjectType(newId, uniqueId, position, tilesContainer, &owner);

    if (tile->LastTimeVisited == FOG_TIMESTAMP_PERMANENT) {
        hud->getMinimap().clearPixel(tilePosition.x, tilePosition.y, tile);
    }

    return objects.find(uniqueId)->second;
}

MapObject *Map::setObjectOnTiledPosition(const std::string &newId, PlayerData &owner, sf::Vector2i tiledPosition) {
    MapTile* tile = this->getTile(this->getIndexFromMapCoords(tiledPosition));

    sf::Vector2f position = tile->getSurfaceCenter();

    if (tile == nullptr)
        return nullptr;

    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();
    std::string tileType = tile->getType();

    if (lua[tileType] != sol::nil) {
        sol::table data = lua[tileType];

        if (data["positionDiffY"] != sol::nil)
            position.y -= (int)data["positionDiffY"];

        if (data["positionDiffY"] != sol::nil)
            position.x -= (int)data["positionDiffX"];
    }

    MapObject* object = tile->getObjectOnTile();
    if (object != nullptr) {
        objects.erase(object->getUniqueId());

        tile->setObjectOnTile(nullptr);
    }

    std::vector<MapTile*>tilesContainer;
    tilesContainer.emplace_back(tile);

    auto tilePosition = this->getMapCoordsFromIndex(tile->getIndex());

    std::string uniqueId = newId + std::to_string(objectIndex++);
    this->choiceGoodObjectType(newId, uniqueId, position, tilesContainer, &owner);

    if (tile->LastTimeVisited == FOG_TIMESTAMP_PERMANENT) {
        hud->getMinimap().clearPixel(tilePosition.x, tilePosition.y, tile);
    }

    return objects.find(uniqueId)->second;
}

MapObject* Map::PlaceObject(const std::string& type, std::string ID, int32_t tile_index, Player &player)
{
    MapObject* result = 0;

    MapTile* tile = getTile(tile_index);
    if (tile)
    {
        sf::Vector2f position = tile->getSurfaceCenter();
        // Read positionDiff from Lua
        {
            sol::state& Lua = *ResourceManager::getInstance().getLuaHandle();
            std::string tile_type = tile->getType();
            if (Lua[tile_type] != sol::nil)
            {
                sol::table table = Lua[tile_type];
                position -= sf::Vector2f(table.get_or("positionDiffX", 0.0f),
                    table.get_or("positionDiffY", 0.0f));
            }
        }

        // Remove already existing object from the tile, if there's any
        {
            MapObject* object = tile->getObjectOnTile();
            if (object)
            {
                objects.erase(object->getUniqueId()); //TODO: Potential pointer leak?
                tile->setObjectOnTile(0);
            }
        }

        // Create the object
        {
            ExTexture& texture = ResourceManager::getTexture(type);
            std::vector<MapTile*>tiles_under_the_object;
            tiles_under_the_object.emplace_back(tile);

            std::string class_type;

            // Read objectType from Lua
            {
                sol::state& Lua = *ResourceManager::getInstance().getLuaHandle();
                if (Lua[type] != sol::nil)
                {
                    sol::table table = (Lua[type]);
                    class_type = table.get<std::string>("objectType");
                }
            }
            //

            if (class_type == "building")
            {
                result = new MapBuilding(type, ID, texture,
                    position, this, tiles_under_the_object, &player);
            }
            else
            if (class_type == "plant")
            {
                result = new MapGrowablePlant(type, ID, texture,
                    position, this, tiles_under_the_object);
            }
            else
            {
                result = new MapObject(type, ID, texture,
                    position, this, tiles_under_the_object);
            }

            result = objects.emplace(ID, result).first->second;
        }

        if (!result)
        {
            printf("Couldn't place the object (%s) at %f, %f\n",
                ID.c_str(), position.x, position.y);
        }
    }

    return result;
}

/**
 * Remove the map object from the given id
 * @param const std::string &id
 */
void Map::removeObject(const std::string &id) {
    Minimap& minimap = hud->getMinimap();

    if (objects.find(id) != objects.end()) {
        for (MapTile* tile : objects[id]->getTilesUnder()) {
            tile->setObjectOnTile(nullptr);
            tile->setDefaultColor();

            auto tilePosition = this->getMapCoordsFromIndex(tile->getIndex());
            minimap.clearPixel(tilePosition.x, tilePosition.y, tile);
        }

        delete objects[id];
        objects.erase(id);
    }
}

/* ---------------- [OTHER] ---------------- */

sf::Vector2i Map::getMapSize() {
    return sf::Vector2i(sizeX, sizeY);
}

Hud *Map::getHud() {
    return hud;
}

sf::Vector2i Map::getMapCoordsFromIndex(unsigned int index) {
    return sf::Vector2i(
            index % this->getMapSize().x,
            index / this->getMapSize().x);
}

unsigned int Map::getIndexFromMapCoords(sf::Vector2i position) {
    return (unsigned int) (position.x + this->getMapSize().x * position.y);
}

int Map::getFirstVisibleTileIndex() {
    return firstIndex;
}
int Map::getLastVisibleTileIndex() {
    return lastIndex;
}

uint8_t Map::GetTileTypeIDFromString(const std::string& type)
{
    uint8_t result = 0;
    auto it = TileTypeTable.find(type);
    if (it == TileTypeTable.end())
    {
        result = TileTypeTable.emplace(type, NextTileTypeID++).first->second;
    }
    else
    {
        result = it->second;
    }
    return result;
}

SeasonsManager* Map::getSeasonsManager() {
    return &seasonsManager;
}

struct PropertyCache
{
    sol::state* Lua;
    std::vector<Animation>AnimationCache;
    std::map<std::string, RenderObjectProperties>Properties;
    
    int32_t LoadPropertiesForType(const std::string& type_name);
};

static sf::Color ReadColorProperty(const sol::table& table, const char* name, sf::Color default_result = sf::Color::White)
{
    sf::Color result = default_result;

    sol::table array = table.get_or<sol::table>(name, sol::nil);
    if (array != sol::nil && array.size() >= 3)
    {
        result.r = array[1];
        result.g = array[2];
        result.b = array[3];

        if (array.size() >= 4)
        {
            result.a = array[4];
        }
    }

    return result;
}

int32_t PropertyCache::LoadPropertiesForType(const std::string &type_name)
{
    int32_t result = true;
    const std::string& name = type_name;
    RenderObjectProperties* properties = &Properties[name];
    properties->TypeName = name;
    properties->Texture = &ResourceManager::getTexture(name);

    // Load MultiSprite
    if (properties->Texture->getType() == "multi")
    {
        properties->MultiSprite = &ResourceManager::getMultiSprite(name);
    }

    if (((*Lua)[name] != sol::nil))
    {
        sol::table table = (*Lua)[name];

        // Stuff from MapTile::LoadLuaValues()
        properties->ColorMultiplier = table.get_or("colorHeightMultipler", 0.0f);
        properties->ColorReversed = table.get_or("colorReversed", false);
        properties->Block = table.get_or("buildBlock", false);

        if (table.get_or<std::string>("textureType", "") ==
            "animation")
        {
            properties->HasAnimation = true;
            properties->HasExclusiveAnimation = table.get_or("synchronizedAnim", false);
        }

        properties->BaseColor = ReadColorProperty(table, "colorBase");
        properties->ScatterColor = ReadColorProperty(table, "colorVariation");
        properties->MaxColor = ReadColorProperty(table, "colorMin", sf::Color::Black);
        properties->MinColor = ReadColorProperty(table, "colorMax");

        // Stuff from MapRenderObject::LoadLuaValues()
        if ((name != "shadow"))
        {
            properties->PositionDiff.x = table.get_or("positionDiffX", 0);
            properties->PositionDiff.y = table.get_or("positionDiffX", 0);
        }

        // load animation (if there's any)
        if (properties->HasAnimation)
        {
            if (properties->HasExclusiveAnimation)
            {
                Animation* animation = &AnimationCache.emplace_back(*properties->Texture);
                animation->loadAnimationsFromLua(name);
                properties->ExclusiveAnimation = animation;
            }
            else
            {
                properties->SharedAnimation = &ResourceManager::getSyncAnimation(name);
            }
        }
    }
    else
    {
        result = 0;
        printf("Lua - Couldn't find requested tile/map object type: %s\n",
            name.c_str());
    }
    return result;
}

void Map::PushTile(const std::string& type, const sf::Vector2f& position, int32_t height, float height_multiplier)
{
    MapTile* tile = &tiles.emplace_back(tiles.size(), type,
        ResourceManager::getTexture(type), position,
        this, (float)height, height_multiplier);
    sf::Color color = tile->getBaseColor();
    if (type == "water")
    {      
        int32_t value = (height * 220) + randInt(-2, 2);
        color = sf::Color(
            color.r - 150 - value,
            color.g - 100 - value,
            color.b - 100 - value, color.a);
    }
    tile->setColor(color);
}

void Map::Clear(void)
{
    for (auto tile : tiles)
    {
        tile.setObjectOnTile(nullptr);
    }

    tiles.clear();

    for (auto object : objects)
    {
        delete object.second;
    }
    
    objects.clear();


    firstIndex = 0;
    lastIndex = 0;
}

float DotProduct(sf::Vector2f A, sf::Vector2f B)
{
    float result = A.x * B.x + A.y * B.y;
    return result;
}

sf::Vector2i Map::GetMapIndex2i(sf::Vector2f position)
{
    sf::Vector2i result = getMapCoordsFromIndex(getTileIndex(position));
    return result;
}

MapTile* Map::GetTile(sf::Vector2i position)
{
    MapTile* result = getTile(getIndexFromMapCoords(position));
    return result;
}

// TODO move to utilities


static int32_t IsPointInsideACircle2i(sf::Vector2i point, sf::Vector2i mid, int32_t radius)
{
    int32_t result = Distance((sf::Vector2f)mid,
        sf::Vector2f((float)point.x, (float)point.y)) < (float)radius;
    return result;
}

static sf::Vector2i V2i_s(int32_t scalar)
{
    sf::Vector2i result(scalar, scalar);
    return result;
}
//


inline void Map::UpdateTimestampForTile(int32_t* mask, MapTile *row, int32_t x, int32_t y, int32_t offset)
{
    if (*(mask + offset))
    {
        int32_t index = ((y * sizeX) + x) + offset;
        MapTile* tile = (tiles.data() + index);
        if (tile->LastTimeVisited != FOG_TIMESTAMP_PERMANENT)
        {
            tile->LastTimeVisited = Timestamp;
        }
    }
}

#include <algorithm>

#ifdef _MSC_VER 
#include <intrin.h>
struct Vector128
{
    __m128 X;
    __m128 Y;

    inline void mm_load_ps1(float x, float y);
};

inline void Vector128::mm_load_ps1(float x, float y)
{
    X = _mm_load_ps1(&x);
    Y = _mm_load_ps1(&y);
}
#endif

void Map::RevealFog(const sf::Vector2f& position, float range)
{
#ifdef _MSC_VER
    sf::Vector2i center = GetMapIndex2i(position);

    sf::Vector2i min(center - V2i_s((int32_t)range));
    sf::Vector2i max(center + V2i_s((int32_t)range));

    // clamp to map's edges
    min.x = std::max(min.x, 0);
    min.y = std::max(min.y, 0);
    max.x = std::min(max.x, sizeX);
    max.y = std::min(max.y, sizeY);

    MapTile* tile_data = tiles.data();
    __m128 radius = _mm_load_ps1(&range);

    Vector128 A, B, C; 
    A.mm_load_ps1((float)center.x, (float)center.y);
    
    for (int32_t y = min.y; y <= max.y; y++)
    {
        float y_float = (float)y;
        B.Y = _mm_load_ps1(&y_float);

        for (int32_t x = min.x; x <= max.x; x += 4)
        {
            float values[4] = {
                float(x + 0),
                float(x + 1),
                float(x + 2),
                float(x + 3)};

            B.X = _mm_load_ps(values);
            
            // B - A

            C.X = _mm_sub_ps(B.X, A.X);
            C.Y = _mm_sub_ps(B.Y, A.Y);

            // sqrtf(dot())
            __m128 dot = _mm_sqrt_ps(_mm_add_ps(
                _mm_mul_ps(C.X, C.X), _mm_mul_ps(C.Y, C.Y)));
            
            // cmp
            dot = _mm_cmple_ps(dot, radius);

            int32_t mask[4];
            _mm_store_ps((float *)mask, dot);

            UpdateTimestampForTile(mask, 0, x, y, 0);
            UpdateTimestampForTile(mask, 0, x, y, 2);
            UpdateTimestampForTile(mask, 0, x, y, 1);
            UpdateTimestampForTile(mask, 0, x, y, 3);
        }
    }
#else
    for (TileIterator it =
        TileIterator(GetMapIndex2i(position), range, getBounds());
        it.Valid;
        it.Advance())
    {
        if (it.InsideRadius())
        {
            MapTile* tile = GetTile(it.At);
            if (tile)
            {
                if (tile->LastTimeVisited != FOG_TIMESTAMP_PERMANENT)
                {
                    tile->LastTimeVisited = Timestamp;

                    // Save data into LastKnowObjectState
                    MapObjectFoWState state = {};

                    MapObject* object = tile->getObjectOnTile();
                    if (object)
                    {
                        state.Sprite = object->getSprite();
                        state.Valid = true;
                        // state.Health = object->getHealth();
                    }

                    tile->LastKnownMapObjectState = state;
                }
            }
        }
    }
#endif
}

void Map::Read(ByteStream* stream, Player &player)
{
    Clear();

    // Properties
    sizeX = stream->ReadI32();
    sizeY = stream->ReadI32();

    // Tile ID Table
    std::map<uint8_t, std::string>tile_types;
    {
        std::string value;
        int32_t entry_count = stream->ReadI32();
        for (int32_t index = 0; index < entry_count; index++)
        {
            stream->ReadString(value);
            uint8_t key = stream->ReadU8();
            tile_types[key] = value;
        }
    }

    // Tile Data

    {
        {
            int32_t tile_count = stream->ReadI32();
            assert(sizeY * sizeX == tile_count);
            tiles.reserve(tile_count);
        }

        for (int32_t y = 0; y < sizeY; y++)
        {
            for (int32_t x = 0; x < sizeX; x++)
            {
                uint8_t index = stream->ReadU8();
                assert(tile_types.find(index) != tile_types.end());
                const std::string& type = tile_types[index];
                uint8_t height = stream->ReadI32();

                PushTile(
                    type,
                    Camera::getIsoPosition(sf::Vector2i(x, y)),
                    height,
                    0.0f
                );
            }
        }

        lastIndex = tiles.size() - 1;
    }

    // Objects
    {
        int32_t object_count = stream->ReadI32();
        for (int32_t index = 0; index < object_count; index++)
        {
            std::string ID;
            stream->ReadString(ID);
            std::string type;
            stream->ReadString(type);
            int32_t tile_index = stream->ReadI32();

            PlaceObject(type, ID, tile_index, player);
        }
    }

}

void Map::Write(ByteStream* stream) const
{
    // Properties
    stream->WriteI32(sizeX);
    stream->WriteI32(sizeY);

    // Tile ID Table
    stream->WriteI32(TileTypeTable.size());
    for (auto it : TileTypeTable)
    {
        stream->WriteString(it.first);
        stream->WriteU8(it.second);
    }

    // Tiles
    stream->WriteI32(tiles.size());
    for (int32_t index = 0; index < tiles.size(); index++)
    {
        const MapTile* tile = tiles.data() + index;
        tile->Write(stream);
    }

    // Map Objects
    {
        stream->WriteI32(objects.size());

        for (auto it : objects)
        {
            MapObject* object = it.second;
            stream->WriteString(it.first);
            stream->WriteString(object->getType());
            stream->WriteI32(object->getLowestTile()->getIndex());
        }
    }
}


void Map::ClearFog(int32_t color)
{
    MapTile* data = tiles.data();
    for (int32_t index = 0; index < tiles.size(); index++)
    {
        MapTile* tile = data + index;
        tile->LastTimeVisited = color;
    }
}

void Map::ClearPermanentFog(int32_t color)
{
    MapTile* data = tiles.data();
    for (int32_t index = 0; index < tiles.size(); index++)
    {
        MapTile* tile = data + index;
        if (tile->LastTimeVisited == FOG_TIMESTAMP_PERMANENT)
        {
            tile->LastTimeVisited = color;
        }
    }
}

void Map::RevealFogPermanent(const sf::Vector2f& position, int32_t range) {
    auto minimap = hud->getMinimap();

    for (TileIterator it = TileIterator(GetMapIndex2i(position), range, getBounds()); it.Valid; it.Advance()) {
        if (it.InsideRadius()) {
            MapTile* tile = GetTile(it.At);
            if (tile) {
                tile->LastTimeVisited = FOG_TIMESTAMP_PERMANENT;

                auto tilePosition = this->getMapCoordsFromIndex(tile->getIndex());
                hud->getMinimap().clearPixel(tilePosition.x, tilePosition.y, tile);
            }
        }
    }
}

void Map::UpdateVisibilityGrid(void)
{
    sf::Clock clock;

    // TODO some room for optimizations here:
    // clearing the entire map most likely isn't needed.
    // Some area around the removed building based on
    // it's visibility range and a clearly defined maximum possible
    // range should suffice.

    ClearPermanentFog(Timestamp);

    std::vector<std::string>&buildings = Owner->GetBuildings();
    std::string* data = buildings.data();
    for (int32_t index = 0; index < buildings.size(); index++)
    {
        std::string* ID = data + index;
        MapBuilding* building = (MapBuilding *)getObject(*ID);
        if (building && !building->IsRemoved())
        {
            RevealFogPermanent(building->getCenterPosition(), 20);
        }
    }

    Logger::getInstance().info("Map: visibility grid updated in " +
        std::to_string(clock.getElapsedTime().asSeconds()) + "s");
}

void Map::ChangeSnowDistributionSeed(int32_t seed)
{
    srand(seed);
    SnowDistributionMap.resize(sizeX * sizeY);
    for (int32_t index = 0;
        index < SnowDistributionMap.size();
        index++)
    {
        float* value = SnowDistributionMap.data() + index;
        *value = ((float)rand() / (float)RAND_MAX);
    }

    Logger::info("Map: Snow distribution seed has changed (" + std::to_string(seed) + ")");
}

void Map::FlattenTerrain(sf::Vector2i at, int32_t range)
{
    const float step_height = 20.0f;

    //
    for (TileIterator it(at, range, getBounds());
        it.Valid;
        it.Advance())
    {
        if (it.InsideRadius())
        {
            MapTile* tile = GetTile(it.At);
            if (tile != nullptr)
            {
                float oldHeight = tile->getHeight();
                tile->setHeight(0.0f);

                UpdateObjectPositions(tile, oldHeight);
            }
        }
    }

    //

    for (int32_t step = 1; step <= 16; step++)
    {
        for (TileIterator it(at, range + step, getBounds());
            it.Valid;
            it.Advance())
        {
            if (it.OnCircumference())
            {
                MapTile* tile = GetTile(it.At);
                if (tile)
                {
                    float new_height = step_height * (float)step;
                    if (tile->getHeight() > new_height)
                    {
                        float heightDifference = tile->getHeight() - new_height;

                        tile->setHeight(new_height);

                        UpdateObjectPositions(tile, heightDifference);
                    }
                }
            }
        }
    }
    //
}

void Map::UpdateObjectPositions(MapTile* tile, float oldHeight) {
    //TODO: Add height paramether for objects

    MapObject* object = tile->getObjectOnTile();
    if (object != nullptr) {
        if (object->getTilesUnder().size() > 1) {
            for (MapTile* tile : object->getTilesUnder()) {
                tile->setHeight(0.0f);
            }

            sf::Vector2f newPosition = object->getPosition();
            newPosition.y += oldHeight;

            object->setPosition(newPosition);

            return;
        }

        sf::Vector2f newPosition = object->getLowestTile()->getSurfaceCenter();
        object->setPosition(newPosition);
    }
}