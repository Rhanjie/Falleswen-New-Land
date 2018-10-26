#include "Map.h"
#include "../gui/hud/Hud.h"

/**
 * Loading map assets
 */
Map::Map(/*sf::View* view*/)
    : mapInteraction(this){
    //TODO: Load data from options container

    //Map size: SMALL, MEDIUM, BIG, HUGE
    std::string mapSize = "MEDIUM";

    //Terrain type: CONTINENTS, LAKES, ISLANDS, ARCHIPELAGO
    //(PL) "Stały ląd, Kraina jezior, Kraj wyspiarski, Archipelag wysp"
    std::string typeOfTerrain = "ISLANDS";

    //Resources amount: LITTLE, MEDIUM, HIGH
    std::string numOfResources = "HIGH";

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

    //Map Size
    if (mapSize == "SMALL") sizeX = sizeY = 35;
    else if (mapSize == "MEDIUM") sizeX = sizeY = 80;
    else if (mapSize == "BIG") sizeX = sizeY = 150;
    else if (mapSize == "HUGE") sizeX = sizeY = 300;
    else {
        Logger::error("Unknown map size");
        sizeX = sizeY = 35;
    }

    generate(mapSize, typeOfTerrain);
    generatePlants(numOfResources);
    sortObjects();
}

/**
 * Updating the map
 * @param view
 */
void Map::update(sf::Vector2f mousePosition, sf::View &view) {
    mapInteraction.selectTileAndObject(this, mousePosition);

    for (auto sprite : tiles) {
        sprite->update();
    }
    for (auto sprite : details) {
        sprite->update();
    }
    for (auto sprite : objects) {
        sprite->update();
    }

    // we can store pointer to sf::View inside the Map class instead of this variables
    viewableArea = view.getCenter();
    viewableAreaSize = view.getSize();
}

/**
 * Displaying the map
 * @param sf::RenderWindow window
 */
void Map::render(sf::RenderWindow &window) {
    for (auto sprite : tiles) {
        if (isObjectVisible(sprite->getPosition()))
            sprite->render(window);
    }

    for (auto sprite : details) {
        if (isObjectVisible(sprite->getPosition()))
            sprite->render(window);
    }

    for (auto sprite : objects) {
        if (isObjectVisible(sprite->getPosition(), sf::Vector2i(
                (int)sprite->getSprite().getGlobalBounds().width  / 2,
                (int)sprite->getSprite().getGlobalBounds().height / 2)))
            sprite->render(window);
    }

    window.draw(mapInteraction.getChosenObject());
}

/**
 * Check if object is visible
 * @param sf::Vector2i objPos
 * @return true|false
 */
bool Map::isObjectVisible(sf::Vector2i objPos, sf::Vector2i objSize) {
    return (objPos.x >= viewableArea.x - viewableAreaSize.x/2 - objSize.x - 100 &&
            objPos.x <= viewableArea.x + viewableAreaSize.x/2 &&
            objPos.y >= viewableArea.y - viewableAreaSize.y/2 - objSize.y - 100 &&
            objPos.y <= viewableArea.y + viewableAreaSize.y/2);
}

/**
 * Get the map tile from the given screen position (in px)
 * @param sf::Vector2f position
 * @return MapTile*|nullptr
 */
MapTile* Map::getTile(sf::Vector2f position) {
    sf::Vector2f fixedPos;

    for (MapTile *tile : tiles) {
        fixedPos = position;

        if (tile->getSprite().getGlobalBounds().contains(position)) {
            fixedPos.x -= tile->getSprite().getPosition().x;
            fixedPos.y -= tile->getSprite().getPosition().y;

            if (fixedPos.x + fixedPos.y * 2 >= 32 && fixedPos.x - fixedPos.y * 2 <= 32 &&
                fixedPos.y * 2 - fixedPos.x <= 32 && fixedPos.y * 2 + fixedPos.x <= 96) {
                return tile;
            }
        }
    }

    return nullptr;
}

/**
 * Get the map tiles iterator from the given screen position (in px)
 * @param MapTile* tile
 * @return std::vector<MapTile*>::iterator
 */
