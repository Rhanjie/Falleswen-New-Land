//
// Created by rhanjie on 24.10.2020.
//

#include "BackgroundLayer.h"

BackgroundLayer::BackgroundLayer(std::string textureId, sf::Vector2f offset, sf::Vector2f scrollingSpeed) {
    this->offset = offset;
    this->scrollingSpeed = scrollingSpeed;

    sprite.setTexture(ResourceManager::getTexture(textureId));
    sf::Vector2f size = sf::Vector2f(sprite.getTextureRect().width, sprite.getTextureRect().height);

    sprite.setOrigin(size.x / 2.0f, size.y / 2.0f);
}

void BackgroundLayer::setPosition(sf::Vector2f viewSize) {
    float newPositionX = viewSize.x / 2.0f + offset.x + currentScroll.x;
    float newPositionY = viewSize.y / 2.0f + offset.y + currentScroll.y;

    newPositionX = std::clamp(newPositionX, viewSize.x - sprite.getOrigin().x, sprite.getOrigin().x);
    newPositionY = std::clamp(newPositionY, viewSize.y - sprite.getOrigin().y, sprite.getOrigin().y);

    sprite.setPosition(newPositionX, newPositionY);
}

void BackgroundLayer::updatePosition(sf::Vector2f viewSize, sf::Vector2f mousePosition) {
    currentScroll.x = (mousePosition.x - viewSize.x / 2.0f) * scrollingSpeed.x * -1.0f;
    currentScroll.y = (mousePosition.y - viewSize.y / 2.0f) * scrollingSpeed.y * -1.0f;

    this->setPosition(viewSize);
}

void BackgroundLayer::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(sprite);
}
