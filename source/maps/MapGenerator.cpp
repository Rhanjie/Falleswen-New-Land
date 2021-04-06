#include <cmath>
#include "Map.h"
#include "../utilities/external/Noise.h"
#include "../players/Player.h"

//TODO: Refactor this method
void Map::generate() {
    for (auto tile : tiles) {
        tile.setObjectOnTile(nullptr);
    }

    tiles.clear();

    std::string id;
    sf::Vector2f position;
    Noise noise;

    float step = 50.f;
    float height = 0.f;
    float minHeight = 0.f;

    //TODO: Move to lua scripts

    switch(type) {
        case Map::CONTINENTS:
            noise.setFrequency(0.7f);
            noise.setOctaves(15);
            noise.setPersistence(0.5);
            step = 50.f;
            break;
        case Map::LAKES:
            noise.setFrequency(0.9f);
            noise.setOctaves(15);
            noise.setPersistence(0.5);
            step = 45.f;
            break;

        case Map::ISLANDS:
            noise.setFrequency(0.9f);
            noise.setOctaves(15);
            noise.setPersistence(0.5);
            step = 40.f;
            break;

        case Map::DESERT:
            noise.setFrequency(0.7);
            noise.setOctaves(15);
            noise.setPersistence(0.5);
            step = 40.f;
            break;
    }

    step *= ((float)(size + 2) * 0.5f);

    for (int y = 0; y < sizeY; y++) {
        for (int x = 0; x < sizeX; x++) {
            height = noise.getValue(x / step, y / step);

            //TODO: Move to lua scripts

            switch(type) {
                case Map::CONTINENTS:
                    minHeight = 0.45f;

                    if      (height <= minHeight)   id = "water";
                    else if (height <= 0.55f)       id = "beach";
                    else                            id = "grass";

                    break;

                case Map::LAKES:
                    minHeight = 0.35f;

                    if      (height <= minHeight)   id = "water";
                    else if (height <= 0.44f)       id = "dirt";
                    else                            id = "grass";

                    break;

                case Map::ISLANDS:
                    minHeight = 0.55f;

                    if      (height <= minHeight)   id = "water";
                    else if (height <= 0.65f)       id = "beach";
                    else                            id = "grass";

                    break;

                case Map::DESERT:
                    minHeight = 0.25f;

                    if      (height <= minHeight)   id = "water";
                    else if (height <= 0.32f)       id = "grass";
                    else if (height <= 0.37f)       id = "dried_grass";
                    else                            id = "sand";

                    break;
            }

            position = Camera::getIsoPosition(sf::Vector2i(x,y));

            float newHeight = 0.f;
            float heightMultipler = 350 * ((float)(size + 2) * 0.6f);

            if (id != "water" && height >= minHeight) {
                newHeight = ((height - minHeight) * heightMultipler) /*+ randInt(-2, 2)*/;
            }

            tiles.emplace_back(MapTile((int)tiles.size(), id,
                    ResourceManager::getTexture(id), position, this, newHeight, heightMultipler / 100));

            if (id == "water") {
                auto color = ExColor(tiles.back().getBaseColor());
                color.r -= 150 - (height * 220) + randInt(-2, 2);
                color.g -= 100 - (height * 220) + randInt(-2, 2);
                color.b -= 100 - (height * 220) + randInt(-2, 2);

                tiles.back().setColor(color.getColor());
            }
        }
    }

    this->generatePlants();
}

//TODO: Refactor this method
void Map::generatePlants() {
    /*for (auto& object : objects)
        delete object.second;*/

    objects.clear();

    std::string id;
    std::string type;
    sf::Vector2f position;

    unsigned short random;
    unsigned short probability[4];

    int index = 0;

    std::vector<MapTile*>tileVector;
    MapTile* tile;

    for (int y = 0; y < sizeY; y++) {
        for (int x = 0; x < sizeX; x++) {
            position = Camera::getIsoPosition(sf::Vector2i(x+1, y));

            tile = &tiles[index++];
            if (tile->getBuildBlock())
                continue;

            type = tile->getType();
            position.y -= tile->getHeight();

<<<<<<< HEAD
            /** Flowers and details **/
            id = "";
            random = (unsigned short) randInt(100);

            if (type == "grass" && random <= 5)
                id = "flowers" + std::to_string(randInt(1,6));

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

                tileVector.clear();
                tileVector.emplace_back(tile);
                objects.insert(std::make_pair(uniqueId, new MapObject(id, uniqueId,
                        ResourceManager::getTexture(id), position, this, tileVector, true, isSynchronized)));

                objects[uniqueId]->init(hud);
            }

=======
>>>>>>> master
            /** Objects and plants **/
            id = "";

            //TODO: Move to lua scripts
            switch (resourcesNum) {
                case LITTLE: {
                    if (type == "grass") {
                        probability[0] = 5;
                        probability[1] = 2;
                        probability[2] = 2;
                        probability[3] = 5;
                    } else if (type == "dirt") {
                        probability[0] = 0;
                        probability[1] = 5;
                        probability[2] = 5;
                        probability[3] = 0;
                    } else if (type == "sand" || type == "beach") {
                        probability[0] = 0;
                        probability[1] = 0;
                        probability[2] = 0;
                        probability[3] = 0;
                    }

                    break;
                }

                case NORMAL: {
                    if (type == "grass") {
                        probability[0] = 20;
                        probability[1] = 5;
                        probability[2] = 5;
                        probability[3] = 5;
                    } else if (type == "dirt") {
                        probability[0] = 0;
                        probability[1] = 10;
                        probability[2] = 2;
                        probability[3] = 0;
                    } else if (type == "sand" || type == "beach") {
                        probability[0] = 0;
                        probability[1] = 0;
                        probability[2] = 0;
                        probability[3] = 0;
                    }

                    break;
                }

                case RICH: {
                    if (type == "grass") {
                        probability[0] = 40;
                        probability[1] = 10;
                        probability[2] = 10;
                        probability[3] = 5;
                    } else if (type == "dirt") {
                        probability[0] = 0;
                        probability[1] = 20;
                        probability[2] = 5;
                        probability[3] = 0;
                    } else if (type == "sand" || type == "beach") {
                        probability[0] = 0;
                        probability[1] = 0;
                        probability[2] = 0;
                        probability[3] = 0;
                    }

                    break;
                }
            }

            //TODO: Move to lua scripts
            random = (unsigned short) randInt(100);
            if (random < probability[0])
                id = "tree";

            else if (random < probability[0] + probability[1])
                id = (randInt(100) <= 50) ? "bush" : "fruitBush";

            else if (random <= probability[0] + probability[1] + probability[2])
                id = (randInt(100) <= 50) ? "smallBush" : "fruitSmallBush";

            else if (random <= probability[0] + probability[1] + probability[2] + probability[3])
                id = "flowers" + std::to_string(randInt(1,6));

            if (this->type == Map::DESERT) {
                if (type == "sand" && randInt(100) < 5) {
                    id = "cactus";
                }
            }

            if (!id.empty()) {
                std::string uniqueId = id + std::to_string(objectIndex++);

                tileVector.clear();
                tileVector.emplace_back(tile);
                this->choiceGoodObjectType(id, uniqueId, position, tileVector, nullptr);
            }
        }
    }
}

