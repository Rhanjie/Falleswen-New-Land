#include "Minimap.h"

void Minimap::generateImage(Map &map, sf::Vector2u windowSize) {
    sf::Vector2u mapSize = sf::Vector2u(map.getMapSize());
    MapTile* tile = nullptr;

    image.create(mapSize.x, mapSize.y, sf::Color::White);
    for (unsigned int y = 0; y < mapSize.y; y++) {
        for (unsigned int x = 0; x < mapSize.x; x++) {
            //tile = map.getTile(Camera::getIsoPosition(sf::Vector2i(x, y)));
            tile = map.getTile(y * mapSize.x + x);

            if (tile != nullptr) {
                this->clearPixel(x, y, tile->getType());

                std::string objectId = tile->getObjectIdOnTile();
                if (!objectId.empty())
                    image.setPixel(x, y, sf::Color(0, 150, 0, alpha));
            }
        }
    }

    unsigned mWidth = 63, mHeight = 59;

    texture = sf::Texture();
    texture.loadFromImage(image);

    sprite = sf::Sprite();
    sprite.setTexture(texture, true);
    sprite.setScale(3, 3);
    sprite.setTextureRect(sf::IntRect(0, 0, mWidth, mHeight));

    this->setWindowSize(windowSize);
    this->setMinimapSize(sf::Vector2u(mWidth, mHeight));
}

void Minimap::setPixel(unsigned int x, unsigned int y, sf::Color color) {
    image.setPixel(x, y, sf::Color(color.r, color.g, color.b, alpha));

    texture.loadFromImage(image);
    sprite.setTexture(texture, true);
}

void Minimap::clearPixel(unsigned int x, unsigned int y, const std::string &id) {
    if (id == "grass")
        image.setPixel(x, y, sf::Color(0, (sf::Uint8)randInt(210, 255), 0, alpha));

    else if (id == "sand")
        image.setPixel(x, y, sf::Color((sf::Uint8)randInt(200, 255), (sf::Uint8)randInt(200, 255), 0, alpha));

    else if (id == "dirt")
        image.setPixel(x, y, sf::Color((sf::Uint8)randInt(130, 170), (sf::Uint8)randInt(70, 85), (sf::Uint8)randInt(20, 40), alpha));

    else if (id == "water")
        image.setPixel(x, y, sf::Color(0, 0, (sf::Uint8)randInt(200, 255), alpha));

    texture.loadFromImage(image);
    sprite.setTexture(texture, true);
}

void Minimap::setAlpha(unsigned int alpha) {
    this->alpha = (sf::Uint8) alpha;

    sf::Color newColor = sprite.getColor();
    newColor.a = this->alpha;

    sprite.setColor(newColor);
}

void Minimap::scale(float scale) {
    sprite.scale(scale, scale);

    this->update();
}

void Minimap::setWindowSize(sf::Vector2u windowSize) {
    this->windowSize = windowSize;

    this->update();
}

void Minimap::update() {
    sprite.setPosition(this->windowSize.x - (sprite.getTextureRect().width  * sprite.getScale().x) - 42,
                       this->windowSize.y - (sprite.getTextureRect().height * sprite.getScale().y) - 17);
}

void Minimap::moveMinimap(unsigned int x, unsigned int y) {
    if (x < (int)(minimapSize.x / 2))
        x = (int)(minimapSize.x / 2);
    if (y < (int)(minimapSize.y / 2))
        y = (int)(minimapSize.y / 2);

    if (x > texture.getSize().x - (minimapSize.x / 2))
        x = texture.getSize().x - (minimapSize.x / 2);
    if (y > texture.getSize().y - (minimapSize.y / 2))
        y = texture.getSize().y - (minimapSize.y / 2);

    sprite.setTextureRect(sf::IntRect(x - (minimapSize.x / 2), y - (minimapSize.y / 2), minimapSize.x, minimapSize.y));
}

sf::Sprite &Minimap::getImage() {
    return sprite;
}

sf::Sprite Minimap::getConstImage() const {
    return sprite;
}

void Minimap::setMinimapSize(sf::Vector2u minimapSize) {
    this->minimapSize = minimapSize;

    this->update();
}
