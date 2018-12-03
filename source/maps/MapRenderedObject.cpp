#include "MapRenderedObject.h"

MapRenderedObject::MapRenderedObject(const std::string &id, const ExTexture &texture, sf::Vector2f position)
    : id(id), position(position) {
    this->loadLuaValues(texture);

    if(texture.getType() == "multi")
        sprite = ResourceManager::getMultiSprite(id).getRandomSprite();

    else sprite.setTexture(texture);

    sprite.setPosition(this->position);
}

sf::Sprite &MapRenderedObject::getSprite() {
    return sprite;
}

/*void MapRenderedObject::setSprite(const sf::Texture &texture) {
    //sprite.setTexture(texture);
    //sprite = ResourceManager::getMultiSprite(id).getRandomSprite();
}*/

std::string MapRenderedObject::getId() const {
    return id;
}

void MapRenderedObject::setId(const std::string &id) {
    this->id = id;
}

sf::Vector2f MapRenderedObject::getPosition() const{
    return position;
}

void MapRenderedObject::setPosition(sf::Vector2f pos) {
    position = pos;
    getSprite().setPosition(position);
}

void MapRenderedObject::setDefaultColor() {
    normalColor = sprite.getColor();
}

void MapRenderedObject::resetColor() {
    sprite.setColor(normalColor);
}

void MapRenderedObject::loadLuaValues(const ExTexture &texture) {
    if (ResourceManager::getRawAttribute(id, "positionDiffY") != sol::nil)
        position.y += ResourceManager::getRawAttribute(id, "positionDiffY").as<int>();

    if (ResourceManager::getRawAttribute(id, "positionDiffX") != sol::nil)
        position.x += ResourceManager::getRawAttribute(id, "positionDiffX").as<int>();
}

void MapRenderedObject::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(this->sprite);
}
