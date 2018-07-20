#include "Map.h"

/**
 * Loading map assets
 */
Map::Map(/*sf::View* view*/) {
    terrainType["GRASS_FOREST"] = "terrain_grass_forest";
    terrainType["GRASS"] = "terrain_grass";
    terrainType["SAND"] = "terrain_sand";
    terrainType["WATER"] = "terrain_water";

    plantsType["BUSH_SMALL"] = "small_bush";
    plantsType["BUSH_SMALL_FRUIT"] = "fruit_small_bush";
    plantsType["BUSH"] = "bush";
    plantsType["BUSH_FRUIT"] = "fruit_bush";
    plantsType["TREE"] = "tree";
    plantsType["FLOWERS1"] = "flowers1";
    plantsType["FLOWERS2"] = "flowers2";
    plantsType["FLOWERS3"] = "flowers3";
    plantsType["FLOWERS4"] = "flowers4";

    generate();
    generatePlants();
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
void Map::generate() {
    std::string id;
    sf::Vector2i pos;

    std::vector<std::string> v_colors;
    std::vector<std::string> v_colorsVar;
    int colorsInt[3];
    int colorsVarInt[3];

    for (int y = 0; y < this->sizeY; y++) {
        for (int x = 0; x < this->sizeX; x++) {
            int los = rand()%100;
            if (los <= 30) id = terrainType["GRASS"];
            else if (los <= 40) id = terrainType["SAND"];
            else if (los <= 55) id = terrainType["WATER"];
            else id = terrainType["GRASS_FOREST"];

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

            if (ResourceManager::getAttribute(id, "texture_type") == "animation")
                tiles.push_back(new MapTileAnimated(id, ResourceManager::getTexture(id), pos.x, pos.y, colorsInt, colorsVarInt, sf::seconds(0.8)));

            else tiles.push_back(new MapTile(id, ResourceManager::getTexture(id), pos.x, pos.y, colorsInt, colorsVarInt));
        }
    }
}

/**
 * Generating the plants on map
 */
void Map::generatePlants() {
    std::string id, type;
    sf::Vector2i pos;
    int los;
    MapTile *selTile;

    for (int y = 0; y < this->sizeY; y++) {
        for (int x = 0; x < this->sizeX; x++) {
            pos = getIsoPos(sf::Vector2i(x,y));

            selTile = getTile(sf::Vector2f(pos.x, pos.y));
            if (selTile == nullptr) continue;

            type = selTile->getId();
            if (type == terrainType["WATER"]) continue;

            // Plants
            id = "";
            los = rand()%100;
            if (los <= 10 && getTile(sf::Vector2f(pos.x, pos.y))->getId() == terrainType["GRASS_FOREST"]) {
                if (rand()%100 <= 50) id = plantsType["BUSH_SMALL"];
                else id = plantsType["BUSH_SMALL_FRUIT"];
            }
            else if (los <= 20 && (type == terrainType["GRASS_FOREST"] || type == terrainType["GRASS"])) {
                if (rand()%100 <= 50) id = plantsType["BUSH"];
                else id = plantsType["BUSH_FRUIT"];
            }
            else if (los <= 30) id = plantsType["TREE"];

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
    this->serveInput(view);

    for (auto sprite : tiles) {
        sprite->update();
    }
    for (auto sprite : details) {
        sprite.update();
    }
    for (auto sprite : plants) {
        sprite.update();
    }
}

/**
 * Displaying the map
 * @param sf::RenderWindow window
 */
void Map::render(sf::RenderWindow &window) {
    for (auto sprite : tiles) {
        sprite->render(window);
    }
    for (auto sprite : details) {
        sprite.render(window);
    }
    for (auto sprite : plants) {
        sprite.render(window);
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
}

/**
 * Change ID and texture of the selected map tile
 * @param MapTile orgTile
 * @param int newId
 */
/*void Map::setTile(MapTile *orgTile, std::string newId) {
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

    if (ResourceManager::getAttribute(newId, "texture_type") == "animation") {
        auto test = new MapTileAnimated(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt,
                            sf::seconds(0.8));

        //orgTile = &test;
        auto test2 = dynamic_cast<MapTile*>(test);
        *orgTile = *test2;
    }
    else orgTile = new MapTile(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt);

    //if(ResourceManager::getAttribute(orgTile->getId(), "texture_type") == "animation")
        //*orgTile = MapTileAnimated(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt);

    //*orgTile = MapTile(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt);
}*/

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
        auto test = new MapTileAnimated(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt,
                                        sf::seconds(0.8));

        (*it) = test;
        //auto test2 = dynamic_cast<MapTile*>(test);
        //*(*it) = *test2;
    }
    else (*it) = new MapTile(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt);

    //if(ResourceManager::getAttribute(orgTile->getId(), "texture_type") == "animation")
    //*orgTile = MapTileAnimated(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt);

    //*orgTile = MapTile(newId, ResourceManager::getTexture(newId), x, y, colorsInt, colorsVarInt);
}



/**
 * Serving the input for map transformation
 * @param view
 */
void Map::serveInput(sf::View &view) {
    //TODO: Add deltaTime support and some Speed variable
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        view.move(0, -1);

    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        view.move(0, 1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        view.move(1, 0);

    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        view.move(-1, 0);
}
