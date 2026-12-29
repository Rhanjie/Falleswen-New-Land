#include "Minimap.h"
#include "../../maps/objects/buildings/MapBuilding.h"
#include <cmath>

void Minimap::generateImage(Map &map, sf::Vector2u windowSize) {
    mapSize = sf::Vector2u(map.getMapSize());
    MapTile* tile = nullptr;

    image.create(mapSize.x, mapSize.y, sf::Color::White);
    for (unsigned int y = 0; y < mapSize.y; y++) {
        for (unsigned int x = 0; x < mapSize.x; x++) {
            image.setPixel(x, y, sf::Color(0, 0, 0, alpha));
        }
    }

    texture = sf::Texture();
    texture.loadFromImage(image);

    sprite = sf::Sprite();
    sprite.setTexture(texture, true);

    this->scale(3);
    this->setWindowSize(windowSize);
}

void Minimap::setPixel(unsigned int x, unsigned int y, sf::Color color) {
    image.setPixel(x, y, sf::Color(color.r, color.g, color.b, alpha));

    texture.loadFromImage(image);
    sprite.setTexture(texture, false);
}

void Minimap::clearPixel(unsigned int x, unsigned int y, MapTile *tile) {
    sf::Color color = tile->getMinimapColor();

    if (tile->getType() == "water") {
        color -= sf::Color(100, 100, 30, 0);
    }

    MapObject* object = tile->getObjectOnTile();
    if (object != nullptr) {
        auto building = dynamic_cast<MapBuilding*>(object);

        color = (building != nullptr)
            ? building->getOwner()->getColor()
            : sf::Color(0, 150, 0, alpha);
    }

    color.a = alpha;

    image.setPixel(x, y, color);

    texture.loadFromImage(image);
    sprite.setTexture(texture, false);
}

void Minimap::setAlpha(unsigned int alpha) {
    this->alpha = (sf::Uint8) alpha;

    sf::Color newColor = sprite.getColor();
    newColor.a = this->alpha;

    sprite.setColor(newColor);
}

void Minimap::scale(float scale) {
    if (scale < 1 && sprite.getScale().x < 2)
        return;

    if (scale > 1 && sprite.getScale().x > 10)
        return;

    sprite.scale(scale, scale);

    auto width  = (unsigned int)(round((double)hudSize.x / sprite.getScale().x));
    auto height = (unsigned int)(round((double)hudSize.y / sprite.getScale().y));

    if (width > mapSize.x || height > mapSize.y) {
        if (width > mapSize.x)
            width = mapSize.x;

        if (height > mapSize.y)
            height = mapSize.y;

        sprite.setScale((float)hudSize.x / (float)width, (float)hudSize.y / (float)height);
    }

    sprite.setTextureRect(sf::IntRect(0, 0, (int)width, (int)height));
    textureRect = (sf::FloatRect)sf::IntRect(0, 0, (int)width, (int)height);

    this->setMinimapSize(sf::Vector2u(width, height));
}

void Minimap::setWindowSize(sf::Vector2u windowSize) {
    this->windowSize = windowSize;

    this->update();
}

void Minimap::update() {
}

void Minimap::moveMinimap(int x, int y) {
    if (x < minimapSize.x / 2 || x < 0)
        x = minimapSize.x / 2;
    if (y < minimapSize.y / 2 || y < 0)
        y = minimapSize.y / 2;

    if (x > texture.getSize().x - (minimapSize.x / 2))
        x = texture.getSize().x - (minimapSize.x / 2);
    if (y > texture.getSize().y - (minimapSize.y / 2))
        y = texture.getSize().y - (minimapSize.y / 2);

    sprite.setTextureRect(sf::IntRect(x - (minimapSize.x / 2), y - (minimapSize.y / 2), minimapSize.x, minimapSize.y));
    textureRect = (sf::FloatRect)sf::IntRect(x - (minimapSize.x / 2), y - (minimapSize.y / 2), minimapSize.x, minimapSize.y);
}

sf::Sprite &Minimap::getSprite() {
    return sprite;
}

sf::Sprite Minimap::getSpriteCopy() {
    return sprite;
}

void Minimap::setMinimapSize(sf::Vector2u minimapSize) {
    this->minimapSize = minimapSize;

    this->update();
}

sf::FloatRect Minimap::getTextureRect() {
    return textureRect;
}