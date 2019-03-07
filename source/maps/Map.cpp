#include "Map.h"
#include "../gui/hud/Hud.h"

/**
 * Loading map assets
 */

Map::Map(const std::string& size, const std::string& type, const std::string& numOfResources, PlayerData* player, Hud* hud)
    : mapInteraction(this)
    , player(player)
    , hud(hud) {

    this->setOptions(size, type, numOfResources);
}

void Map::setOptions(const std::string &size, const std::string &type, const std::string& numOfResources) {
    this->size = size;                      //SMALL, MEDIUM, BIG, HUGE
    this->type = type;                      //CONTINENTS, LAKES, ISLANDS, ARCHIPELAGO
    this->numOfResources = numOfResources;  //LITTLE, MEDIUM, HIGH

    if      (this->size == "SMALL")     sizeX = sizeY = 35;
    else if (this->size == "MEDIUM")    sizeX = sizeY = 80;
    else if (this->size == "BIG")       sizeX = sizeY = 150;
    else if (this->size == "HUGE")      sizeX = sizeY = 300;

    else {
        Logger::error("Unknown map size");
        sizeX = sizeY = 35;
    }

    /** [RESET ZONE] **/
    drawable.clear();
    chosenTiles.clear();
    chosenObject = nullptr;

    needUpdate = true;
    mapInteraction.setChosenObject("");
    player->reset();

    this->generate();
    this->sortObjects();
}

/**
 * Updating the map
 * @param view
 */
void Map::update(sf::Vector2f mousePosition, sf::View &view) {
    hud->setStatement("");
    mapInteraction.selectTileAndObject(this, mousePosition);

    for (auto &tile : tiles) {
        if (isObjectVisible(tile.getPosition()))
            tile.update();
    }
    for (auto &detail : details) {
        if (isObjectVisible(detail.getPosition()))
            detail.update();
    }
    //TODO: Optimize
    for (auto &sprite : objects) {
        (sprite.second)->update();
    }

    // we can store pointer to sf::View inside the Map class instead of this variables
    viewableArea = view.getCenter();
    viewableAreaSize = view.getSize();

    if (clock.getElapsedTime() >= sf::seconds(0.05) || needUpdate) {
        if (needUpdate)
            needUpdate = false;

        drawable.clear();
        for (auto &object : objects) {
            if (this->isObjectVisible((object.second)->getPosition(), (object.second)->getSize())) {
                drawable.emplace_back(object.second);
            }
        }

        //TODO: Add getHumans() method
        for (auto &human : player->humans) {
            if (this->isObjectVisible((human.second)->getPosition(), (human.second)->getSize())) {
                drawable.emplace_back(human.second);
            }
        }

        this->sortObjects();
        clock.restart();
    }
}

/**
 * Displaying the map
 * @param sf::RenderWindow window
 */
void Map::render(sf::RenderWindow &window) {
    for (auto &tile : tiles) {
        if (isObjectVisible(tile.getPosition()))
            window.draw(tile);
    }

    for (auto &detail : details) {
        if (isObjectVisible(detail.getPosition()))
            window.draw(detail);
    }

    for (auto &object : drawable) {
        if (object != nullptr)
            window.draw(*object);
    }

    window.draw(mapInteraction.getChosenObject());
}

/**
 * Check if object is visible
 * @param sf::Vector2i objPos
 * @return true|false
 */
bool Map::isObjectVisible(sf::Vector2f objPos, sf::Vector2i objSize) {
    return (objPos.x >= viewableArea.x - viewableAreaSize.x/2 - objSize.x - 100 &&
            objPos.x <= viewableArea.x + viewableAreaSize.x/2 + 100 &&
            objPos.y >= viewableArea.y - viewableAreaSize.y/2 - objSize.y - 100 &&
            objPos.y <= viewableArea.y + viewableAreaSize.y/2 + 100);
}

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

            if (color != sf::Color(0, 0, 0, 0))
                return object->first;
        }
    }

    return "notFound";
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

            if (color != sf::Color(255, 255, 255, 0))
                return object->second;
        }
    }

    return nullptr;
}

