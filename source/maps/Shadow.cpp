#include "Shadow.h"
#include "../utilities/graphics/ResourceManager.h"

Shadow::Shadow(sf::Vector2f position, sf::Vector2f offset, Map* mapHandle, float scale)
    : MapRenderedObject("shadow", ResourceManager::getTexture("shadow"), position, mapHandle) {

    this->offset = offset;
    sprite.setOrigin(7,3);

    if (scale != 0)
        sprite.setScale(scale, scale);

    sprite.setColor(sf::Color(255,255,255,140));
    sprite.setPosition(position + offset);
}

void Shadow::setPosition(sf::Vector2f newPosition) {
    sprite.setPosition(newPosition + offset);
}
