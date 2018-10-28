#include <cmath>
#include "Map.h"
#include "../utilities/Noise.h"

/**
 * Generating tiles on the map
 * @param const std::string& mapSize
 * @param const std::string& typeOfTerrain
 */
void Map::generate(const std::string& mapSize, const std::string& typeOfTerrain) {
    std::string id;
    sf::Vector2i pos;
    int posDiff;

    sol::table colors;
    sol::table colorsVar;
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
    int tileHeight = 0;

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
                else if (height <= 0.75f) id = terrainType["SAND"];
                else id = terrainType["GRASS"];

                minTerrainHeight = sf::Vector3f(0.75f, 1.0f, 1.0f);
                waterHeight = sf::Vector2f(0.40f, 0.55f);
            }
            else {
                Logger::error("Unknown type of map terrain (style)");
                id = terrainType["WATER"];
                minTerrainHeight = sf::Vector3f(1.0f, 1.0f, 1.0f);
                waterHeight = sf::Vector2f(0.0f, 1.0f);
            }

            pos = Camera::getIsoPosition(sf::Vector2i(x,y));

            posDiff = 0;
            if (ResourceManager::getRawAttribute(id, "positionDiffY") != sol::nil) {
                posDiff = ResourceManager::getRawAttribute(id, "positionDiffY").as<int>();
                if (posDiff != 0) {
                    pos.y += posDiff;
                }
            }

            posDiff = 0;
            if (ResourceManager::getRawAttribute(id, "positionDiffX") != sol::nil) {
                posDiff = ResourceManager::getRawAttribute(id, "positionDiffX").as<int>();
                if (posDiff != 0) {
                    pos.x += posDiff;
                }
            }

            colors = ResourceManager::getRawAttribute(id, "colorBase").as<sol::table>();
            if (colors != sol::nil) {
                for(int i = 0; i < colors.size(); i++) {
                    if (i >= 3) break;

                    colorsInt[i] = colors[i + 1];
                }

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
                if (height <= minTerrainHeight.y) tileHeight = 1;
                else if (height <= minTerrainHeight.z) tileHeight = 2;
                else tileHeight = 3;

                pos.y -= tileHeight * 3;
                colorsInt[0] += 20 + (tileHeight-1) * 15;
            }
            else tileHeight = 0;

            if (colorsInt[0] < 0) colorsInt[0] = 0;
            if (colorsInt[1] < 0) colorsInt[1] = 0;
            if (colorsInt[2] < 0) colorsInt[2] = 0;

            if (colorsInt[0] > 255) colorsInt[0] = 255;
            if (colorsInt[1] > 255) colorsInt[1] = 255;
            if (colorsInt[2] > 255) colorsInt[2] = 255;

            colorsVar = ResourceManager::getRawAttribute(id, "colorVariation").as<sol::table>();
            if (colorsVar != sol::nil) {
                for(int i = 0; i < colorsVar.size(); i++) {
                    if (i >= 3) break;

                    colorsVarInt[i] = colorsVar[i + 1];
                }
            }

            bool buildBlock = false;
            if (ResourceManager::getRawAttribute(id, "buildBlock") != sol::nil) {
                if (ResourceManager::getRawAttribute(id, "buildBlock").as<std::string>() == "true")
                    buildBlock = true;
            }

            if (ResourceManager::getRawAttribute(id, "textureType") != sol::nil) {
                if (ResourceManager::getRawAttribute(id, "textureType").as<std::string>() == "animation") {
                    float animSpeed = 1;
                    if (ResourceManager::getRawAttribute(id, "animSpeed") != sol::nil)
                        animSpeed = ResourceManager::getRawAttribute(id, "animSpeed").as<float>();

                    if (ResourceManager::getRawAttribute(id, "synchronizedAnim") != sol::nil) {
                        if (ResourceManager::getRawAttribute(id, "synchronizedAnim").as<std::string>() == "true")
                            tiles.push_back(new MapTileAnimated(id, ResourceManager::getTexture(id), pos.x, pos.y,
                                    colorsInt, colorsVarInt, ResourceManager::getSyncAnimation(id), buildBlock, tileHeight));
                    }

                    else tiles.push_back(new MapTileAnimated(id, ResourceManager::getTexture(id), pos.x, pos.y,
                            colorsInt, colorsVarInt, sf::seconds(animSpeed), buildBlock, tileHeight));

                    continue;
                }
            }

            tiles.push_back(new MapTile(id, ResourceManager::getTexture(id), pos.x, pos.y,
                    colorsInt, colorsVarInt, buildBlock, tileHeight));
        }
    }
}

/**
 * Generating the plants on the map
 * @param const std::string& numOfResources
 */
