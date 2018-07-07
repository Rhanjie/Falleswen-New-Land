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

            posX = x*this->tileWidth;
            if ((y+1)%2 == 0) {
                posX += this->tileWidth/2;
            }

            this->tiles.emplace_back(id, this->textures[id-1], posX, posY);
        }
        posY += this->tileHeight/2;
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
 * Get the map tile from the given position (in px) - NOT TESTED YET
 * @param sf::Vector2f pos
 * @return MapTile*|nullptr
 */
MapTile* Map::getTile(sf::Vector2f pos) {
    //TODO: Convert screen position to isometric
    sf::FloatRect bound(pos, sf::Vector2f(1,1));

    for (MapTile &tile : tiles) {
        if (tile.getSprite().getGlobalBounds().intersects(bound)) {
            return &tile;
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