#include "Map.h"

/**
 * Loading map assets
 */
Map::Map(/*sf::View* view*/) {
    //TODO: Load data from options container

    //Map size: SMALL, MEDIUM, BIG, HUGE
    std::string mapSize = "MEDIUM";

    //Terrain type: CONTINENTS, LAKES, ISLANDS, ARCHIPELAGO
    //(PL) "Stały ląd, Kraina jezior, Kraj wyspiarski, Archipelag wysp"
    std::string typeOfTerrain = "ISLANDS";

    //Resources amount: LITTLE, MEDIUM, HIGH
    std::string numOfResources = "HIGH";

    //Tiles
    terrainType["GRASS"] = "terrain_grass";
    terrainType["SAND"] = "terrain_sand";
    terrainType["DIRT"] = "terrain_dirt";
    terrainType["WATER"] = "terrain_water";

    //Plants
    plantsType["BUSH_SMALL"] = "small_bush";
    plantsType["BUSH_SMALL_FRUIT"] = "fruit_small_bush";
    plantsType["BUSH"] = "bush";
    plantsType["BUSH_FRUIT"] = "fruit_bush";
    plantsType["TREE"] = "tree";
    plantsType["FLOWERS1"] = "flowers1";
    plantsType["FLOWERS2"] = "flowers2";
    plantsType["FLOWERS3"] = "flowers3";
    plantsType["FLOWERS4"] = "flowers4";

    buildingsType["CITY_HALL"] = "city_hall";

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
}

/**
 * Updating the map
 * @param view
 */
void Map::update(sf::View &view) {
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
        if (isObjectVisible(sprite->getPosition()))
            sprite->render(window);
    }
}

/**
 * Check if object is visible
 * @param sf::Vector2i objPos
 * @return true|false
 */
