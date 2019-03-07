#include "MapRenderedObject.h"
#include "Map.h"

MapRenderedObject::MapRenderedObject(const std::string &type, const ExTexture &texture, sf::Vector2f position, Map* mapHandle)
    : type(type) {
    if (texture.getType() == "multi")
        sprite = *ResourceManager::getMultiSprite(type).getRandomSprite();

    else sprite.setTexture(texture);

    sprite.setPosition(position);
    this->loadLuaValues(texture);

    this->mapHandle = mapHandle;
}

MapRenderedObject::~MapRenderedObject() {
}

sf::Sprite &MapRenderedObject::getSprite() {
    return sprite;
}

/*void MapRenderedObject::setSprite(const sf::Texture &texture) {
    //sprite.setTexture(texture);
    //sprite = ResourceManager::getMultiSprite(id).getRandomSprite();
}*/

std::string MapRenderedObject::getType() const {
    return type;
}

sf::Vector2f MapRenderedObject::getPosition() const{
    return sprite.getPosition();
}

sf::Vector2f MapRenderedObject::getCenterPosition() const {
    return sf::Vector2f(sprite.getPosition().x + sprite.getGlobalBounds().width / 2, sprite.getPosition().y + sprite.getGlobalBounds().height / 2);
}

void MapRenderedObject::setPosition(sf::Vector2f newPosition) {
    sprite.setPosition(newPosition);
}

void MapRenderedObject::setDefaultColor() {
    normalColor = sprite.getColor();
}

void MapRenderedObject::resetColor() {
    sprite.setColor(normalColor);
}

void MapRenderedObject::loadLuaValues(const ExTexture &texture) {
    if (ResourceManager::getRawAttribute(type, "positionDiffY") != sol::nil)
        positionDiff.y = ResourceManager::getRawAttribute(type, "positionDiffY").as<float>();

    if (ResourceManager::getRawAttribute(type, "positionDiffX") != sol::nil)
        positionDiff.x = ResourceManager::getRawAttribute(type, "positionDiffX").as<float>();

    sprite.move(positionDiff);
}

void MapRenderedObject::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(this->sprite);
}

sf::Vector2i MapRenderedObject::getSize() const {
    return sf::Vector2i(
            (int)sprite.getGlobalBounds().width  / 2,
            (int)sprite.getGlobalBounds().height / 2);
}

Map *MapRenderedObject::getMapHandle() {
    return mapHandle;
}
