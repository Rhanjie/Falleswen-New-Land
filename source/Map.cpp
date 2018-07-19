#include <cmath>
#include "Map.h"
#include "utilities/Noise.h"

/**
 * Loading map assets
 */
Map::Map(/*sf::View* view*/) {

    // wielkosc mapy: SMALL, MEDIUM, BIG, HUGE
    std::string mapSize = "MEDIUM";

    // typ terenu: CONTINENTS, LAKES, ISLANDS, ARCHIPELAGO
    // "Stały ląd, Kraina jezior, Kraj wyspiarski, Archipelag wysp"
    std::string typeOfTerrain = "ISLANDS";

    // liczba surowców: LITTLE, MEDIUM, HIGH
    std::string numOfResources = "MEDIUM";

    // typy terenu
    terrainType["GRASS"] = "terrain_grass";
    terrainType["SAND"] = "terrain_sand";
    terrainType["DIRT"] = "terrain_dirt";
    terrainType["WATER"] = "terrain_water";

    // typy roslinnosci
    plantsType["BUSH_SMALL"] = "small_bush";
    plantsType["BUSH_SMALL_FRUIT"] = "fruit_small_bush";
    plantsType["BUSH"] = "bush";
    plantsType["BUSH_FRUIT"] = "fruit_bush";
    plantsType["TREE"] = "tree";
    plantsType["FLOWERS1"] = "flowers1";
    plantsType["FLOWERS2"] = "flowers2";
    plantsType["FLOWERS3"] = "flowers3";
    plantsType["FLOWERS4"] = "flowers4";

    // generowanie mapy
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

sf::Vector2i Map::getIsoPos(sf::Vector2i xy) {
    return sf::Vector2i(
        (xy.x - xy.y) * Map::TILE_WIDTH  / 2,
        (xy.x + xy.y) * Map::TILE_HEIGHT / 2
    );
}

/**
 * Generating the map
 */
void Map::generate(const std::string& mapSize, const std::string& typeOfTerrain) {
    std::string id;
    sf::Vector2i pos;

    std::vector<std::string> v_colors;
    std::vector<std::string> v_colorsVar;
    int colorsInt[3];
    int colorsVarInt[3];

    Noise noise;

    // główne ustawienie zróżnicowania terenu, domyślnie jest 1.0f
    if (typeOfTerrain == "CONTINENTS") noise.setFrequency(0.5);
    else if (typeOfTerrain == "LAKES") noise.setFrequency(1);
    else if (typeOfTerrain == "ISLANDS") noise.setFrequency(0.7);
    else if (typeOfTerrain == "ARCHIPELAGO") noise.setFrequency(1);

    float posX, posY, step = 50.f, height;

    for (int y = 0; y < sizeY; y++) {
        for (int x = 0; x < sizeX; x++) {

            // w większości im mniejszy krok, tym większe zróżnicowanie terenu
            // np. stały ląd ma większy krok, niż archipelag
            // albo wyspy na dużej mapie mają większy krok, niż na małej mapie, bo wyszedłby archipelag ;)
            if (mapSize == "SMALL") {
                if (typeOfTerrain == "CONTINENTS") step = 30.f;
                else if (typeOfTerrain == "LAKES") step = 15.f;
                else if (typeOfTerrain == "ISLANDS") step = 13.5f;
                else if (typeOfTerrain == "ARCHIPELAGO") step = 8.5f;
            }
            else if (mapSize == "MEDIUM") {
                if (typeOfTerrain == "CONTINENTS") step = 50.f;
                else if (typeOfTerrain == "LAKES") step = 25.f;
                else if (typeOfTerrain == "ISLANDS") step = 20.f;
                else if (typeOfTerrain == "ARCHIPELAGO") step = 15.5f;
            }
            else if (mapSize == "BIG") {
                if (typeOfTerrain == "CONTINENTS") step = 50.f;
                else if (typeOfTerrain == "LAKES") step = 35.5f;
                else if (typeOfTerrain == "ISLANDS") step = 20.f;
                else if (typeOfTerrain == "ARCHIPELAGO") step = 19.5f;
            }
            else if (mapSize == "HUGE") {
                if (typeOfTerrain == "CONTINENTS") step = 90.f;
                else if (typeOfTerrain == "LAKES") step = 50.f;
                else if (typeOfTerrain == "ISLANDS") step = 35.f;
                else if (typeOfTerrain == "ARCHIPELAGO") step = 25.f;
            }
            else step = 50.f;

            posX = (float)x / step;
            posY = (float)y / step;
            height = noise.getValue(posX, posY);

            // height to wysokość terenu, i tak na stałym lądzie woda jest bardzo nisko (15% max wysokości),
            // ale już na wyspiarskim woda jest wysoko (50-60% max wysokości)
            if (typeOfTerrain == "CONTINENTS") {
                if (height <= 0.15f) id = terrainType["WATER"];
                else if (height <= 0.25f) id = terrainType["SAND"];
                else if (height <= 0.55f) id = terrainType["DIRT"];
                else id = terrainType["GRASS"];
            }
            else if (typeOfTerrain == "LAKES") {
                if (height <= 0.35f) id = terrainType["WATER"];
                else if (height <= 0.55f) id = terrainType["SAND"];
                else if (height <= 0.65f) id = terrainType["DIRT"];
                else id = terrainType["GRASS"];
            }
            else if (typeOfTerrain == "ISLANDS") {
                if (height <= 0.50f) id = terrainType["WATER"];
                else if (height <= 0.65f) id = terrainType["SAND"];
                else id = terrainType["GRASS"];
            }
            else if (typeOfTerrain == "ARCHIPELAGO") {
                if (height <= 0.60f) id = terrainType["WATER"];
                else if (height <= 0.90f) id = terrainType["SAND"];
                else id = terrainType["GRASS"];
            }
            else {
                Logger::error("Unknown type of map terrain (style)");
                id = terrainType["WATER"];
            }

            pos = getIsoPos(sf::Vector2i(x,y));

            std::string posDiff = ResourceManager::getAttribute(id, "position_diff_y");
            if (posDiff != "") {
                pos.y += std::stoi(posDiff);
            }
            posDiff = ResourceManager::getAttribute(id, "position_diff_x");
            if (posDiff != "") {
                pos.x += std::stoi(posDiff);
            }

            v_colors = split(',', ResourceManager::getAttribute(id, "color_base"));
            if (v_colors.size()) {
                colorsInt[0] = std::stoi(v_colors[0]);
                colorsInt[1] = std::stoi(v_colors[1]);
                colorsInt[2] = std::stoi(v_colors[2]);
            }

            v_colorsVar = split(',', ResourceManager::getAttribute(id, "color_variation"));
            if (v_colorsVar.size()) {
                colorsVarInt[0] = std::stoi(v_colorsVar[0]);
                colorsVarInt[1] = std::stoi(v_colorsVar[1]);
                colorsVarInt[2] = std::stoi(v_colorsVar[2]);
            }
            colorsVarInt[0] = colorsVarInt[1] = colorsVarInt[2] = 0;

            tiles.emplace_back(id, ResourceManager::getTexture(id), pos.x, pos.y, colorsInt, colorsVarInt);
        }
    }
}

/**
 * Generating the plants on map
 */
void Map::generatePlants(const std::string& numOfResources) {
    std::string id, type;
    sf::Vector2i pos;
    unsigned short los;
    MapTile *selTile;
    unsigned short probability[3];

    for (int y = 0; y < sizeY; y++) {
        for (int x = 0; x < sizeX; x++) {
            pos = getIsoPos(sf::Vector2i(x,y));

            selTile = getTile(sf::Vector2f(pos.x, pos.y));
            if (selTile == nullptr) continue;

            type = selTile->getId();
            if (type == terrainType["WATER"]) continue;

            // Plants
            id = "";

            if (numOfResources == "LITTLE") {
                if (type == terrainType["GRASS"]) {
                    probability[0] = 5;
                    probability[1] = 2;
                    probability[2] = 2;
                } else if (type == terrainType["DIRT"]) {
                    probability[0] = 0;
                    probability[1] = 5;
                    probability[2] = 5;
                } else if (type == terrainType["SAND"]) {
                    probability[0] = 0;
                    probability[1] = 0;
                    probability[2] = 1;
                }
            }
            else if (numOfResources == "MEDIUM") {
                if (type == terrainType["GRASS"]) {
                    probability[0] = 20;
                    probability[1] = 5;
                    probability[2] = 5;
                } else if (type == terrainType["DIRT"]) {
                    probability[0] = 0;
                    probability[1] = 10;
                    probability[2] = 10;
                } else if (type == terrainType["SAND"]) {
                    probability[0] = 0;
                    probability[1] = 0;
                    probability[2] = 5;
                }
            }
            else if (numOfResources == "HIGH") {
                if (type == terrainType["GRASS"]) {
                    probability[0] = 40;
                    probability[1] = 10;
                    probability[2] = 10;
                } else if (type == terrainType["DIRT"]) {
                    probability[0] = 0;
                    probability[1] = 20;
                    probability[2] = 20;
                } else if (type == terrainType["SAND"]) {
                    probability[0] = 0;
                    probability[1] = 0;
                    probability[2] = 10;
                }
            }
            else {
                Logger::error("Unknown number of resources");
                probability[0] = probability[1] = probability[2] = 0;
            }

            los = rand()%101;

            if (los <= probability[0])
                id = plantsType["TREE"];
            else if (los <= probability[0]+probability[1])
                id = (rand()%100 <= 50) ? plantsType["BUSH"] : plantsType["BUSH_FRUIT"];
            else if (los <= probability[0]+probability[1]+probability[2])
                id = (rand()%100 <= 50) ? plantsType["BUSH_SMALL"] : plantsType["BUSH_SMALL_FRUIT"];

            if (id != "") {
                bool centerPos = (ResourceManager::getAttribute(id, "center_pos") == "true");
                plants.emplace_back(id, ResourceManager::getTexture(id), pos.x, pos.y, centerPos);
            }

            // Plants - details
            id = "";
            los = rand()%100;
            if (los <= 5) id = plantsType["FLOWERS" + std::to_string(rand()%4+1)];

            if (id != "")
                details.emplace_back(id, ResourceManager::getTexture(id), pos.x, pos.y);
        }
    }
}

/**
 * Updating the map
 * @param view
 */
void Map::update(sf::View &view) {
    // we can store pointer to sf::View inside the Map class instead of this variables
    viewableArea = view.getCenter();
    viewableAreaSize = view.getSize();
}

bool Map::isObjectVisible(sf::Vector2i objPos) {
    return (objPos.x >= viewableArea.x - viewableAreaSize.x/2 - 100 &&
            objPos.x <= viewableArea.x + viewableAreaSize.x/2 + 100 &&
            objPos.y >= viewableArea.y - viewableAreaSize.y/2 - 100 &&
            objPos.y <= viewableArea.y + viewableAreaSize.y/2 + 100);
}

/**
 * Displaying the map
 * @param sf::RenderWindow window
 */
void Map::render(sf::RenderWindow &window) {
    for (auto sprite : tiles) {
        if (isObjectVisible(sprite.getPosition()))
            sprite.render(window);
    }
    for (auto sprite : details) {
        if (isObjectVisible(sprite.getPosition()))
            sprite.render(window);
    }
    for (auto sprite : plants) {
        if (isObjectVisible(sprite.getPosition()))
            sprite.render(window);
    }
}

/**
 * Get the map tile from the given screen position (in px)
 * @param sf::Vector2f pos
 * @return MapTile*|nullptr
 */
MapTile* Map::getTile(sf::Vector2f position) {
    sf::Vector2f fixedPos;

    for (MapTile &tile : tiles) {
        fixedPos = position;

        if (tile.getSprite().getGlobalBounds().contains(position)) {
            fixedPos.x -= tile.getSprite().getPosition().x;
            fixedPos.y -= tile.getSprite().getPosition().y;

            if (fixedPos.x + fixedPos.y * 2 >= 32 && fixedPos.x - fixedPos.y * 2 <= 32 &&
                fixedPos.y * 2 - fixedPos.x <= 32 && fixedPos.y * 2 + fixedPos.x <= 96) {
                return &tile;
            }
        }
    }

    return nullptr;
}

/**
 * Change ID and texture of the selected map tile
 * @param MapTile orgTile
 * @param int newId
 */
void Map::setTile(MapTile *orgTile, std::string newId) {
    float x = orgTile->getSprite().getPosition().x;
    float y = orgTile->getSprite().getPosition().y;

    std::string posDiff = ResourceManager::getAttribute(orgTile->getId(), "position_diff_y");
    if (posDiff != "") {
        y -= std::stoi(posDiff);
    }
    posDiff = ResourceManager::getAttribute(orgTile->getId(), "position_diff_x");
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

    *orgTile = MapTile(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt);
}

std::string Map::getTerrainType(const std::string& type) {
    return terrainType[type];
}