std::vector<MapTile*>::iterator Map::getTileIterator(MapTile* tile) {
    for(auto iterator = tiles.begin(); iterator != tiles.end(); iterator++) {
        if(*iterator == tile)
            return iterator;
    }

    return tiles.end();
}

/**
 * Change ID and texture of the selected map tile
 * @param std::vector<MapTile*>::iterator it
 * @param int newId
 */

void Map::setTile(std::string newId) {
    //TODO: Not tested yet

    int posDiff;
    float x = 0;
    float y = 0;

    auto tile = chosenTiles[0];

    if (tile != nullptr) {
        x = tile->getSprite().getPosition().x;
        y = tile->getSprite().getPosition().y;

        posDiff = 0;
        posDiff = ResourceManager::getRawAttribute(tile->getId(), "positionDiffY").as<int>();
        if (posDiff != 0) {
            y -= posDiff;
        }

        posDiff = 0;
        posDiff = ResourceManager::getRawAttribute(tile->getId(), "positionDiffX").as<int>();
        if (posDiff != 0) {
            x -= posDiff;
        }
    }

    sol::table colors;
    sol::table colorsVar;
    int colorsInt[3];
    int colorsVarInt[3];

    colors = ResourceManager::getRawAttribute(newId, "colorBase").as<sol::table>();
    if (colors != sol::nil) {
        for(int i = 0; i < colors.size(); i++) {
            if (i >= 3) break;

            colorsInt[i] = colors[i];
        }
    }

    colorsVar = ResourceManager::getRawAttribute(newId, "colorBase").as<sol::table>();
    if (colorsVar != sol::nil) {
        for(int i = 0; i < colorsVar.size(); i++) {
            if (i >= 3) break;

            colorsVarInt[i] = colorsVar[i];
        }
    }

    posDiff = 0;
    posDiff = ResourceManager::getRawAttribute(newId, "positionDiffY").as<int>();
    if (posDiff != 0) {
        y += posDiff;
    }

    posDiff= 0;
    posDiff = ResourceManager::getRawAttribute(newId, "positionDiffX").as<int>();
    if (posDiff != 0) {
        x += posDiff;
    }

    bool buildBlock = false;
    if (ResourceManager::getRawAttribute(newId, "buildBlock").as<std::string>() == "true")
        buildBlock = true;

    if (ResourceManager::getRawAttribute(newId, "textureType").as<std::string>() == "animation") {
        float anim_speed = 1;
        if (ResourceManager::getRawAttribute(newId, "animSpeed") != sol::nil)
            anim_speed = ResourceManager::getRawAttribute(newId, "animSpeed").as<float>();

        if (ResourceManager::getRawAttribute(newId, "synchronizedAnim").as<std::string>() == "true")
            tile = new MapTileAnimated(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt, ResourceManager::getSyncAnimation(newId), buildBlock);

        else tile = new MapTileAnimated(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt, sf::seconds(anim_speed), buildBlock);
    }
    else tile = new MapTile(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt, buildBlock);

    tile->setDefaultColor();
}

std::string Map::getTerrainType(const std::string& type) {
    return terrainType[type];
}

MapPlant *Map::getObject(sf::Vector2f position) {
    for(auto object = objects.rbegin(); object != objects.rend(); object++) {
        if ((*object)->getSprite().getGlobalBounds().contains(position)) {
            sf::Image image = (*object)->getSprite().getTexture()->copyToImage();
            sf::Color color = image.getPixel((unsigned int)position.x - (*object)->getPosition().x, (unsigned int)position.y - (*object)->getPosition().y);

            if (color != sf::Color(0, 0, 0, 0))
                return *object;
        }
    }

    return nullptr;
}

Map::ObjectIterator Map::getObjectIterator(MapPlant* object) {
    for(auto iterator = objects.begin(); iterator != objects.end(); iterator++) {
        if(*iterator == object)
            return iterator;
    }

    return objects.end();
}