bool Map::isObjectVisible(sf::Vector2i objPos) {
    return (objPos.x >= viewableArea.x - viewableAreaSize.x/2 - 100 &&
            objPos.x <= viewableArea.x + viewableAreaSize.x/2 + 100 &&
            objPos.y >= viewableArea.y - viewableAreaSize.y/2 - 100 &&
            objPos.y <= viewableArea.y + viewableAreaSize.y/2 + 100);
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
 * @param sf::Vector2f position
 * @return td::vector<MapTile*>::iterator|nothing
 */
std::vector<MapTile*>::iterator Map::getTileIterator(sf::Vector2f position) {
    sf::Vector2f fixedPos;

    for(auto tile = tiles.begin(); tile != tiles.end(); tile++) {
        fixedPos = position;

        if ((*tile)->getSprite().getGlobalBounds().contains(position)) {
            fixedPos.x -= (*tile)->getSprite().getPosition().x;
            fixedPos.y -= (*tile)->getSprite().getPosition().y;

            if (fixedPos.x + fixedPos.y * 2 >= 32 && fixedPos.x - fixedPos.y * 2 <= 32 &&
                fixedPos.y * 2 - fixedPos.x <= 32 && fixedPos.y * 2 + fixedPos.x <= 96) {
                return tile;
            }
        }
    }

    //TODO: Need a better way
    //return tiles.begin();
}

/**
 * Change ID and texture of the selected map tile
 * @param std::vector<MapTile*>::iterator it
 * @param int newId
 */
void Map::setTile(std::vector<MapTile*>::iterator it, std::string newId) {
    float x = (*it)->getSprite().getPosition().x;
    float y = (*it)->getSprite().getPosition().y;

    std::string posDiff = ResourceManager::getAttribute((*it)->getId(), "position_diff_y");
    if (posDiff != "") {
        y -= std::stoi(posDiff);
    }
    posDiff = ResourceManager::getAttribute((*it)->getId(), "position_diff_x");
    if (posDiff != "") {
        x -= std::stoi(posDiff);
    }

    std::vector<std::string> v_colors;
    std::vector<std::string> v_colorsVar;
    int colorsInt[3];
    int colorsVarInt[3];

    v_colors = split(',', ResourceManager::getAttribute(newId, "color_base"));
    if (v_colors.size()) {
        colorsInt[0] = std::stoi(v_colors[0]);
        colorsInt[1] = std::stoi(v_colors[1]);
        colorsInt[2] = std::stoi(v_colors[2]);
    }

    v_colorsVar = split(',', ResourceManager::getAttribute(newId, "color_variation"));
    if (v_colorsVar.size()) {
        colorsVarInt[0] = std::stoi(v_colorsVar[0]);
        colorsVarInt[1] = std::stoi(v_colorsVar[1]);
        colorsVarInt[2] = std::stoi(v_colorsVar[2]);
    }

    posDiff = ResourceManager::getAttribute(newId, "position_diff_y");
    if (posDiff != "") {
        y += std::stoi(posDiff);
    }
    posDiff = ResourceManager::getAttribute(newId, "position_diff_x");
    if (posDiff != "") {
        x += std::stoi(posDiff);
    }

    bool buildBlock = false;
    if (ResourceManager::getAttribute(newId, "build_block") == "true")
        buildBlock = true;

    if (ResourceManager::getAttribute(newId, "texture_type") == "animation") {
        float anim_speed = 1;
        if (ResourceManager::getAttribute(newId, "anim_speed") != "")
            anim_speed = (float)std::atof(ResourceManager::getAttribute(newId, "anim_speed").c_str());

        if (ResourceManager::getAttribute(newId, "synchronized_anim") == "true")
            (*it) = new MapTileAnimated(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt, ResourceManager::getSyncAnimation(newId), buildBlock);

        else (*it) = new MapTileAnimated(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt, sf::seconds(anim_speed), buildBlock);
    }
    else (*it) = new MapTile(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt, buildBlock);
}

std::string Map::getTerrainType(const std::string& type) {
    return terrainType[type];
}

MapPlant *Map::getObject(sf::Vector2f position) {
    sf::Vector2f fixedPos;

    for (MapPlant* object : objects) {
        fixedPos = position;

        if (object->getSprite().getGlobalBounds().contains(position)) {
            return object;

            //TODO: Fix code below
            /*fixedPos.x -= object->getSprite().getPosition().x;
            fixedPos.y -= object->getSprite().getPosition().y;

            if (fixedPos.x + fixedPos.y * 2 >= 32 && fixedPos.x - fixedPos.y * 2 <= 32 &&
                fixedPos.y * 2 - fixedPos.x <= 32 && fixedPos.y * 2 + fixedPos.x <= 96) {
                return object;
            }*/
        }
    }

    return nullptr;
}

std::vector<MapPlant*>::iterator Map::getObjectIterator(sf::Vector2f position) {
    sf::Vector2f fixedPos;

    for(auto object = objects.begin(); object != objects.end(); object++) {
        fixedPos = position;

        if ((*object)->getSprite().getGlobalBounds().contains(position)) {
            fixedPos.x -= (*object)->getSprite().getPosition().x;
            fixedPos.y -= (*object)->getSprite().getPosition().y;

            if (fixedPos.x + fixedPos.y * 2 >= 32 && fixedPos.x - fixedPos.y * 2 <= 32 &&
                fixedPos.y * 2 - fixedPos.x <= 32 && fixedPos.y * 2 + fixedPos.x <= 96) {
                return object;
            }
        }
    }

    //TODO: Need a better way
    //return objects.begin();
}

void Map::setObject(MapTile* tile, MapPlant* plant, const std::string &newId, sf::Vector2i position) {
    if (tile != nullptr && tile->getBuildBlock() == false) {
        sf::Vector2i pos = position;
        pos.x += Map::TILE_WIDTH  / 2;
        pos.y += Map::TILE_HEIGHT / 2;

        std::string posDiff = ResourceManager::getAttribute(tile->getId(), "position_diff_y");
        if (posDiff != "") {
            pos.y += std::stoi(posDiff);
        }
        posDiff = ResourceManager::getAttribute(tile->getId(), "position_diff_x");
        if (posDiff != "") {
            pos.x += std::stoi(posDiff);
        }

        posDiff = ResourceManager::getAttribute(newId, "position_diff_y");
        if (posDiff != "") {
            pos.y += std::stoi(posDiff);
        }
        posDiff = ResourceManager::getAttribute(newId, "position_diff_x");
        if (posDiff != "") {
            pos.x += std::stoi(posDiff);
        }


        if (plant != nullptr) {
            if (plant->getBuildBlock()) {
                //TODO: Set red color

                return;
            }

            delete plant;
        }

        bool buildBlock = false;
        if (ResourceManager::getAttribute(newId, "build_block") == "true")
            buildBlock = true;

        if (ResourceManager::getAttribute(newId, "texture_type") == "animation") {
            float anim_speed = 1;

            if (ResourceManager::getAttribute(newId, "anim_speed") != "")
                anim_speed = (float)std::atof(ResourceManager::getAttribute(newId, "anim_speed").c_str());

            if (ResourceManager::getAttribute(newId, "synchronized_anim") == "true")
                objects.push_back(new MapPlantAnimated(newId, ResourceManager::getTexture(newId), pos.x, pos.y,
                                                       ResourceManager::getSyncAnimation(newId), buildBlock));

            else objects.push_back(new MapPlantAnimated(newId, ResourceManager::getTexture(newId), pos.x, pos.y,
                                                        sf::seconds(anim_speed), buildBlock));
        } else objects.push_back(new MapPlant(newId, ResourceManager::getTexture(newId), pos.x, pos.y, buildBlock));
    }
}

