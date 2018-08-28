#include "Map.h"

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
        if (isObjectVisible(sprite->getPosition()))
            sprite->render(window);
    }

    window.draw(mapInteraction.getChosenObject());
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
    //TODO: Not supported in this version

    /*std::string posDiff = "";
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

    mapInteraction.setNormalColor(tile->getSprite().getColor());*/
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

void Map::setObject(const std::string &newId, sf::Vector2f position) {
    /*for(auto &tile : chosenTiles) {
        if (tile != nullptr)
            tile->resetColor();

        if (object == nullptr) {
            if (tile != nullptr) {
                object = tile->getObjectOnTile();
            }
        }

        else chosenTiles = object->getTilesUnder();
    }*/

    for(auto &tile : chosenTiles) {
        if (tile == nullptr || tile->getBuildBlock())
            return;
    }

    //position = sf::Vector2f((*(chosenTiles.end() - 1))->getPosition());
    position = sf::Vector2f(Camera::getIsoPosition(Camera::getMapPosition(position)));

    //position.x += Map::TILE_WIDTH / 2;
    position.y += Map::TILE_HEIGHT;

    std::string posDiff = ResourceManager::getAttribute((*(chosenTiles.end() - 1))->getId(), "position_diff_y");
    if (posDiff != "") {
        position.y += std::stoi(posDiff);
    }
    posDiff = ResourceManager::getAttribute((*chosenTiles.begin())->getId(), "position_diff_x");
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

    ObjectIterator objectIt = objects.end();
    if (object != nullptr)
        objectIt = getObjectIterator(object);

    if (objectIt != objects.end()) {
        if ((*objectIt)->getBuildBlock()) {
            //TODO: Display error

            return;
        }
    } else {
        objects.push_back(new MapPlant(newId, ResourceManager::getTexture(newId), (int) position.x, (int) position.y, chosenTiles, true));

        object = *(objects.end() - 1);
        objectIt = getObjectIterator(object);
    }

    if (objectIt == objects.end())
        return;

    bool buildBlock = false;
    if (ResourceManager::getAttribute(newId, "build_block") == "true")
        buildBlock = true;

    if (ResourceManager::getAttribute(newId, "texture_type") == "animation") {
        float anim_speed = 1;

        if (!ResourceManager::getAttribute(newId, "anim_speed").empty())
            anim_speed = (float) std::atof(ResourceManager::getAttribute(newId, "anim_speed").c_str());

        if (ResourceManager::getAttribute(newId, "synchronized_anim") == "true")
            (*objectIt) = new MapPlantAnimated(newId, ResourceManager::getTexture(newId), position.x, position.y,
                                               ResourceManager::getSyncAnimation(newId), chosenTiles, buildBlock);

        else (*objectIt) = new MapPlantAnimated(newId, ResourceManager::getTexture(newId), position.x, position.y,
                                                sf::seconds(anim_speed), chosenTiles, buildBlock);

    } else
        (*objectIt) = new MapPlant(newId, ResourceManager::getTexture(newId), position.x, position.y, chosenTiles, buildBlock);

    mapInteraction.setNormalObjectColor(object->getSprite().getColor());
}

void Map::sortObjects() {
    //std::sort(details.begin(), details.end(), MapPlant::isHigherThanFirst);
    std::sort(objects.begin(), objects.end(), MapPlant::isHigherThanFirst);
}

MapInteraction &Map::getInteraction() {
    return mapInteraction;
}

void Map::interact(sf::Vector2f mousePosition) {
    if (mapInteraction.getChosenID().empty()) {
        //TODO:: Display information about object on the HUD

        if (object != nullptr)
            Logger::debug(object->getId());

        //TODO: Support for large selections
        else if(chosenTiles[0] != nullptr)
            Logger::debug(chosenTiles[0]->getId());
    }

    else mapInteraction.buildObject(mousePosition);
}
