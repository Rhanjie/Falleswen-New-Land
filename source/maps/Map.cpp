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
    std::string numOfResources = "MEDIUM";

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
    sortObjects();
}

/**
 * Updating the map
 * @param view
 */
void Map::update(sf::Vector2f mousePosition, sf::View &view) {
    selectTileOrObject(mousePosition);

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

    return tiles.end();
}

/**
 * Change ID and texture of the selected map tile
 * @param std::vector<MapTile*>::iterator it
 * @param int newId
 */
void Map::setTile(std::string newId) {
    std::string posDiff = "";
    float x = 0;
    float y = 0;

    if (tile != nullptr) {
        x = tile->getSprite().getPosition().x;
        y = tile->getSprite().getPosition().y;

        posDiff = ResourceManager::getAttribute(tile->getId(), "position_diff_y");
        if (posDiff != "") {
            y -= std::stoi(posDiff);
        }
        posDiff = ResourceManager::getAttribute(tile->getId(), "position_diff_x");
        if (posDiff != "") {
            x -= std::stoi(posDiff);
        }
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
            tile = new MapTileAnimated(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt, ResourceManager::getSyncAnimation(newId), buildBlock);

        else tile = new MapTileAnimated(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt, sf::seconds(anim_speed), buildBlock);
    }
    else tile = new MapTile(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt, buildBlock);

    normalColor = tile->getSprite().getColor();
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

Map::ObjectIterator Map::getObjectIterator(sf::Vector2f position) {
    for(auto object = objects.begin(); object != objects.end(); object++) {
        if ((*object)->getSprite().getGlobalBounds().contains(position)) {
            sf::Image image = (*object)->getSprite().getTexture()->copyToImage();
            sf::Color color = image.getPixel((unsigned int)position.x - (*object)->getPosition().x, (unsigned int)position.y - (*object)->getPosition().y);

            if (color != sf::Color(0, 0, 0, 0))
                return object;
        }
    }

    return objects.end();
}

void Map::setObject(const std::string &newId, sf::Vector2f position) {
    if (tile != nullptr)
        tile->getSprite().setColor(normalColor);

    if (object == nullptr) {
        if (tile != nullptr) {
            object = tile->getObjectOnTile();
        }
    }

    else tile = object->getTileUnder();

    if (tile != nullptr && tile->getBuildBlock() == false) {
        position = sf::Vector2f(tile->getPosition());
        position.x += Map::TILE_WIDTH  / 2;
        position.y += Map::TILE_HEIGHT / 2;

        std::string posDiff = ResourceManager::getAttribute(tile->getId(), "position_diff_y");
        if (posDiff != "") {
            position.y += std::stoi(posDiff);
        }
        posDiff = ResourceManager::getAttribute(tile->getId(), "position_diff_x");
        if (posDiff != "") {
            position.x += std::stoi(posDiff);
        }

        posDiff = ResourceManager::getAttribute(newId, "position_diff_y");
        if (posDiff != "") {
            position.y += std::stoi(posDiff);
        }
        posDiff = ResourceManager::getAttribute(newId, "position_diff_x");
        if (posDiff != "") {
            position.x += std::stoi(posDiff);
        }

        if (object != nullptr) {
            if (object->getBuildBlock()) {
                //TODO: Display error

                return;
            }
        }

        else {
            objects.push_back(new MapPlant(newId, ResourceManager::getTexture(newId), position.x, position.y, tile, true));

            object = *(objects.end() - 1);
        }

        bool buildBlock = false;
        if (ResourceManager::getAttribute(newId, "build_block") == "true")
            buildBlock = true;

        if (ResourceManager::getAttribute(newId, "texture_type") == "animation") {
            float anim_speed = 1;

            if (ResourceManager::getAttribute(newId, "anim_speed") != "")
                anim_speed = (float)std::atof(ResourceManager::getAttribute(newId, "anim_speed").c_str());

            if (ResourceManager::getAttribute(newId, "synchronized_anim") == "true")
                *object = MapPlantAnimated(newId, ResourceManager::getTexture(newId), position.x, position.y,
                                           ResourceManager::getSyncAnimation(newId), tile, buildBlock);

            else *object = MapPlantAnimated(newId, ResourceManager::getTexture(newId), position.x, position.y,
                                            sf::seconds(anim_speed), tile, buildBlock);

        } else *object = MapPlant(newId, ResourceManager::getTexture(newId), position.x, position.y, tile, buildBlock);

        normalObjectColor = object->getSprite().getColor();
    }
}

void Map::selectTileOrObject(sf::Vector2f position) {
    if (tile != nullptr) {
        if (object != nullptr)
            object->getSprite().setColor(normalObjectColor);

        tile->getSprite().setColor(normalColor);
    }

    tile = getTile(position);

    if (tile != nullptr) {
        object = getObject(position);

        if (object != nullptr) {
            normalObjectColor = object->getSprite().getColor();

            object->getSprite().setColor(sf::Color::Blue);

            tile = object->getTileUnder();
        }

        normalColor = tile->getSprite().getColor();

        if (tile->getBuildBlock() || (object != nullptr && object->getBuildBlock())
        || (tile->getObjectOnTile() != nullptr && tile->getObjectOnTile()->getBuildBlock()))
            tile->getSprite().setColor(sf::Color::Red);

        else tile->getSprite().setColor(sf::Color::Yellow);
    }
}

void Map::buildTile(std::string id) {
    setTile(id);
}

void Map::buildObject(std::string id, sf::Vector2f position) {
    setObject(id, position);

    sortObjects();
}

bool isHigherThanFirst(MapPlant* first, MapPlant* second) {
    return (first->getTileUnder()->getPosition().y < second->getTileUnder()->getPosition().y);
}

void Map::sortObjects() {
    //std::sort(details.begin(), details.end(), isHigherThanFirst);
    std::sort(objects.begin(), objects.end(), isHigherThanFirst);
}

