#include "BackgroundLayer.h"

BackgroundLayer::BackgroundLayer(std::string textureId, sf::Vector2f offset, sf::Vector2f scrollingSpeed) {
    this->offset = offset;
    this->scrollingSpeed = scrollingSpeed;

    shape.setTexture(&ResourceManager::getTexture(textureId));
    sf::Vector2f size = sf::Vector2f(shape.getTextureRect().width, shape.getTextureRect().height);

    shape.setOrigin(size.x / 2.0f, size.y / 2.0f);
}

void BackgroundLayer::setSize(sf::Vector2f viewSize) {
    shape.setSize(sf::Vector2f(viewSize.x * 1.5, viewSize.y * 1.5));

    sf::Vector2f size = sf::Vector2f(shape.getGlobalBounds().width, shape.getGlobalBounds().height);
    shape.setOrigin(size.x / 2.0f, size.y / 2.0f);

    /*sf::Vector2f scaleFactor = sf::Vector2f();

    //if (sprite.getTextureRect().width <= viewSize.x) {
        scaleFactor.x = sprite.getGlobalBounds().width / viewSize.x;
    //}

    //if (sprite.getTextureRect().height <= viewSize.y) {
        scaleFactor.y = sprite.getGlobalBounds().height / viewSize.y;
    //}

    if (scaleFactor != sf::Vector2f()) {
        std::cout << scaleFactor.x << " , " << scaleFactor.y << "\n";

        sprite.setScale(scaleFactor.x / sprite.getScale().x, scaleFactor.y / sprite.getScale().y);
    }*/
}

void BackgroundLayer::setPosition(sf::Vector2f viewSize) {
    float newPositionX = viewSize.x / 2.0f + offset.x + currentScroll.x;
    float newPositionY = viewSize.y / 2.0f + offset.y + currentScroll.y;

    newPositionX = std::clamp(newPositionX, viewSize.x - shape.getOrigin().x, shape.getOrigin().x);
    newPositionY = std::clamp(newPositionY, viewSize.y - shape.getOrigin().y, shape.getOrigin().y);

    if (shape.getGlobalBounds().width <= viewSize.x) {
        newPositionX = 0;
    }

    if (shape.getGlobalBounds().height <= viewSize.y) {
        newPositionY = 0;
    }

    shape.setPosition(newPositionX, newPositionY);
}

void BackgroundLayer::updatePosition(sf::Vector2f viewSize, sf::Vector2f mousePosition) {
    currentScroll.x = (mousePosition.x - viewSize.x / 2.0f) * scrollingSpeed.x * -1.0f;
    currentScroll.y = (mousePosition.y - viewSize.y / 2.0f) * scrollingSpeed.y * -1.0f;

    this->setPosition(viewSize);
}

void BackgroundLayer::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(shape);
}
