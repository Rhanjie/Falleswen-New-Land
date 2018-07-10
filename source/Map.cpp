#include "Map.h"

/**
 * Loading map assets
 */
Map::Map(sf::View* view) {
    this->generate();
}

/**
 * Generating the map
 */
void Map::generate() {
    std::string id;
    int posX = 0, posY = 0;

    for (int y = 0; y < this->sizeY; y++) {
        for (int x = 0; x < this->sizeX; x++) {
            id = "terrain" + std::to_string(rand()%4 + 1);

            posX = (x - y) * Map::TILE_WIDTH  / 2;
            posY = (x + y) * Map::TILE_HEIGHT / 2;

            this->tiles.emplace_back(id, ResourceManager::getTexture(id), posX, posY);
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
void Map::setTile(MapTile orgTile, std::string newId) {
    orgTile.setId(newId);
    orgTile.setSprite(ResourceManager::getTexture(newId));
}

/**
 * Serving the input for map transformation
 * @param view
 */
void Map::serveInput(sf::View &view) {
    //TODO: Add deltaTime support
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        view.move(0, -1);

    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        view.move(0, 1);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        view.move(1, 0);

    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        view.move(-1, 0);
}
