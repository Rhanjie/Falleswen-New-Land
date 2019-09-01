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

    ///główne ustawienie zróżnicowania terenu, domyślnie jest 1.0f
    if      (type == "CONTINENTS")  noise.setFrequency(0.5f);
    else if (type == "LAKES")       noise.setFrequency(1);
    else if (type == "ISLANDS")     noise.setFrequency(0.7f);
    else if (type == "ARCHIPELAGO") noise.setFrequency(1);

    float posX, posY, step = 50.f, height;
    sf::Vector3f minTerrainHeight;
    sf::Vector2f waterHeight;
    int tileHeight = 0;

    for (int y = 0; y < sizeY; y++) {
        for (int x = 0; x < sizeX; x++) {
            /**
             * w większości im mniejszy krok, tym większe zróżnicowanie terenu
             * np. stały ląd ma większy krok, niż archipelag
             * albo wyspy na dużej mapie mają większy krok, niż na małej mapie, bo wyszedłby archipelag ;)
             **/
            if (size == "SMALL") {
                if      (type == "CONTINENTS")  step = 30.f;
                else if (type == "LAKES")       step = 15.f;
                else if (type == "ISLANDS")     step = 13.5f;
                else if (type == "ARCHIPELAGO") step = 8.5f;
            }

            else if (size == "MEDIUM") {
                if      (type == "CONTINENTS")  step = 50.f;
                else if (type == "LAKES")       step = 25.f;
                else if (type == "ISLANDS")     step = 20.f;
                else if (type == "ARCHIPELAGO") step = 15.5f;
            }

            else if (size == "BIG") {
                if      (type == "CONTINENTS")  step = 50.f;
                else if (type == "LAKES")       step = 35.5f;
                else if (type == "ISLANDS")     step = 20.f;
                else if (type == "ARCHIPELAGO") step = 19.5f;
            }

            else if (size == "HUGE") {
                if      (type == "CONTINENTS")  step = 90.f;
                else if (type == "LAKES")       step = 50.f;
                else if (type == "ISLANDS")     step = 35.f;
                else if (type == "ARCHIPELAGO") step = 25.f;
            }

            else step = 50.f;

            posX = (float)x / step;
            posY = (float)y / step;
            height = noise.getValue(posX, posY);

            //height to wysokość terenu, i tak na stałym lądzie woda jest bardzo nisko (15% max wysokości),
            //ale już na wyspiarskim woda jest wysoko (50-60% max wysokości)
            if (type == "CONTINENTS") {
                if      (height <= 0.15f)   id = "water";
                else if (height <= 0.25f)   id = "sand";
                else if (height <= 0.55f)   id = "dirt";
                else                        id = "grass";

                minTerrainHeight = sf::Vector3f(0.25f, 0.55f, 0.7f);
                waterHeight = sf::Vector2f(0.08f, 0.13f);
            }
            else if (type == "LAKES") {
                if      (height <= 0.35f)   id = "water";
                else if (height <= 0.55f)   id = "sand";
                else if (height <= 0.65f)   id = "dirt";
                else                        id = "grass";

                minTerrainHeight = sf::Vector3f(0.55f, 0.65f, 0.85f);
                waterHeight = sf::Vector2f(0.15f, 0.30f);
            }
            else if (type == "ISLANDS") {
                if      (height <= 0.50f)   id = "water";
                else if (height <= 0.65f)   id ="sand";
                else                        id = "grass";

                minTerrainHeight = sf::Vector3f(0.65f, 0.85f, 1.0f);
                waterHeight = sf::Vector2f(0.30f, 0.45f);
            }
            else if (type == "ARCHIPELAGO") {
                if      (height <= 0.60f)   id = "water";
                else if (height <= 0.75f)   id = "sand";
                else                        id = "grass";

                minTerrainHeight = sf::Vector3f(0.75f, 1.0f, 1.0f);
                waterHeight = sf::Vector2f(0.40f, 0.55f);
            }
            else {
                id = "grass";

                minTerrainHeight = sf::Vector3f(1.0f, 1.0f, 1.0f);
                waterHeight = sf::Vector2f(0.0f, 1.0f);

                Logger::error("Unknown type of map terrain (style)");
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

            if (id != "water" && height >= minTerrainHeight.x) {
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

            tiles.emplace_back(MapTile(id, ResourceManager::getTexture(id),
                    pos, this, colorsInt, colorsVarInt, isSynchronized, tileHeight));
        }
    }

    this->generatePlants();
}

void Map::generatePlants() {
    for (auto& object : objects)
        delete object.second;

    objects.clear();
    details.clear();

    std::string id;
    std::string type;
    sf::Vector2f pos = sf::Vector2f(0, 0);

    unsigned short los;
    unsigned short probability[3];

    int index = 0;
    int tileHeight = 0;

    std::vector<MapTile*>selTiles;

    for (int y = 0; y < sizeY; y++) {
        for (int x = 0; x < sizeX; x++) {
            pos = Camera::getIsoPosition(sf::Vector2i(x+1, y));

            selTiles.clear();
            selTiles.emplace_back(&tiles[index++]);
            type = (*selTiles.begin())->getType();

            if (type == "water") continue;
            pos.y -= ((*selTiles.begin())->getHeight() - 1) * 3;

            /** Flowers and details **/
            id = "";
            los = (unsigned short)randInt(100);
            if (los <= 5) id = "flowers" + std::to_string(randInt(1,6));

            if (!id.empty()) {
                std::string uniqueId = id + std::to_string(objectIndex++);

                sol::state& lua = *ResourceManager::getInstance().getLuaHandle();

                bool isSynchronized = false;
                if (lua[id] != sol::nil) {
                    sol::table data = lua[id];

                    if (data["textureType"] != sol::nil && data["textureType"] == (const char *)"animation") {
                        if (data["synchronizedAnim"] != sol::nil)
                            isSynchronized = data["synchronizedAnim"];
                    }
                }

                details.emplace_back(MapObject(id, uniqueId, ResourceManager::getTexture(id),
                        pos, this, selTiles, false, isSynchronized));
            }

            /** Objects and plants **/
            id = "";

            if (numOfResources == "LITTLE") {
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
                    probability[2] = 1;
                }
            }
            else if (numOfResources == "MEDIUM") {
                if (type == "grass") {
                    probability[0] = 20;
                    probability[1] = 5;
                    probability[2] = 5;
                } else if (type == "dirt") {
                    probability[0] = 0;
                    probability[1] = 10;
                    probability[2] = 10;
                } else if (type == "sand") {
                    probability[0] = 0;
                    probability[1] = 0;
                    probability[2] = 5;
                }
            }
            else if (numOfResources == "HIGH") {
                if (type == "grass") {
                    probability[0] = 40;
                    probability[1] = 10;
                    probability[2] = 10;
                } else if (type == "dirt") {
                    probability[0] = 0;
                    probability[1] = 20;
                    probability[2] = 20;
                } else if (type == "sand") {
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
                id = "tree";

            else if (los <= probability[0]+probability[1])
                id = (randInt(100) <= 50) ? "bush" : "fruitBush";

            else if (los <= probability[0]+probability[1]+probability[2])
                id = (randInt(100) <= 50) ? "smallBush" : "fruitSmallBush";

            if (!id.empty()) {
                std::string uniqueId = id + std::to_string(objectIndex++);

                this->choiceGoodObjectType(id, uniqueId, pos, selTiles, nullptr);
            }
        }
    }
}

