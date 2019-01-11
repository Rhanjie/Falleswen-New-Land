#include "MapRenderedObject.h"

MapRenderedObject::MapRenderedObject(const std::string &type, const ExTexture &texture, sf::Vector2f position)
    : type(type) {
    if(texture.getType() == "multi")
        sprite = ResourceManager::getMultiSprite(type).getRandomSprite();

    else sprite.setTexture(texture);

    sprite.setPosition(position);
    this->loadLuaValues(texture);
}

MapRenderedObject::~MapRenderedObject() {
    std::cout << "~MapRenderedObject::MapRenderedObject() --> " << type << "\n";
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

//TODO: Deprecated
void MapRenderedObject::setType(const std::string &type) {
    this->type = type;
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
        sprite.move(0, ResourceManager::getRawAttribute(type, "positionDiffY").as<int>());

    if (ResourceManager::getRawAttribute(type, "positionDiffX") != sol::nil)
        sprite.move(ResourceManager::getRawAttribute(type, "positionDiffX").as<int>(), 0);
}

void MapRenderedObject::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(this->sprite);
}

sf::Vector2i MapRenderedObject::getSize() const {
    return sf::Vector2i(
            (int)sprite.getGlobalBounds().width  / 2,
            (int)sprite.getGlobalBounds().height / 2);
}

//TODO: Optimize sort method
bool MapRenderedObject::isHigherThanFirst(MapRenderedObject *first, MapRenderedObject *second) {
    float firstY = first->getPosition().y + first->getSize().y * 2;
    float secondY = second->getPosition().y + second->getSize().y * 2;

    return ((firstY  < secondY) || (firstY == secondY &&
    (first->getSize().x < second->getSize().x || first->getSize().y < second->getSize().y)));
}