void Map::generatePlants(const std::string& numOfResources) {
    std::string id, type;
    sf::Vector2i pos;

    unsigned short los;
    unsigned short probability[3];

    int index = 0, tileHeight = 0;
    int width = 1, height = 1;

    std::vector<MapTile*>selTiles;

    for (int y = 0; y < sizeY; y++) {
        for (int x = 0; x < sizeX; x++) {
            pos = Camera::getIsoPosition(sf::Vector2i(x+1, y));

            selTiles.clear();
            selTiles.emplace_back(tiles[index++]);
            type = (*selTiles.begin())->getId();
            //TODO: Change it
            if (type == terrainType["WATER"]) continue;

            pos.y -= ((*selTiles.begin())->getHeight() - 1) * 3;

            // Plants - details
            id = "";
            los = randInt(100);
            if (los <= 5) id = plantsType["FLOWERS" + std::to_string(randInt(1,4))];

            if (id != "") {
                bool buildBlock = false;
                if (ResourceManager::getRawAttribute(id, "buildBlock") != sol::nil) {
                    if (ResourceManager::getRawAttribute(id, "buildBlock").as<std::string>() == "true")
                        buildBlock = true;
                }

                width = 1;
                if (ResourceManager::getRawAttribute(id, "tileWidth") != sol::nil)
                    width = ResourceManager::getRawAttribute(id, "tileWidth").as<int>();

                height = 1;
                if (ResourceManager::getRawAttribute(id, "tileHeight") != sol::nil)
                    height = ResourceManager::getRawAttribute(id, "tileHeight").as<int>();

                if (ResourceManager::getRawAttribute(id, "textureType") != sol::nil) {
                    if (ResourceManager::getRawAttribute(id, "textureType").as<std::string>() == "animation") {
                        double anim_speed = 1;
                        if (ResourceManager::getRawAttribute(id, "animSpeed") != sol::nil)
                            anim_speed = ResourceManager::getRawAttribute(id, "animSpeed").as<double>();

                        details.push_back(new MapPlantAnimated(id, ResourceManager::getTexture(id), pos.x, pos.y,
                                width, height, sf::seconds(anim_speed), selTiles, buildBlock));
                    }

                    else details.push_back(new MapPlant(id, ResourceManager::getTexture(id), pos.x, pos.y, width, height, selTiles, buildBlock));
                }

                else details.push_back(new MapPlant(id, ResourceManager::getTexture(id), pos.x, pos.y, width, height, selTiles, buildBlock));
            }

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

            los = (unsigned short)randInt(100);

            if (los <= probability[0])
                id = plantsType["TREE"];
            else if (los <= probability[0]+probability[1])
                id = (randInt(100) <= 50) ? plantsType["BUSH"] : plantsType["BUSH_FRUIT"];
            else if (los <= probability[0]+probability[1]+probability[2])
                id = (randInt(100) <= 50) ? plantsType["BUSH_SMALL"] : plantsType["BUSH_SMALL_FRUIT"];

            if (id != "") {
                bool buildBlock = false;
                if (ResourceManager::getRawAttribute(id, "buildBlock") != sol::nil)
                if (ResourceManager::getRawAttribute(id, "buildBlock").as<std::string>() == "true")
                    buildBlock = true;

                width = 1;
                if (ResourceManager::getRawAttribute(id, "tileWidth") != sol::nil)
                    width = ResourceManager::getRawAttribute(id, "tileWidth").as<int>();

                height = 1;
                if (ResourceManager::getRawAttribute(id, "tileHeight") != sol::nil)
                    height = ResourceManager::getRawAttribute(id, "tileHeight").as<int>();

                bool centerPos = false;
                if (ResourceManager::getRawAttribute(id, "centerPos") != sol::nil) {
                    centerPos = (ResourceManager::getRawAttribute(id, "centerPos").as<std::string>() == "true");
                }

                if (ResourceManager::getRawAttribute(id, "textureType") != sol::nil) {
                    if (ResourceManager::getRawAttribute(id, "textureType").as<std::string>() == "animation") {
                        float anim_speed = 1;
                        if (ResourceManager::getRawAttribute(id, "animSpeed") != sol::nil)
                            anim_speed = ResourceManager::getRawAttribute(id, "animSpeed").as<float>();

                        objects.push_back(
                                new MapPlantAnimated(id, ResourceManager::getTexture(id), pos.x, pos.y, width, height,
                                                     sf::seconds(anim_speed), selTiles, buildBlock, centerPos));

                        //Adding animations
                        auto plant = dynamic_cast<MapPlantAnimated *>(*(objects.end() - 1));

                        for (int i = 1; i <= plant->getAnimation().texture.getRows(); i++) {
                            std::string prefix = "anim_" + std::to_string(i) + "_";
                            std::string name;
                            int frames = 1;

                            if (ResourceManager::getRawAttribute(id, prefix + "name") != sol::nil) {
                                name = ResourceManager::getRawAttribute(id, prefix + "name").as<std::string>();

                                if (ResourceManager::getRawAttribute(id, prefix + "frames") != sol::nil) {
                                    frames = ResourceManager::getRawAttribute(id, prefix + "frames").as<int>();

                                    plant->getAnimation().add(name, i - 1, frames);
                                }
                            }
                        }
                    }

                    else objects.push_back(new MapPlant(id, ResourceManager::getTexture(id), pos.x, pos.y, width, height, selTiles, buildBlock, centerPos));
                }

                else objects.push_back(new MapPlant(id, ResourceManager::getTexture(id), pos.x, pos.y, width, height, selTiles, buildBlock, centerPos));
            }
        }
    }
}

