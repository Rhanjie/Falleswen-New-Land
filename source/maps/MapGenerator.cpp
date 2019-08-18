#include <cmath>
#include "Map.h"
#include "../utilities/Noise.h"

/**
 * Generating tiles on the map
 */
void Map::generate() {
    tiles.clear();

    std::string id;
    sf::Vector2f pos = sf::Vector2f(0, 0);

    sol::table colors;
    sol::table colorsVar;
    int colorsInt[3];
    int colorsVarInt[3];

    Noise noise;
    float step = 50.f;

    std::vector<MapTile> tempTiles;

    switch(type) {
        case Map::CONTINENTS:
            noise.setFrequency(0.7f);
            noise.setOctaves(15);
            noise.setPersistence(0.5);
            step = 30.f;
            break;
        case Map::LAKES:
            noise.setFrequency(1.0f);
            noise.setOctaves(15);
            noise.setPersistence(0.5);
            step = 20.f;
            break;

        case Map::ISLANDS:
            noise.setFrequency(0.9f);
            noise.setOctaves(15);
            noise.setPersistence(0.5);
            step = 40.f;
            break;

        case Map::DESERT:
            noise.setFrequency(1);
            noise.setOctaves(15);
            noise.setPersistence(0.5);
            step = 30.f;
            break;
    }

    float posX;
    float posY;
    float height;
    float minHeight;
    sf::Vector2f waterHeight;

    for (int y = 0; y < sizeY; y++) {
        for (int x = 0; x < sizeX; x++) {
            posX = (float)x / step;
            posY = (float)y / step;
            height = noise.getValue(posX, posY);

            switch(type) {
                case Map::CONTINENTS:
                    minHeight = 0.45f;

                    if      (height <= minHeight)   id = "water";
                    else if (height <= 0.55f)       id = "sand";
                    else if (height <= 0.60f)       id = "dirt";
                    else                            id = "grass";

                    waterHeight = sf::Vector2f(0.15f, 0.25f);
                    break;

                case Map::LAKES:
                    minHeight = 0.35f;

                    if      (height <= minHeight)   id = "water";
                    else if (height <= 0.45f)       id = "sand";
                    else if (height <= 0.50f)       id = "dirt";
                    else                            id = "grass";

                    waterHeight = sf::Vector2f(0.15f, 0.35f);
                    break;

                case Map::ISLANDS:
                    minHeight = 0.55f;

                    if      (height <= minHeight)   id = "water";
                    else if (height <= 0.65f)       id = "sand";
                    else if (height <= 0.67f)       id = "dirt";
                    else                            id = "grass";

                    waterHeight = sf::Vector2f(0.15f, 0.25f);
                    break;

                case Map::DESERT:
                    minHeight = 0.25f;

                    if      (height <= minHeight)   id = "water";
                    else if (height <= 0.32f)       id = "grass";
                    else if (height <= 0.37f)       id = "dirt";
                    else                            id = "sand";

                    waterHeight = sf::Vector2f(0.15f, 0.25f);
                    break;
            }

            pos = Camera::getIsoPosition(sf::Vector2i(x,y));

            sol::state& lua = *ResourceManager::getInstance().getLuaHandle();
            if (lua[id] != sol::nil) {
                sol::table data = lua[id];

                if (data["colorBase"] != sol::nil) {
                    colors = data["colorBase"];

                    if (colors != sol::nil) {
                        for (unsigned int i = 0; i < colors.size() && i < 3; i++) {
                            colorsInt[i] = colors[i + 1];
                        }

                        if (id == "water") {
                            if (height <= waterHeight.x) {
                                colorsInt[0] -= 15;
                                colorsInt[1] -= 15;
                                colorsInt[2] -= 15;
                            }

                            if (height <= waterHeight.x / 2) {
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
                }
            }

            float newHeight = 0;
            if (id != "water" && height >= minHeight) {
                newHeight = ((height - minHeight) * 80) + randInt(-2, 2);
                colorsInt[0] += 50 - (int)newHeight;
            }

            if (colorsInt[0] < 0) colorsInt[0] = 0;
            if (colorsInt[1] < 0) colorsInt[1] = 0;
            if (colorsInt[2] < 0) colorsInt[2] = 0;

            if (colorsInt[0] > 255) colorsInt[0] = 255;
            if (colorsInt[1] > 255) colorsInt[1] = 255;
            if (colorsInt[2] > 255) colorsInt[2] = 255;

            bool isSynchronized = false;
            if (lua[id] != sol::nil) {
                sol::table data = lua[id];

                if (data["colorVariation"] != sol::nil) {
                    colorsVar = data["colorVariation"];

                    if (colorsVar != sol::nil) {
                        for (unsigned int i = 0; i < colorsVar.size() && i < 3; i++) {
                            colorsVarInt[i] = colorsVar[i + 1];
                        }
                    }
                }

                if (data["textureType"] != sol::nil && data.get<std::string>("textureType") == "animation") {
                    if (data["synchronizedAnim"] != sol::nil)
                        isSynchronized = data["synchronizedAnim"];
                }
            }

            tiles.emplace_back(MapTile((int)tiles.size(), id, ResourceManager::getTexture(id),
                    pos, this, colorsInt, colorsVarInt, isSynchronized, newHeight));
            heights.emplace_back(newHeight);
        }
    }

    this->generatePlants();
}

void Map::generatePlants() {
    for (auto& object : objects)
        delete object.second;

    objects.clear();

    std::string id;
    std::string type;
    sf::Vector2f pos;

    unsigned short los;
    unsigned short probability[3];

    int index = 0;

    std::vector<MapTile*>selTiles;

    for (int y = 0; y < sizeY; y++) {
        for (int x = 0; x < sizeX; x++) {
            pos = Camera::getIsoPosition(sf::Vector2i(x+1, y));

            selTiles.clear();
            selTiles.emplace_back(&tiles[index++]);

            if (selTiles.front()->getBuildBlock())
                continue;

            type = selTiles.front()->getType();
            pos.y -= ((*selTiles.begin())->getHeight());

            /** Flowers and details **/
            id = "";
            los = (unsigned short)randInt(100);
            if (type == "grass" && los <= 5) id = "flowers" + std::to_string(randInt(1,6));

            if (!id.empty()) {
                std::string uniqueId = id + std::to_string(objectIndex++);

                sol::state& lua = *ResourceManager::getInstance().getLuaHandle();

                bool isSynchronized = false;
                if (lua[id] != sol::nil) {
                    sol::table data = lua[id];

                    if (data["textureType"] != sol::nil && data["textureType"] == "animation") {
                        if (data["synchronizedAnim"] != sol::nil)
                            isSynchronized = data["synchronizedAnim"];
                    }
                }

                objects.insert(std::make_pair(uniqueId, new MapObject(id, uniqueId,
                        ResourceManager::getTexture(id), pos, this, selTiles, true, isSynchronized)));

                objects[uniqueId]->init();
            }

            /** Objects and plants **/
            id = "";

            if (resourcesNum == LITTLE) {
                if (type == "grass") {
                    probability[0] = 5;
                    probability[1] = 2;
                    probability[2] = 2;
                } else if (type == "dirt") {
                    probability[0] = 0;
                    probability[1] = 5;
                    probability[2] = 5;
                } else if (type == "sand") {
                    probability[0] = 0;
                    probability[1] = 0;
                    probability[2] = 0;
                }
            }
            else if (resourcesNum == NORMAL) {
                if (type == "grass") {
                    probability[0] = 20;
                    probability[1] = 5;
                    probability[2] = 5;
                } else if (type == "dirt") {
                    probability[0] = 0;
                    probability[1] = 10;
                    probability[2] = 2;
                } else if (type == "sand") {
                    probability[0] = 0;
                    probability[1] = 0;
                    probability[2] = 0;
                }
            }
            else if (resourcesNum == RICH) {
                if (type == "grass") {
                    probability[0] = 40;
                    probability[1] = 10;
                    probability[2] = 10;
                } else if (type == "dirt") {
                    probability[0] = 0;
                    probability[1] = 20;
                    probability[2] = 5;
                } else if (type == "sand") {
                    probability[0] = 0;
                    probability[1] = 0;
                    probability[2] = 0;
                }
            }

            los = (unsigned short)randInt(100);

            if (los < probability[0])
                id = "tree";

            else if (los < probability[0] + probability[1])
                id = (randInt(100) <= 50) ? "bush" : "fruitBush";

            else if (los <= probability[0] + probability[1] + probability[2])
                id = (randInt(100) <= 50) ? "smallBush" : "fruitSmallBush";

            if (this->type == Map::DESERT) {
                if (type == "sand" && randInt(100) > 95)
                    id = "cactus";
            }

            if (!id.empty()) {
                std::string uniqueId = id + std::to_string(objectIndex++);

                this->choiceGoodObjectType(id, uniqueId, pos, selTiles, nullptr);
            }
        }
    }
}

