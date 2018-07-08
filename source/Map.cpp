#include "Map.h"

/**
 * Loading map assets
 */
Map::Map(sf::View* view) {
    //TODO: Waiting for ResourceManager
    std::string textures[] = {
        "./assets/map/terrain1.png",
        "./assets/map/terrain2.png",
        "./assets/map/terrain3.png",
        "./assets/map/terrain4.png",
    };

    sf::Texture tmp;
    for (auto &t : textures) {
        if (!tmp.loadFromFile(t)) {
            Logger::error("Cannot load texture from file! [" + t + "]");
        }
        this->textures.push_back(tmp);
    }

    this->generate();
}

/**
 * Generating the map
 */
void Map::generate() {
    int id, posX = 0, posY = 0;

    for (int y = 0; y < this->sizeY; y++) {
        for (int x = 0; x < this->sizeX; x++) {
            id = rand()%4 + 1;

            posX = (x - y) * Map::TILE_WIDTH  / 2;
            posY = (x + y) * Map::TILE_HEIGHT / 2;

            this->tiles.emplace_back(id, this->textures[id-1], posX, posY);
        }
    }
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
void Map::setTile(MapTile orgTile, int newId) {
    orgTile.setId(newId);
    orgTile.setSprite(this->textures[newId-1]);
}