MapObject *Map::getVisibleObject(sf::Vector2f position) {
    if (needUpdate == true)
        return nullptr;

    for(auto object = drawable.rbegin(); object != drawable.rend(); object++) {
        if (*object == nullptr || dynamic_cast<Human*>(*object) != nullptr)
            continue;

        if ((*object)->getSprite().getGlobalBounds().contains(position)) {
            sf::Image image = (*object)->getSprite().getTexture()->copyToImage();
            sf::Color color = image.getPixel(
                    (unsigned int)(position.x - (*object)->getPosition().x),
                    (unsigned int)(position.y - (*object)->getPosition().y));

            if (color.a != 0)
                return *object;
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
 * Set the new map object
 * @param const std::string &id
 * @param PlayerData& owner
 * @return MapObject*
 */
MapObject* Map::setObject(const std::string &newId, PlayerData& owner) {
    for(auto &tile : chosenTiles) {
        if (tile == nullptr || tile->getBuildBlock())
            return nullptr;
    }

    sf::Vector2f position = sf::Vector2f(this->getLowestTile()->getPosition());
    position.x += Map::TILE_WIDTH / 2.0f;
    position.y += Map::TILE_HEIGHT / 2.0f;

    if (ResourceManager::getRawAttribute(this->getLowestTile()->getType(), "positionDiffY") != sol::nil)
        position.y -= ResourceManager::getRawAttribute(this->getLowestTile()->getType(), "positionDiffY").as<int>();

    if (ResourceManager::getRawAttribute(this->getLowestTile()->getType(), "positionDiffX") != sol::nil)
        position.x -= ResourceManager::getRawAttribute(this->getLowestTile()->getType(), "positionDiffX").as<int>();

    for(unsigned int i = 0; i < chosenTiles.size(); i++) {
        MapObject* object = chosenTiles[i]->getObjectOnTile();

        if (object != nullptr) {
            objects.erase(object->getUniqueId());
            needUpdate = true;
        }

        chosenTiles[i]->setObjectOnTile(nullptr);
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
 * @return MapObject*
 */
void Map::removeSelectedObject() {
    for(unsigned int i = 0; i < chosenObject->getTilesUnder().size(); i++)
        chosenObject->getTilesUnder()[i]->setObjectOnTile(nullptr);

    std::string id = chosenObject->getUniqueId();
    delete objects[id];
    objects.erase(id);

    chosenObject = nullptr;
    needUpdate = true;
}

/**
 * Remove the map object from the given id
 * @return MapObject*
 */
void Map::removeObject(const std::string &id) {
    if (objects.find(id) != objects.end()) {
        for(int i = 0; i < objects[id]->getTilesUnder().size(); i++)
            objects[id]->getTilesUnder()[i]->setObjectOnTile(nullptr);

        delete objects[id];
        objects.erase(id);

        needUpdate = true;
    }
}

/**
 * Choice the map object type from the given arguments
 * @param const std::string& typeId
 * @param const std::string& uniqueId
 * @param sf::Vector2f position
 * @param std::vector<MapTile*> &tilesUnder
 * @param PlayerData* owner
 */
void Map::choiceGoodObjectType(const std::string& typeId, const std::string& uniqueId, sf::Vector2f position, std::vector<MapTile*> &tilesUnder, PlayerData* owner) {
    if (owner != nullptr &&
        ResourceManager::getRawAttribute(typeId, "objectType") != sol::nil &&
        ResourceManager::getRawAttribute(typeId, "objectType").as<std::string>() == "building") {

        this->choiceGoodBuildingType(typeId, uniqueId, position, tilesUnder, owner);
    }

    else if (ResourceManager::getRawAttribute(typeId, "textureType") != sol::nil) {
        if (ResourceManager::getRawAttribute(typeId, "textureType").as<std::string>() == "animation") {
            if (ResourceManager::getRawAttribute(typeId, "synchronizedAnim") != sol::nil &&
                ResourceManager::getRawAttribute(typeId, "synchronizedAnim").as<std::string>() == "true") {
                objects.insert(std::make_pair(uniqueId, new MapObjectAnimated(typeId, uniqueId,
                        ResourceManager::getTexture(typeId), position, this, tilesUnder, true, true)));
            }

            else objects.insert(std::make_pair(uniqueId, new MapObjectAnimated(typeId, uniqueId,
                    ResourceManager::getTexture(typeId), position, this, tilesUnder)));
        }

        else if (ResourceManager::getRawAttribute(typeId, "textureType").as<std::string>() == "multi") {
            objects.insert(std::make_pair(uniqueId, new MapGrowablePlant(typeId, uniqueId,
                    ResourceManager::getTexture(typeId), position, this, tilesUnder, 10)));
        }
    }

    else objects.insert(std::make_pair(uniqueId, new MapObject(typeId, uniqueId,
            ResourceManager::getTexture(typeId), position, this, tilesUnder)));
}

/**
 * Choice the map building type from the given arguments
 * @param const std::string& typeId
 * @param const std::string& uniqueId
 * @param sf::Vector2f position
 * @param std::vector<MapTile*> &tilesUnder
 * @param PlayerData* owner
 */
void Map::choiceGoodBuildingType(const std::string& typeId, const std::string& uniqueId, sf::Vector2f position, std::vector<MapTile*> &tilesUnder, PlayerData* owner) {
    if (owner != nullptr) {
        if (typeId == "cityHall")
            objects.insert(std::make_pair(uniqueId, new MapCityHall(typeId, uniqueId,
                    ResourceManager::getTexture(typeId), position, this, tilesUnder, owner)));

        else if (typeId == "house")
            objects.insert(std::make_pair(uniqueId, new MapHouse(typeId, uniqueId,
                    ResourceManager::getTexture(typeId), position, this, tilesUnder, owner)));

        else if (typeId == "woodCamp")
            objects.insert(std::make_pair(uniqueId, new MapWoodCamp(typeId, uniqueId,
                    ResourceManager::getTexture(typeId), position, this, tilesUnder, owner)));

        else if (typeId == "farm")
            objects.insert(std::make_pair(uniqueId, new MapFarm(typeId, uniqueId,
                    ResourceManager::getTexture(typeId), position, this, tilesUnder, owner)));
    }
}

/**
 * Sort all visible objects on the map (only visible)
 */
void Map::sortObjects() {
    std::sort(drawable.begin(), drawable.end(), MapObject::isHigherThanFirst);
}

/**
 * Get the reference to the MapInteraction object that can manipulating map
 * @return MapInteraction&
 */
MapInteraction &Map::getInteraction() {
    return mapInteraction;
}

/**
 * Method to handle player's action on the map
 */
void Map::interact(PlayerData& owner) {
    hud->setTargetInfo("", "");

    std::string name = "";
    MapObject* object = nullptr;

    if (mapInteraction.getChosenID().empty()) {
        if (chosenObject != nullptr) {
            auto building = dynamic_cast<MapBuilding*>(chosenObject);
            if ( building != nullptr) {
                 hud->setTargetInfo(building->getName(), building->getFullDesc(), building);
            }

            else hud->setTargetInfo(chosenObject->getType(), "");
        }

        else if(chosenTiles[0] != nullptr)
            hud->setTargetInfo(chosenTiles[0]->getType(), "");
    }

    //TODO: Improve deleting objects
    else if (mapInteraction.getChosenID() == "delete") {
        if (chosenObject != nullptr && chosenObject->getType() != "cityHall") {
            for (auto tileUnder : chosenObject->getTilesUnder()) {
                if (tileUnder != nullptr) {
                    auto tilePosition = Camera::getMapPosition(sf::Vector2f(tileUnder->getPosition()));

                    hud->getMinimap().clearPixel(tilePosition.x, tilePosition.y, tileUnder->getType());
                }
            }

            auto building = dynamic_cast<MapBuilding*>(chosenObject);
            if ( building != nullptr)
                 owner.deleteBuilding(building);

            this->removeSelectedObject();
        }
    }

    else if ((object = mapInteraction.buildObject(owner)) != nullptr){
        auto building = dynamic_cast<MapBuilding*>(object);

        for (auto tileUnder : chosenTiles) {
            if (tileUnder != nullptr) {
                auto tilePosition = Camera::getMapPosition(sf::Vector2f(tileUnder->getPosition()));

                if (building != nullptr)
                     hud->getMinimap().setPixel(tilePosition.x, tilePosition.y, owner.getColor());
                else hud->getMinimap().setPixel(tilePosition.x, tilePosition.y, sf::Color::Green);
            }
        }

        if(building != nullptr) {
            if(mapInteraction.getChosenID() == "cityHall" && owner.getCityHall() == nullptr) {
                hud->unlockBuildings();

                mapInteraction.setChosenObject("");
            }

            owner.registerBuilding(building);
        }
    }
}

MapTile* Map::getLowestTile() {
    return (*(chosenTiles.end() - 1));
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

std::vector<MapTile*> *Map::getChosenTiles() {
    return &chosenTiles;
}

MapObject *Map::getChosenObject() {
    return chosenObject;
}

void Map::setChosenObject(MapObject *object) {
    chosenObject = object;
}