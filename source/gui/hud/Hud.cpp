#include "Hud.h"

void Hud::generateImage(Map &map) {
    sf::Vector2i mapSize = map.getMapSize();

    image.create(mapSize.x, mapSize.y, sf::Color::White);
    for (int y = 0; y < mapSize.y; y++) {
        for (int x = 0; x < mapSize.x; x++) {
            MapTile* tile = map.getTile(sf::Vector2f(Camera::getIsoPosition(sf::Vector2i(x, y))));

            if (tile != nullptr) {
                if(tile->getId() == "terrain_grass")
                    image.setPixel(x, y, sf::Color::Green);

                else if(tile->getId() == "terrain_sand")
                    image.setPixel(x, y, sf::Color::Yellow);

                else if(tile->getId() == "terrain_water")
                    image.setPixel(x, y, sf::Color::Blue);
            }
        }
    }

    texture = sf::Texture();
    texture.loadFromImage(image);

    sprite = sf::Sprite();
    sprite.setTexture(texture, true);

    sprite.setPosition(550, 10);
    sprite.setScale(3, 3);
}

sf::Sprite &Hud::getImage() {
    return sprite;
}