MapPlant* Map::setObject(const std::string &newId, PlayerData& owner) {
    for(auto &tile : chosenTiles) {
        if (tile == nullptr || tile->getBuildBlock())
            return nullptr;
    }

    sf::Vector2f position = sf::Vector2f(this->getLowestTile()->getPosition());

    position.x += Map::TILE_WIDTH / 2.0f;
    position.y += Map::TILE_HEIGHT / 2.0f;

    int posDiff;

    posDiff = 0;
    if (ResourceManager::getRawAttribute(this->getLowestTile()->getId(), "positionDiffY") != sol::nil) {
        posDiff = ResourceManager::getRawAttribute(this->getLowestTile()->getId(), "positionDiffY").as<int>();
        if (posDiff != 0) {
            position.y += posDiff;
        }
    }

    posDiff = 0;
    if (ResourceManager::getRawAttribute(this->getLowestTile()->getId(), "positionDiffX") != sol::nil) {
        posDiff = ResourceManager::getRawAttribute(this->getLowestTile()->getId(), "positionDiffX").as<int>();
        if (posDiff != 0) {
            position.x += posDiff;
        }
    }

    posDiff = 0;
    if (ResourceManager::getRawAttribute(newId, "positionDiffY") != sol::nil) {
        posDiff = ResourceManager::getRawAttribute(newId, "positionDiffY").as<int>();
        if (posDiff != 0) {
            position.y += posDiff;
        }
    }

    posDiff = 0;
    if (ResourceManager::getRawAttribute(newId, "positionDiffX") != sol::nil) {
        posDiff = ResourceManager::getRawAttribute(newId, "positionDiffX").as<int>();
        if (posDiff != 0) {
            position.x += posDiff;
        }
    }

    int width = 1;
    if (ResourceManager::getRawAttribute(newId, "tileWidth") != sol::nil)
        width = ResourceManager::getRawAttribute(newId, "tileWidth").as<int>();

    int height = 1;
    if (ResourceManager::getRawAttribute(newId, "tileHeight") != sol::nil)
        height = ResourceManager::getRawAttribute(newId, "tileHeight").as<int>();

    auto objectIt = objects.end();
    for(int i = 0; i < chosenTiles.size(); i++) {
        if (chosenTiles[i]->getObjectOnTile() != nullptr) {
            objectIt = getObjectIterator(chosenTiles[i]->getObjectOnTile());

            if(objectIt != objects.end())
                objects.erase(objectIt);

            chosenTiles[i]->setObjectOnTile(nullptr);
        }
    }

    this->choiceGoodObjectType(newId, position, sf::Vector2i(width, height), owner);

    return *(objects.end() - 1);
}

bool Map::removeObject(PlayerData &owner) {
    if (chosenObject == nullptr || chosenObject->getId() == "cityHall")
        return false;

    auto objectIt = objects.end();
    for(int i = 0; i < chosenObject->getTilesUnder().size(); i++) {
        if (chosenObject->getTilesUnder()[i]->getObjectOnTile() != nullptr) {
            objectIt = getObjectIterator(chosenObject->getTilesUnder()[i]->getObjectOnTile());
            (chosenObject->getTilesUnder()[i]->setObjectOnTile(nullptr));

            if(objectIt != objects.end())
                objects.erase(objectIt);
        }
    }

    return true;
}

void Map::choiceGoodObjectType(std::string id, sf::Vector2f position, sf::Vector2i size, PlayerData& owner) {
    bool buildBlock = false;
    if (ResourceManager::getRawAttribute(id, "buildBlock").as<std::string>() == "true")
        buildBlock = true;

    if (ResourceManager::getRawAttribute(id, "objectType").as<std::string>() == "building")
        this->choiceGoodBuildingType(id, position, size, owner, buildBlock);

    else if (ResourceManager::getRawAttribute(id, "textureType").as<std::string>() == "animation") {
        float anim_speed = 1;

        if (ResourceManager::getRawAttribute(id, "animSpeed") != sol::nil)
            anim_speed = ResourceManager::getRawAttribute(id, "animSpeed").as<float>();

        if (ResourceManager::getRawAttribute(id, "synchronizedAnim").as<std::string>() == "true")
            objects.push_back(new MapPlantAnimated(id, ResourceManager::getTexture(id), position.x, position.y, size.x, size.y,
                    ResourceManager::getSyncAnimation(id), chosenTiles, buildBlock));

        else objects.push_back(new MapPlantAnimated(id, ResourceManager::getTexture(id), position.x, position.y, size.x, size.y,
                sf::seconds(anim_speed), chosenTiles, buildBlock));

    } else objects.push_back(new MapPlant(id, ResourceManager::getTexture(id), position.x, position.y,
            size.x, size.y, chosenTiles, buildBlock));

}

