#include <cmath>
#include "Map.h"
#include "../utilities/Noise.h"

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

    buildingsType["CITY_HALL"] = "city_hall";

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

sf::Vector2i Map::getIsoPos(sf::Vector2i mapPosition) {
    return sf::Vector2i(
        (mapPosition.x - mapPosition.y) * Map::TILE_WIDTH  / 2,
        (mapPosition.x + mapPosition.y) * Map::TILE_HEIGHT / 2
    );
}

sf::Vector2i Map::getMapPos(sf::Vector2f isoPosition) {
    return sf::Vector2i(
            (int)(isoPosition.x / (Map::TILE_WIDTH  / 2) +  isoPosition.y / (Map::TILE_HEIGHT / 2))  / 2,
            (int)(isoPosition.y / (Map::TILE_HEIGHT / 2) - (isoPosition.x / (Map::TILE_WIDTH  / 2))) / 2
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
    sf::Vector3f minTerrainHeight;
    sf::Vector2f waterHeight;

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

                minTerrainHeight = sf::Vector3f(0.25f, 0.55f, 0.7f);
                waterHeight = sf::Vector2f(0.08f, 0.13f);
            }
            else if (typeOfTerrain == "LAKES") {
                if (height <= 0.35f) id = terrainType["WATER"];
                else if (height <= 0.55f) id = terrainType["SAND"];
                else if (height <= 0.65f) id = terrainType["DIRT"];
                else id = terrainType["GRASS"];

                minTerrainHeight = sf::Vector3f(0.55f, 0.65f, 0.85f);
                waterHeight = sf::Vector2f(0.15f, 0.30f);
            }
            else if (typeOfTerrain == "ISLANDS") {
                if (height <= 0.50f) id = terrainType["WATER"];
                else if (height <= 0.65f) id = terrainType["SAND"];
                else id = terrainType["GRASS"];

                minTerrainHeight = sf::Vector3f(0.65f, 0.85f, 1.0f);
                waterHeight = sf::Vector2f(0.30f, 0.45f);
            }
            else if (typeOfTerrain == "ARCHIPELAGO") {
                if (height <= 0.60f) id = terrainType["WATER"];
                else if (height <= 0.90f) id = terrainType["SAND"];
                else id = terrainType["GRASS"];

                minTerrainHeight = sf::Vector3f(0.9f, 1.0f, 1.0f);
                waterHeight = sf::Vector2f(0.40f, 0.55f);
            }
            else {
                Logger::error("Unknown type of map terrain (style)");
                id = terrainType["WATER"];
                minTerrainHeight = sf::Vector3f(1.0f, 1.0f, 1.0f);
                waterHeight = sf::Vector2f(0.0f, 1.0f);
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

                // set deeper water (more dark)
                if (id == terrainType["WATER"]) {
                    if (height <= waterHeight.x) {
                        colorsInt[0] -= 15;
                        colorsInt[1] -= 15;
                        colorsInt[2] -= 15;
                    }
                    if (height <= waterHeight.x/2) {
                        colorsInt[0] -= 15;
                        colorsInt[1] -= 15;
                        colorsInt[2] -= 15;
                    }
                    if (height >= waterHeight.y) {
                        colorsInt[0] += 25;
                        colorsInt[1] += 25;
                        colorsInt[2] += 25;
                    }
                }
            }

            if (id != terrainType["WATER"] && height >= minTerrainHeight.x) {
                if (height <= minTerrainHeight.y) {
                    pos.y -= 3;
                    colorsInt[0] += 20; colorsInt[1] += 20; colorsInt[2] += 20;
                }
                else if (height <= minTerrainHeight.z) {
                    pos.y -= 6;
                    colorsInt[0] += 35; colorsInt[1] += 35; colorsInt[2] += 35;
                }
                else {
                    pos.y -= 9;
                    colorsInt[0] += 50; colorsInt[1] += 50; colorsInt[2] += 50;
                }
            }

            if (colorsInt[0] < 0) colorsInt[0] = 0;
            if (colorsInt[1] < 0) colorsInt[1] = 0;
            if (colorsInt[2] < 0) colorsInt[2] = 0;

            if (colorsInt[0] > 255) colorsInt[0] = 255;
            if (colorsInt[1] > 255) colorsInt[1] = 255;
            if (colorsInt[2] > 255) colorsInt[2] = 255;

            v_colorsVar = split(',', ResourceManager::getAttribute(id, "color_variation"));
            if (v_colorsVar.size()) {
                colorsVarInt[0] = std::stoi(v_colorsVar[0]);
                colorsVarInt[1] = std::stoi(v_colorsVar[1]);
                colorsVarInt[2] = std::stoi(v_colorsVar[2]);
            }

            if (ResourceManager::getAttribute(id, "texture_type") == "animation") {
                double anim_speed = 1;
                if (ResourceManager::getAttribute(id, "anim_speed") != "")
                    anim_speed = std::atof(ResourceManager::getAttribute(id, "anim_speed").c_str());

                if (ResourceManager::getAttribute(id, "synchronized_anim") == "true")
                    tiles.push_back(new MapTileAnimated(id, ResourceManager::getTexture(id), pos.x, pos.y, colorsInt,
                                                        colorsVarInt, ResourceManager::getSyncAnimation(id)));

                else tiles.push_back(new MapTileAnimated(id, ResourceManager::getTexture(id), pos.x, pos.y, colorsInt,
                                                         colorsVarInt, sf::seconds(anim_speed)));

            }
            else tiles.push_back(new MapTile(id, ResourceManager::getTexture(id), pos.x, pos.y, colorsInt, colorsVarInt));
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
            pos = getIsoPos(sf::Vector2i(x + 1,y));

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
                if (ResourceManager::getAttribute(id, "texture_type") == "animation") {
                    double anim_speed = 1;
                    if (ResourceManager::getAttribute(id, "anim_speed") != "")
                        anim_speed = std::atof(ResourceManager::getAttribute(id, "anim_speed").c_str());

                    objects.push_back(new MapPlantAnimated(id, ResourceManager::getTexture(id), pos.x, pos.y,
                                                          sf::seconds(anim_speed), centerPos));

                    //Adding animations
                    auto plant = dynamic_cast<MapPlantAnimated*>(*(objects.end() - 1));

                    for(int i = 1; i <= plant->getAnimation().texture.getRows(); i++) {
                        std::string prefix = "anim_" + std::to_string(i) + "_";
                        std::string name;
                        int frames = 1;

                        if(ResourceManager::getAttribute(id, prefix + "name") != "") {
                            name = ResourceManager::getAttribute(id, prefix + "name");

                            if (ResourceManager::getAttribute(id, prefix + "frames") != "") {
                                frames = std::stoi(ResourceManager::getAttribute(id, prefix + "frames"));

                                plant->getAnimation().add(name, i - 1, frames);
                            }
                        }
                    }
                }

                else objects.push_back(new MapPlant(id, ResourceManager::getTexture(id), pos.x, pos.y, centerPos));
            }

            // Plants - details
            id = "";
            los = rand()%100;
            if (los <= 5) id = plantsType["FLOWERS" + std::to_string(rand()%4+1)];

            if (id != "") {
                if (ResourceManager::getAttribute(id, "texture_type") == "animation") {
                    double anim_speed = 1;
                    if (ResourceManager::getAttribute(id, "anim_speed") != "")
                        anim_speed = std::atof(ResourceManager::getAttribute(id, "anim_speed").c_str());

                    details.push_back(new MapPlantAnimated(id, ResourceManager::getTexture(id), pos.x, pos.y,
                                                           sf::seconds(anim_speed)));
                }

                else details.push_back(new MapPlant(id, ResourceManager::getTexture(id), pos.x, pos.y));
            }
        }
    }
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
    return tiles.begin();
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

    if (ResourceManager::getAttribute(newId, "texture_type") == "animation") {
        double anim_speed = 1;
        if (ResourceManager::getAttribute(newId, "anim_speed") != "")
            anim_speed = std::atof(ResourceManager::getAttribute(newId, "anim_speed").c_str());

        if (ResourceManager::getAttribute(newId, "synchronized_anim") == "true")
            (*it) = new MapTileAnimated(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt, ResourceManager::getSyncAnimation(newId));

        else (*it) = new MapTileAnimated(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt, sf::seconds(anim_speed));
    }
    else (*it) = new MapTile(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt);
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

            //fixedPos.x -= object->getSprite().getPosition().x;
            //fixedPos.y -= object->getSprite().getPosition().y;

            /*if (fixedPos.x + fixedPos.y * 2 >= 32 && fixedPos.x - fixedPos.y * 2 <= 32 &&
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

void Map::setObject(MapPlant* plant, const std::string &newId, sf::Vector2i position) {
    sf::Vector2i pos = position;
    pos.x += 32;
    pos.y += 16;

    if (plant != nullptr) {
        //TODO: sprawdzic, czy obiekt nie blokuje budowania.

        //pos.x = plant->getSprite().getPosition().x;
        //pos.y = plant->getSprite().getPosition().y;

        delete plant;
    }

    //Logger::warning(std::to_string(pos.x) + " , " + std::to_string(pos.y));

    if (ResourceManager::getAttribute(newId, "texture_type") == "animation") {
        double anim_speed = 1;

        if (ResourceManager::getAttribute(newId, "anim_speed") != "")
            anim_speed = std::atof(ResourceManager::getAttribute(newId, "anim_speed").c_str());

        if (ResourceManager::getAttribute(newId, "synchronized_anim") == "true")
            objects.push_back(new MapPlantAnimated(newId, ResourceManager::getTexture(newId), pos.x, pos.y, ResourceManager::getSyncAnimation(newId)));

        else objects.push_back(new MapPlantAnimated(newId, ResourceManager::getTexture(newId), pos.x, pos.y, sf::seconds(anim_speed)));
    }

    else objects.push_back(new MapPlant(newId, ResourceManager::getTexture(newId), pos.x, pos.y));


    /*std::string posDiff = ResourceManager::getAttribute((*it)->getId(), "position_diff_y");
    if (posDiff != "") {
        y -= std::stoi(posDiff);
    }
    posDiff = ResourceManager::getAttribute((*it)->getId(), "position_diff_x");
    if (posDiff != "") {
        x -= std::stoi(posDiff);
    }

    posDiff = ResourceManager::getAttribute(newId, "position_diff_y");
    if (posDiff != "") {
        y += std::stoi(posDiff);
    }
    posDiff = ResourceManager::getAttribute(newId, "position_diff_x");
    if (posDiff != "") {
        x += std::stoi(posDiff);
    }*/

    /*if (ResourceManager::getAttribute(newId, "texture_type") == "animation") {
        double anim_speed = 1;
        if (ResourceManager::getAttribute(newId, "anim_speed") != "")
            anim_speed = std::atof(ResourceManager::getAttribute(newId, "anim_speed").c_str());

        if (ResourceManager::getAttribute(newId, "synchronized_anim") == "true")
            (*it) = new MapPlantAnimated(newId, ResourceManager::getTexture(newId), x, y, ResourceManager::getSyncAnimation(newId));

        else (*it) = new MapPlantAnimated(newId, ResourceManager::getTexture(newId), x, y, sf::seconds(anim_speed));
    }
    else (*it) = new MapPlant(newId, ResourceManager::getTexture(newId), x, y);*/
}

