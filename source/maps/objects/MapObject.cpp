#include "MapObject.h"
#include "../Map.h"

MapObject::MapObject(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                     Map* mapHandle, std::vector<MapTile*> &tilesUnder, bool registerOnTile)
    : MapRenderedObject(type, texture, position, mapHandle) {
    this->loadLuaValues(texture);

    this->uniqueId = uniqueId;
    this->textureSize = sf::Vector2i(texture.getWFrame(), texture.getHFrame());
    this->tilesUnder = tilesUnder;

    if (registerOnTile) {
        for (auto tile : this->tilesUnder)
            tile->setObjectOnTile(this);
    }

    this->setCenteredPosition(sprite.getPosition(), centerPosition);

    if (texture.getType() == "multi")
        maxLevel = ResourceManager::getMultiSprite(type).getColumns();
    else maxLevel = 1;

    this->setLevel(1);
}

void MapObject::setCenteredPosition(sf::Vector2f position, bool centered) {
    float newX = sprite.getPosition().x - textureSize.x / 2;
    float newY = sprite.getPosition().y - textureSize.y;
    int yAdjustment = 0;

    for(auto tile : this->tilesUnder) {
        if (yAdjustment > tile->getHeight())
            yAdjustment = tile->getHeight();
    }

    this->setPosition(sf::Vector2f(newX, newY + yAdjustment));
}

void MapObject::update() {
    MapRenderedObject::update();
}

std::string MapObject::getUniqueId() {
    return uniqueId;
}

sf::Vector2i MapObject::getTiledSize() {
    return tiledSize;
}

bool MapObject::getBuildBlock() {
    return buildBlock;
}

std::vector<MapTile*> MapObject::getTilesUnder() {
    return tilesUnder;
}

void MapObject::loadLuaValues(const ExTexture &texture) {
    if (ResourceManager::getRawAttribute(type, "movingBlock") != sol::nil)
        movingBlock = (ResourceManager::getRawAttribute(type, "movingBlock").as<std::string>() == "true");

    if (ResourceManager::getRawAttribute(type, "buildBlock") != sol::nil)
        buildBlock = (ResourceManager::getRawAttribute(type, "buildBlock").as<std::string>() == "true");

    if (ResourceManager::getRawAttribute(type, "tileWidth") != sol::nil)
        tiledSize.x = ResourceManager::getRawAttribute(type, "tileWidth").as<int>();

    if (ResourceManager::getRawAttribute(type, "tileHeight") != sol::nil)
        tiledSize.y = ResourceManager::getRawAttribute(type, "tileHeight").as<int>();

    if (ResourceManager::getRawAttribute(type, "centerPos") != sol::nil)
        centerPosition = (ResourceManager::getRawAttribute(type, "centerPos").as<std::string>() == "true");

    if (ResourceManager::getRawAttribute(type, "useShadow") != sol::nil &&
        ResourceManager::getRawAttribute(type, "useShadow").as<std::string>() == "true") {
        if (ResourceManager::getRawAttribute(type, "shadowX") != sol::nil &&
            ResourceManager::getRawAttribute(type, "shadowY") != sol::nil) {
            float shadowScale = 0;
            if (ResourceManager::getRawAttribute(type, "shadowScale") != sol::nil) {
                shadowScale = ResourceManager::getRawAttribute(type, "shadowScale").as<float>();
            }
            shadow = new Shadow(
                ResourceManager::getTexture(type + "_shadow"), sf::Vector2f(
                    sprite.getPosition().x + ResourceManager::getRawAttribute(type, "shadowX").as<int>(),
                    sprite.getPosition().y + ResourceManager::getRawAttribute(type, "shadowY").as<int>()
                ),
                this->getMapHandle(),
                shadowScale
            );
        }
    }

    if (ResourceManager::getRawAttribute(type, "colorVariation") != sol::nil) {
        auto colorVariation = ResourceManager::getRawAttribute(type, "colorVariation").as<sol::table>();
        sf::Color color(200,200,200);
        color.r += randInt(-static_cast<int>(colorVariation[0]), static_cast<int>(colorVariation[0]));
        color.g += randInt(-static_cast<int>(colorVariation[1]), static_cast<int>(colorVariation[1]));
        color.b += randInt(-static_cast<int>(colorVariation[2]), static_cast<int>(colorVariation[2]));
        sprite.setColor(color);
    }
}

void MapObject::setShadowAlpha(sf::Uint8 alpha) {
    if (shadow != nullptr) {
        sf::Color newColor = shadow->getSprite().getColor();
        newColor.a = alpha;

        shadow->getSprite().setColor(newColor);
    }
}

void MapObject::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    if (shadow != nullptr)
        target.draw(*shadow);

    MapRenderedObject::draw(target, states);
}

void MapObject::DrawUI(UIWindow *window, UILayout *layout) {

}

//TODO: Improve sort method
bool MapObject::isHigherThanFirst(MapObject *first, MapObject *second) {
    if (first->getLowestTile() == nullptr || second->getLowestTile() == nullptr)
        return false;

    float firstY = first->getLowestTile()->getPosition().y + first->getLowestTile()->getHeight() * 3;
    float secondY = second->getLowestTile()->getPosition().y + second->getLowestTile()->getHeight() * 3;

    if (firstY == secondY && first->tiledSize == second->tiledSize) {
        if (dynamic_cast<Human*>(first) != nullptr)
            return true;

        if (dynamic_cast<Human*>(second) != nullptr)
            return false;
    }

    return ((firstY < secondY) || (firstY == secondY &&
           (first->tiledSize.x > second->tiledSize.x || first->tiledSize.y > second->tiledSize.y)));
}

MapTile *MapObject::getLowestTile() {
    return (!this->getTilesUnder().empty() ? this->getTilesUnder().back() : nullptr);
}

bool MapObject::getMovingBlock() {
    return movingBlock;
}

void MapObject::levelUp() {
    if (currentLevel < maxLevel)
        currentLevel++;

    else currentLevel = maxLevel;

    this->updateLevel();
}

void MapObject::setLevel(unsigned int newLevel) {
    if (newLevel <= maxLevel)
        currentLevel = newLevel;

    else currentLevel = maxLevel;

    this->updateLevel();
}

int MapObject::getCurrentLevel() {
    return currentLevel;
}

void MapObject::updateLevel() {
    auto position = getPosition();
    auto origin = sprite.getOrigin();
    auto scale = sprite.getScale();

    if (maxLevel > 1) {
        sprite = *ResourceManager::getMultiSprite(type).getSprite(currentLevel - 1, 0);
        sprite.setOrigin(origin);
        sprite.setScale(scale);
        sprite.setPosition(position + sprite.getOrigin());
    }

    else sprite.setTexture(ResourceManager::getTexture(type));
}

int MapObject::getMaxLevel() {
    return maxLevel;
}

bool MapObject::isMaxLevel() {
    return currentLevel >= maxLevel;
}