void Map::choiceGoodBuildingType(std::string id, sf::Vector2f position, sf::Vector2i size, PlayerData &owner, bool buildBlock) {
    MapBuilding* building;

    if (id == "cityHall")
        building = new MapCityHall(id, ResourceManager::getTexture(id), position.x, position.y,
                size.x, size.y, chosenTiles, &owner, buildBlock);

    else if (id == "house")
        building = new MapHouse(id, ResourceManager::getTexture(id), position.x, position.y,
                                   size.x, size.y, chosenTiles, &owner, buildBlock);

    else if (id == "woodCamp")
        building = new MapWoodCamp(id, ResourceManager::getTexture(id), position.x, position.y,
                                size.x, size.y, chosenTiles, &owner, buildBlock);

    else return;

    objects.push_back(building);
}

void Map::sortObjects() {
    //TODO: Need optimization
    std::sort(objects.begin(), objects.end(), MapPlant::isHigherThanFirst);
}

MapInteraction &Map::getInteraction() {
    return mapInteraction;
}

void Map::interact(Hud& hud, PlayerData& owner) {
    hud.setTargetInfo("", "");

    std::string name;
    MapPlant* object;

    if (mapInteraction.getChosenID().empty()) {
        if (chosenObject != nullptr) {
            auto building = dynamic_cast<MapBuilding*>(chosenObject);
            if (building != nullptr) {
                hud.setTargetInfo(building->getName(), building->getDesc(), building);
            }

            else hud.setTargetInfo(chosenObject->getId(), "");
        }

        else if(chosenTiles[0] != nullptr)
            hud.setTargetInfo(chosenTiles[0]->getId(), "");
    }

    else if (mapInteraction.getChosenID() == "delete") {
        if (chosenObject != nullptr) {
            for (auto tileUnder : chosenObject->getTilesUnder()) {
                if (tileUnder != nullptr) {
                    auto tilePosition = Camera::getMapPosition(sf::Vector2f(tileUnder->getPosition()));

                    hud.getMinimap().clearPixel(tilePosition.x, tilePosition.y, tileUnder->getId());
                }
            }

            auto building = dynamic_cast<MapBuilding*>(chosenObject);
            if (this->removeObject(owner) == true) {
                if (building != nullptr) {
                    owner.deleteBuilding(building);
                }
            }
        }
    }

    else if (mapInteraction.getChosenID() != "cityHall" || owner.getCityHall() == nullptr) {
        if(mapInteraction.getChosenID() != "cityHall" && owner.getCityHall() == nullptr)
            return;

        if ((object = mapInteraction.buildObject(owner)) == nullptr)
            return;

        auto building = dynamic_cast<MapBuilding*>(object);

        for (auto tileUnder : chosenTiles) {
            if (tileUnder != nullptr) {
                auto tilePosition = Camera::getMapPosition(sf::Vector2f(tileUnder->getPosition()));

                if (building != nullptr)
                     hud.getMinimap().setPixel(tilePosition.x, tilePosition.y, owner.getColor());
                else hud.getMinimap().setPixel(tilePosition.x, tilePosition.y, sf::Color::Green);
            }
        }

        if(building != nullptr)
            owner.registerBuilding(building);
    }
}

MapTile* Map::getLowestTile() {
    return (*(chosenTiles.end() - 1));
}

sf::Vector2i Map::getMapSize() {
    return sf::Vector2i(sizeX, sizeY);
}
