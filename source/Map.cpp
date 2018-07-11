#include "Map.h"

Map::Map(sf::View* view) {
    terrainType["GRASS_FOREST"] = "terrain_grass_forest";
    terrainType["GRASS"] = "terrain_grass";
    terrainType["SAND"] = "terrain_sand";
    terrainType["WATER"] = "terrain_water";
    this->generate();
}

/**
 * Generating the map
 */
void Map::generate() {
    std::string id;
    int posX = 0, posY = 0;

    std::vector<std::string> v_colors;
    std::vector<std::string> v_colorsVar;
    int colorsInt[3];
    int colorsVarInt[3];

    for (int y = 0; y < this->sizeY; y++) {
        for (int x = 0; x < this->sizeX; x++) {
            int los = rand()%100;
            if (los <= 50) id = terrainType["GRASS_FOREST"];
            else if (los <= 60) id = terrainType["GRASS"];
            else if (los <= 70) id = terrainType["SAND"];
            else id = terrainType["WATER"];

            posX = (x - y) * Map::TILE_WIDTH  / 2;
            posY = (x + y) * Map::TILE_HEIGHT / 2;

            std::string posDiff = ResourceManager::getAttribute(id, "position_diff_y");
            if (posDiff != "") {
                posY += std::stoi(posDiff);
            }
            posDiff = ResourceManager::getAttribute(id, "position_diff_x");
            if (posDiff != "") {
                posX += std::stoi(posDiff);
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

            this->tiles.emplace_back(id, ResourceManager::getTexture(id), posX, posY, colorsInt, colorsVarInt);
        }
    }
}

/**
 * Updating the map
 * @param view
 */
void Map::update(sf::View &view) {
    this->serveInput(view);
}

/**
 * Displaying the map
 * @param sf::RenderWindow window
 */
void Map::render(sf::RenderWindow &window) {
    for (auto sprite : this->tiles) {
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
