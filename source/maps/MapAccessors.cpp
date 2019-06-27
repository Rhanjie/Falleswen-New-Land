#include "Map.h"
#include "../gui/hud/Hud.h"

/* ---------------- [MAP TILES] ---------------- */

/**
 * Get the map tile index from the given screen position (in px)
 * @param sf::Vector2f position
 * @return unsigned
 */
unsigned int Map::getTileIndex(sf::Vector2f position) {
    sf::Vector2i tiledPosition = Camera::getMapPosition(position);
    tiledPosition.x -= 1;

    return (unsigned int)(tiledPosition.y * this->getMapSize().x + tiledPosition.x);
}

/**
 * Get the map tile from the given screen position (in px)
 * @param sf::Vector2f position
 * @return MapTile*|nullptr
 */
MapTile* Map::getTile(sf::Vector2f position, bool inaccurate) {
    unsigned int index = this->getTileIndex(position);

    if (index >= tiles.size())
        return nullptr;

    MapTile& tile = tiles[index];

    sf::Vector2f fixedPos = position;
    if (tile.getSprite().getGlobalBounds().contains(position)) {
        if (inaccurate) {
            fixedPos.x -= tile.getSprite().getPosition().x;
            fixedPos.y -= tile.getSprite().getPosition().y;

            if (fixedPos.x + fixedPos.y * 2 >= 32 && fixedPos.x - fixedPos.y * 2 <= 32 &&
                fixedPos.y * 2 - fixedPos.x <= 32 && fixedPos.y * 2 + fixedPos.x <= 96) {
                return &tile;
            }
        }

        else return &tile;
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

/**
 * Change selected map tile
 * @param const std::string newId
 */
void Map::setChosenTile(const std::string newId) {
    if (chosenTiles[0] == nullptr)
        return;

    int index = this->getTileIndex(chosenTiles[0]->getPosition());
    if (index >= tiles.size())
        return;

    MapTile &tile = tiles[index];

    sf::Vector2f position;
    position.x = tile.getSprite().getPosition().x;
    position.y = tile.getSprite().getPosition().y;

    if (ResourceManager::getRawAttribute(tile.getType(), "positionDiffY") != sol::nil)
        position.y -= ResourceManager::getRawAttribute(tile.getType(), "positionDiffY").as<int>();

    if (ResourceManager::getRawAttribute(tile.getType(), "positionDiffX") != sol::nil)
        position.x -= ResourceManager::getRawAttribute(tile.getType(), "positionDiffX").as<int>();

    sol::table colors;
    sol::table colorsVar;
    int colorsInt[3];
    int colorsVarInt[3];

    if (ResourceManager::getRawAttribute(newId, "colorBase") != sol::nil) {
        colors = ResourceManager::getRawAttribute(newId, "colorBase").as<sol::table>();
        if (colors != sol::nil) {
            for (unsigned int i = 0; i < colors.size() && i < 3; i++) {
                colorsInt[i] = colors[i];
            }
        }
    }

    if (ResourceManager::getRawAttribute(newId, "colorVariation") != sol::nil) {
        colorsVar = ResourceManager::getRawAttribute(newId, "colorVariation").as<sol::table>();
        if (colorsVar != sol::nil) {
            for (unsigned int i = 0; i < colorsVar.size() && i < 3; i++) {
                colorsVarInt[i] = colorsVar[i];
            }
        }
    }

    if (ResourceManager::getRawAttribute(newId, "textureType") != sol::nil &&
        ResourceManager::getRawAttribute(newId, "textureType").as<std::string>() == "animation") {
        if (ResourceManager::getRawAttribute(newId, "synchronizedAnim") != sol::nil &&
            ResourceManager::getRawAttribute(newId, "synchronizedAnim").as<std::string>() == "true")
            tile = MapTile(newId, ResourceManager::getTexture(newId), position, this, colorsInt, colorsVarInt, true);

        else tile = MapTile(newId, ResourceManager::getTexture(newId), position, this, colorsInt, colorsVarInt, false);
    }

    else tile = MapTile(newId, ResourceManager::getTexture(newId), position, this, colorsInt, colorsVarInt, false);

    tile.setDefaultColor();
    needUpdate = true;
}

/**
 * Change map tile from the given index
 * @param const std::string newId
 * @param unsigned int index
 */
void Map::setTile(const std::string newId, unsigned int index) {
    if (index >= tiles.size())
        return;

    MapTile &tile = tiles[index];

    sf::Vector2f position;
    position.x = tile.getSprite().getPosition().x;
    position.y = tile.getSprite().getPosition().y;

    if (ResourceManager::getRawAttribute(tile.getType(), "positionDiffY") != sol::nil)
        position.y -= ResourceManager::getRawAttribute(tile.getType(), "positionDiffY").as<int>();

    if (ResourceManager::getRawAttribute(tile.getType(), "positionDiffX") != sol::nil)
        position.x -= ResourceManager::getRawAttribute(tile.getType(), "positionDiffX").as<int>();

    sol::table colors;
    sol::table colorsVar;
    int colorsInt[3];
    int colorsVarInt[3];

    if (ResourceManager::getRawAttribute(newId, "colorBase") != sol::nil) {
        colors = ResourceManager::getRawAttribute(newId, "colorBase").as<sol::table>();
        if (colors != sol::nil) {
            for (unsigned int i = 0; i < colors.size(); i++) {
                if (i >= 3) break;

                colorsInt[i] = colors[i];
            }
        }
    }

    if (ResourceManager::getRawAttribute(newId, "colorVariation") != sol::nil) {
        colorsVar = ResourceManager::getRawAttribute(newId, "colorVariation").as<sol::table>();
        if (colorsVar != sol::nil) {
            for (unsigned int i = 0; i < colorsVar.size(); i++) {
                if (i >= 3) break;

                colorsVarInt[i] = colorsVar[i];
            }
        }
    }

    if (ResourceManager::getRawAttribute(newId, "textureType") != sol::nil &&
        ResourceManager::getRawAttribute(newId, "textureType").as<std::string>() == "animation") {
        if (ResourceManager::getRawAttribute(newId, "synchronizedAnim") != sol::nil &&
            ResourceManager::getRawAttribute(newId, "synchronizedAnim").as<std::string>() == "true")
            tiles[index] = MapTile(newId, ResourceManager::getTexture(newId), position, this, colorsInt, colorsVarInt, true);

        else tiles[index] = MapTile(newId, ResourceManager::getTexture(newId), position, this, colorsInt, colorsVarInt, false);
    }

    else tiles[index] = MapTile(newId, ResourceManager::getTexture(newId), position, this, colorsInt, colorsVarInt, false);

    tiles[index].setDefaultColor();
    needUpdate = true;
}

std::vector<MapTile*> *Map::getChosenTiles() {
    return &chosenTiles;
}

MapTile* Map::getLowestTile() {
    return chosenTiles.back();
}

/* ---------------- [MAP OBJECTS] ---------------- */

/**
 * Get the map object id from the given screen position
 * @param sf::Vector2f position
 * @return std::string
 */
std::string Map::getObjectId(sf::Vector2f position) {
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
 * Get the map object from the given screen position
 * @param sf::Vector2f position
 * @return MapObject*
 */
MapObject *Map::getObject(sf::Vector2f position) {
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
MapObject *Map::getVisibleObject(sf::Vector2f position) {
    if (needUpdate)
        return nullptr;

    for(auto object = drawable.rbegin(); object != drawable.rend(); object++) {
        if (*object == nullptr || dynamic_cast<Human*>(*object) != nullptr)
            continue;

        if ((*object)->getSprite().getGlobalBounds().contains(position)) {
            sf::Image image = (*object)->getSprite().getTexture()->copyToImage();
            sf::FloatRect rect = (*object)->getSprite().getLocalBounds();

            if ((unsigned int)(position.x - (*object)->getPosition().x) <= rect.width - 1 &&
                (unsigned int)(position.y - (*object)->getPosition().y) <= rect.height - 1) {
                sf::Color color = image.getPixel(
                        (unsigned int) (position.x - (*object)->getPosition().x),
                        (unsigned int) (position.y - (*object)->getPosition().y));

                if (color.a != 0)
                    return *object;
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
    for(auto &tile : chosenTiles) {
        if (tile == nullptr || tile->getBuildBlock())
            return nullptr;
    }

    sf::Vector2f position = this->getLowestTile()->getPosition();
    position.x += Map::TILE_WIDTH / 2.0f;
    position.y += Map::TILE_HEIGHT / 2.0f;

    if (ResourceManager::getRawAttribute(this->getLowestTile()->getType(), "positionDiffY") != sol::nil)
        position.y -= ResourceManager::getRawAttribute(this->getLowestTile()->getType(), "positionDiffY").as<int>();

    if (ResourceManager::getRawAttribute(this->getLowestTile()->getType(), "positionDiffX") != sol::nil)
        position.x -= ResourceManager::getRawAttribute(this->getLowestTile()->getType(), "positionDiffX").as<int>();

    for (auto &tile : chosenTiles) {
        MapObject* object = tile->getObjectOnTile();

        if (object != nullptr) {
            objects.erase(object->getUniqueId());
            needUpdate = true;
        }

        tile->setObjectOnTile(nullptr);
    }

    std::string uniqueId = newId + std::to_string(objectIndex++);
    this->choiceGoodObjectType(newId, uniqueId, position, chosenTiles, &owner);

    return objects.find(uniqueId)->second;
}

MapObject *Map::setObjectOnPosition(const std::string &newId, PlayerData &owner, sf::Vector2f position) {
    MapTile* tile = this->getTile(position);

    if (tile == nullptr)
        return nullptr;

    if (ResourceManager::getRawAttribute(tile->getType(), "positionDiffY") != sol::nil)
        position.y -= ResourceManager::getRawAttribute(tile->getType(), "positionDiffY").as<int>();

    if (ResourceManager::getRawAttribute(tile->getType(), "positionDiffX") != sol::nil)
        position.x -= ResourceManager::getRawAttribute(tile->getType(), "positionDiffX").as<int>();

    //TODO: Change getHeight() method
    position.y -= tile->getHeight() * 3;

    MapObject* object = tile->getObjectOnTile();
    if (object != nullptr) {
        objects.erase(object->getUniqueId());

        tile->setObjectOnTile(nullptr);
        needUpdate = true;
    }

    std::vector<MapTile*>tiles;
    tiles.emplace_back(tile);

    std::string uniqueId = newId + std::to_string(objectIndex++);
    this->choiceGoodObjectType(newId, uniqueId, position, tiles, &owner);

    return objects.find(uniqueId)->second;
}

/**
 * Remove the selected map object
 */
void Map::removeSelectedObject() {
    for(auto &tileUnderObject : chosenObject->getTilesUnder())
        tileUnderObject->setObjectOnTile(nullptr);

    std::string id = chosenObject->getUniqueId();
    delete objects[id];
    objects.erase(id);

    chosenObject = nullptr;
    needUpdate = true;
}

/**
 * Remove the map object from the given id
 */
void Map::removeObject(const std::string &id) {
    if (objects.find(id) != objects.end()) {
        for(int i = 0; i < objects[id]->getTilesUnder().size(); i++)
            objects[id]->getTilesUnder()[i]->setObjectOnTile(nullptr);

        delete objects[id];
        objects.erase(id);

        //TODO: Add object above to the deleting list;
        drawable.clear();

        needUpdate = true;
    }
}

MapObject *Map::getChosenObject() {
    return chosenObject;
}

void Map::setChosenObject(MapObject *object) {
    chosenObject = object;
}

/* ---------------- [OTHER] ---------------- */

/**
 * Get the reference to the MapInteraction object that can manipulating map
 * @return MapInteraction&
 */
MapInteraction &Map::getInteraction() {
    return mapInteraction;
}

sf::Vector2i Map::getMapSize() {
    return sf::Vector2i(sizeX, sizeY);
}

PlayerData *Map::getPlayer() {
    return player;
}

Hud *Map::getHud() {
    return hud;
}