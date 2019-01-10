#include "Map.h"
#include "../gui/hud/Hud.h"

/**
 * Loading map assets
 */
Map::Map(const std::string& size, const std::string& type, const std::string& numOfResources, PlayerData* player, Hud* hud)
    : mapInteraction(this)
    , player(player)
    , hud(hud) {

    this->setMapElementsID();
    this->setOptions(size, type, numOfResources);
}

void Map::setOptions(const std::string &size, const std::string &type, const std::string& numOfResources) {
    this->size = size;                      //SMALL, MEDIUM, BIG, HUGE
    this->type = type;                      //CONTINENTS, LAKES, ISLANDS, ARCHIPELAGO
    this->numOfResources = numOfResources;  //LITTLE, MEDIUM, HIGH

    if (this->size == "SMALL")          sizeX = sizeY = 35;
    else if (this->size == "MEDIUM")    sizeX = sizeY = 80;
    else if (this->size == "BIG")       sizeX = sizeY = 150;
    else if (this->size == "HUGE")      sizeX = sizeY = 300;

    else {
        Logger::error("Unknown map size");
        sizeX = sizeY = 35;
    }

    this->generate();
    this->generatePlants();
    this->sortObjects();
}

/**
 * Updating the map
 * @param view
 */
void Map::update(sf::Vector2f mousePosition, sf::View &view) {
    hud->setStatement("");
    mapInteraction.selectTileAndObject(this, mousePosition);

    for (auto &sprite : tiles) {
        sprite.update();
    }
    for (auto &sprite : details) {
        sprite.update();
    }
    for (auto &sprite : objects) {
        (sprite.second).update();
    }

    // we can store pointer to sf::View inside the Map class instead of this variables
    viewableArea = view.getCenter();
    viewableAreaSize = view.getSize();

    if (clock.getElapsedTime() >= sf::seconds(0.05)) {
        /*for (auto &drawableOne : drawable)
            drawableOne = nullptr;*/

        drawable.clear();
        for (auto &object : objects) {
            if (this->isObjectVisible((object.second).getPosition(), (object.second).getSize())) {
                drawable.emplace_back(&object.second);
            }
        }

        //TODO: Add getHumans() method
        for (auto &human : player->humans) {
            if (this->isObjectVisible((human.second)->getPosition(), (human.second)->getSize())) {
                drawable.emplace_back(&*human.second);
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
    return (objPos.x >= viewableArea.x - viewableAreaSize.x/2 - objSize.x - 300 &&
            objPos.x <= viewableArea.x + viewableAreaSize.x/2 + 300 &&
            objPos.y >= viewableArea.y - viewableAreaSize.y/2 - objSize.y - 300 &&
            objPos.y <= viewableArea.y + viewableAreaSize.y/2 + 300);
}

std::string Map::getTerrainType(const std::string& type) {
    return terrainType[type];
}

/**
 * Get the map tile from the given screen position (in px)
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
MapTile* Map::getTile(sf::Vector2f position) {
    unsigned int index = this->getTileIndex(position);

    if (index >= tiles.size())
        return nullptr;

    MapTile& tile = tiles[index];

    sf::Vector2f fixedPos = position;
    if (tile.getSprite().getGlobalBounds().contains(position)) {
        fixedPos.x -= tile.getSprite().getPosition().x;
        fixedPos.y -= tile.getSprite().getPosition().y;

        if (fixedPos.x + fixedPos.y * 2 >= 32 && fixedPos.x - fixedPos.y * 2 <= 32 &&
            fixedPos.y * 2 - fixedPos.x <= 32 && fixedPos.y * 2 + fixedPos.x <= 96) {
            return &tile;
        }
    }

    return nullptr;
}

MapTile* Map::getTile(unsigned int index) {
    if (index < tiles.size() - 1)
        return &tiles[index];

    return nullptr;
}

/**
 * Change ID and texture of the selected map tile
 * @param std::vector<MapTile*>::iterator it
 * @param int newId
 */

void Map::setTile(const std::string newId) {
    if (chosenTiles[0] == nullptr)
        return;

    int index = this->getTileIndex(chosenTiles[0]->getPosition());
    if (index >= tiles.size())
        return;

    MapTile &tile = tiles[index];

    sf::Vector2f position;
    position.x = tile.getSprite().getPosition().x;
    position.y = tile.getSprite().getPosition().y;

    if (ResourceManager::getRawAttribute(tile.getId(), "positionDiffY") != sol::nil)
        position.y -= ResourceManager::getRawAttribute(tile.getId(), "positionDiffY").as<int>();

    if (ResourceManager::getRawAttribute(tile.getId(), "positionDiffX") != sol::nil)
        position.x -= ResourceManager::getRawAttribute(tile.getId(), "positionDiffX").as<int>();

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
            tile = MapTileAnimated(newId, ResourceManager::getTexture(newId), position, colorsInt, colorsVarInt, true);

        else tile = MapTileAnimated(newId, ResourceManager::getTexture(newId), position, colorsInt, colorsVarInt, false);
    }

    else tile = MapTile(newId, ResourceManager::getTexture(newId), position, colorsInt, colorsVarInt);

    tile.setDefaultColor();
}

void Map::setTile(const std::string newId, unsigned int index) {
    if (index >= tiles.size())
        return;

    MapTile &tile = tiles[index];

    sf::Vector2f position;
    position.x = tile.getSprite().getPosition().x;
    position.y = tile.getSprite().getPosition().y;

    if (ResourceManager::getRawAttribute(tile.getId(), "positionDiffY") != sol::nil)
        position.y -= ResourceManager::getRawAttribute(tile.getId(), "positionDiffY").as<int>();

    if (ResourceManager::getRawAttribute(tile.getId(), "positionDiffX") != sol::nil)
        position.x -= ResourceManager::getRawAttribute(tile.getId(), "positionDiffX").as<int>();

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
            tiles[index] = MapTileAnimated(newId, ResourceManager::getTexture(newId), position, colorsInt, colorsVarInt, true);

        else tiles[index] = MapTileAnimated(newId, ResourceManager::getTexture(newId), position, colorsInt, colorsVarInt, false);
    }

    else tiles[index] = MapTile(newId, ResourceManager::getTexture(newId), position, colorsInt, colorsVarInt);

    tiles[index].setDefaultColor();
}

std::string Map::getObjectId(sf::Vector2f position) {
    for(auto object = objects.rbegin(); object != objects.rend(); object++) {
        if ((object->second).getSprite().getGlobalBounds().contains(position)) {
            sf::Image image = (object->second).getSprite().getTexture()->copyToImage();
            sf::Color color = image.getPixel(
                    (unsigned int)(position.x - (object->second).getPosition().x),
                    (unsigned int)(position.y - (object->second).getPosition().y));

            if (color != sf::Color(0, 0, 0, 0))
                return (object->first);
        }
    }

    return "notFound";
}

MapPlant *Map::getObject(sf::Vector2f position) {
    for(auto object = objects.rbegin(); object != objects.rend(); object++) {
        if ((object->second).getSprite().getGlobalBounds().contains(position)) {
            sf::Image image = (object->second).getSprite().getTexture()->copyToImage();
            sf::Color color = image.getPixel(
                    (unsigned int)(position.x - (object->second).getPosition().x),
                    (unsigned int)(position.y - (object->second).getPosition().y));

            if (color != sf::Color(0, 0, 0, 0))
                return &object->second;
        }
    }

    return nullptr;
}

MapPlant *Map::getObject(const std::string &id) {
    //return (objects.find(id) != objects.end()) ? &objects[id] : nullptr;

    auto foundObject = objects.find(id);
    if (foundObject != objects.end())
        return &foundObject->second;

    else return nullptr;
}

MapPlant* Map::setObject(const std::string &newId, PlayerData& owner) {
    for(auto &tile : chosenTiles) {
        if (tile == nullptr || tile->getBuildBlock())
            return nullptr;
    }

    sf::Vector2f position = sf::Vector2f(this->getLowestTile()->getPosition());

    position.x += Map::TILE_WIDTH / 2.0f;
    position.y += Map::TILE_HEIGHT / 2.0f;

    if (ResourceManager::getRawAttribute(this->getLowestTile()->getId(), "positionDiffY") != sol::nil)
        position.y -= ResourceManager::getRawAttribute(this->getLowestTile()->getId(), "positionDiffY").as<int>();

    if (ResourceManager::getRawAttribute(this->getLowestTile()->getId(), "positionDiffX") != sol::nil)
        position.x -= ResourceManager::getRawAttribute(this->getLowestTile()->getId(), "positionDiffX").as<int>();

    for(unsigned int i = 0; i < chosenTiles.size(); i++) {
        std::string objectId = chosenTiles[i]->getObjectIdOnTile();

        if (!objectId.empty()) {
            if (this->getObject(objectId) != nullptr) {
                objects.erase(objectId);
            }

            chosenTiles[i]->setObjectIdOnTile("");
        }
    }

    this->choiceGoodObjectType(newId, position, chosenTiles, &owner);

    return &objects.find(newId)->second;
}

void Map::removeObject(PlayerData &owner) {
    for(unsigned int i = 0; i < chosenObject->getTilesUnder().size(); i++) {
        std::string objectId = chosenTiles[i]->getObjectIdOnTile();

        if (!objectId.empty()) {
            if (this->getObject(objectId) != nullptr) {
                objects.erase(objectId);
            }

            chosenTiles[i]->setObjectIdOnTile("");
        }
    }

    /*auto objectIt = objects.end();
    for(unsigned int i = 0; i < chosenObject->getTilesUnder().size(); i++) {
        if (chosenObject->getTilesUnder()[i] != nullptr) {
            if (chosenObject->getTilesUnder()[i]->getObjectOnTile() != nullptr) {
                objectIt = getObjectIterator(chosenObject->getTilesUnder()[i]->getObjectOnTile());
                chosenObject->getTilesUnder()[i]->setObjectOnTile(nullptr);

                if (objectIt != objects.end())
                    objects.erase(objectIt);
            }
        }
    }*/

    chosenObject = nullptr;
}

/*void Map::removeObject(Map::ObjectIterator& iterator) {
    for(int i = 0; i < (iterator)->getTilesUnder().size(); i++) {
        if ((*iterator)->getTilesUnder()[i] != nullptr) {
            if ((*iterator)->getTilesUnder()[i]->getObjectOnTile() != nullptr) {
                (*iterator)->getTilesUnder()[i]->setObjectOnTile(nullptr);
            }
        }
    }

    if (iterator != objects.end())
        objects.erase(iterator);
}*/

void Map::choiceGoodObjectType(std::string id, sf::Vector2f position, std::vector<MapTile*> tilesUnder, PlayerData* owner) {
    //std::string uniqueId = id + std::to_string(int(position.y)) + std::to_string(int(position.x));
    std::string uniqueId = id + std::to_string(int(position.y * sizeX + position.x));
    ///std::cout << uniqueId << std::endl;

    if (owner != nullptr &&
        ResourceManager::getRawAttribute(id, "objectType") != sol::nil &&
        ResourceManager::getRawAttribute(id, "objectType").as<std::string>() == "building") {

        this->choiceGoodBuildingType(id, position, tilesUnder, owner);
    }

    else
    if (ResourceManager::getRawAttribute(id, "textureType") != sol::nil &&
        ResourceManager::getRawAttribute(id, "textureType").as<std::string>() == "animation") {
        if (ResourceManager::getRawAttribute(id, "synchronizedAnim") != sol::nil &&
            ResourceManager::getRawAttribute(id, "synchronizedAnim").as<std::string>() == "true") {
            objects.insert(std::make_pair(uniqueId, MapPlantAnimated(id, ResourceManager::getTexture(id), position, tilesUnder, true)));
         }

        else objects.insert(std::make_pair(uniqueId, MapPlantAnimated(id, ResourceManager::getTexture(id), position, tilesUnder, false)));

    }

    else objects.insert(std::make_pair(uniqueId, MapPlant(id, ResourceManager::getTexture(id), position, tilesUnder)));
}

void Map::choiceGoodBuildingType(std::string id, sf::Vector2f position, std::vector<MapTile*> tilesUnder, PlayerData* owner) {
    std::string uniqueId = id + std::to_string(position.y * sizeX + position.x);
    if (owner != nullptr) {
        if (id == "cityHall")
            objects.insert(std::make_pair(uniqueId, MapCityHall(id, ResourceManager::getTexture(id), position, tilesUnder, owner)));

        else if (id == "house")
            objects.insert(std::make_pair(uniqueId, MapHouse(id, ResourceManager::getTexture(id), position, tilesUnder, owner)));

        else if (id == "woodCamp")
            objects.insert(std::make_pair(uniqueId, MapHouse(id, ResourceManager::getTexture(id), position, tilesUnder, owner)));
    }
}

void Map::sortObjects() {
    //TODO: Need optimization
    //std::sort(objects.begin(), objects.end(), MapPlant::isHigherThanFirst);
    ///std::sort(drawable.begin(), drawable.end(), MapRenderedObject::isHigherThanFirst);
}

MapInteraction &Map::getInteraction() {
    return mapInteraction;
}

void Map::interact(PlayerData& owner) {
    hud->setTargetInfo("", "");

    std::string name = "";
    MapPlant* object = nullptr;

    if (mapInteraction.getChosenID().empty()) {
        if (chosenObject != nullptr) {
            auto building = dynamic_cast<MapBuilding*>(chosenObject);
            if ( building != nullptr) {
                 hud->setTargetInfo(building->getName(), building->getDesc(), building);
            }

            else hud->setTargetInfo(chosenObject->getId(), "");
        }

        else if(chosenTiles[0] != nullptr)
            hud->setTargetInfo(chosenTiles[0]->getId(), "");
    }

    //TODO: Improve deleting objects
    else if (mapInteraction.getChosenID() == "delete") {
        if (chosenObject != nullptr && chosenObject->getId() != "cityHall") {
            for (auto tileUnder : chosenObject->getTilesUnder()) {
                if (tileUnder != nullptr) {
                    auto tilePosition = Camera::getMapPosition(sf::Vector2f(tileUnder->getPosition()));

                    hud->getMinimap().clearPixel(tilePosition.x, tilePosition.y, tileUnder->getId());
                }
            }

            auto building = dynamic_cast<MapBuilding*>(chosenObject);
            if ( building != nullptr)
                 owner.deleteBuilding(building);

            this->removeObject(owner);
            delete chosenObject;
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

void Map::setMapElementsID() {
    //Tiles
    terrainType["GRASS"] = "grass";
    terrainType["SAND"] = "sand";
    terrainType["DIRT"] = "dirt";
    terrainType["WATER"] = "water";

    //Plants
    plantsType["BUSH_SMALL"] = "smallBush";
    plantsType["BUSH_SMALL_FRUIT"] = "fruitSmallBush";
    plantsType["BUSH"] = "bush";
    plantsType["BUSH_FRUIT"] = "fruitBush";
    plantsType["TREE"] = "tree";
    plantsType["FLOWERS1"] = "flowers1";
    plantsType["FLOWERS2"] = "flowers2";
    plantsType["FLOWERS3"] = "flowers3";
    plantsType["FLOWERS4"] = "flowers4";

    buildingsType["CITY_HALL"] = "cityHall";
}