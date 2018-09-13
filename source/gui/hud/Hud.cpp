#include "Hud.h"

void Hud::generateImage(Map &map, sf::Vector2u windowSize) {
    sf::Vector2u mapSize = sf::Vector2u(map.getMapSize());

    image.create(mapSize.x, mapSize.y, sf::Color::White);
    for (unsigned int y = 0; y < mapSize.y; y++) {
        for (unsigned int x = 0; x < mapSize.x; x++) {
            MapTile* tile = map.getTile(sf::Vector2f(Camera::getIsoPosition(sf::Vector2i(x + 1, y))));

            if (tile != nullptr) {
                if(tile->getId() == "terrain_grass")
                    image.setPixel(x, y, sf::Color(0, (sf::Uint8) randInt(210, 255), 0, alpha));

                else if(tile->getId() == "terrain_sand")
                    image.setPixel(x, y, sf::Color((sf::Uint8) randInt(200, 255), (sf::Uint8) randInt(200, 255), 0, alpha));

                else if(tile->getId() == "terrain_water")
                    image.setPixel(x, y, sf::Color(0, 0, (sf::Uint8) randInt(200, 255), alpha));

                MapPlant* object = tile->getObjectOnTile();
                if (object != nullptr)
                    image.setPixel(x, y, sf::Color(0, 150, 0, alpha));
            }
        }
    }

    texture = sf::Texture();
    texture.loadFromImage(image);

    sprite = sf::Sprite();
    sprite.setTexture(texture, true);
    sprite.setScale(3, 3);
    sprite.setTextureRect(sf::IntRect(0, 0, 60, 60));

    this->setWindowSize(windowSize);
    this->setMinimapSize(sf::Vector2u(60, 60));
}

void Hud::setPixel(unsigned int x, unsigned int y, sf::Color color) {
    image.setPixel(x, y, sf::Color(color.r, color.g, color.b, alpha));

    texture.loadFromImage(image);
    sprite.setTexture(texture, true);
}

void Hud::setAlpha(unsigned int alpha) {
    this->alpha = (sf::Uint8) alpha;
}

void Hud::scale(float scale) {
    sprite.scale(scale, scale);

    this->update();
}

void Hud::setWindowSize(sf::Vector2u windowSize) {
    this->windowSize = windowSize;

    this->update();
}

void Hud::update() {
    sprite.setPosition(this->windowSize.x - (sprite.getTextureRect().width * sprite.getScale().x) - 10 , 10);
}

void Hud::moveMinimap(int x, int y) {
    if (x < (int)(minimapSize.x / 2))
        x = (int)(minimapSize.x / 2);
    if (y < (int)(minimapSize.y / 2))
        y = (int)(minimapSize.y / 2);

    if (x > texture.getSize().x - (minimapSize.x / 2))
        x = texture.getSize().x - (minimapSize.x / 2);
    if (y > texture.getSize().y - (minimapSize.y / 2))
        y = texture.getSize().y - (minimapSize.y / 2);

    std::cout << minimapSize.x / sprite.getScale().y << " " << minimapSize.y / sprite.getScale().y << std::endl;

    sprite.setTextureRect(sf::IntRect(x - (minimapSize.x / 2), y - (minimapSize.y / 2), minimapSize.x, minimapSize.y));
}

sf::Sprite &Hud::getImage() {
    return sprite;
}

void Hud::setMinimapSize(sf::Vector2u minimapSize) {
    this->minimapSize = minimapSize;

    this->update();
}
