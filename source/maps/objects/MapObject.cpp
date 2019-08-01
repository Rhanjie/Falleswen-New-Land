#include "MapObject.h"
#include "../Map.h"

MapObject::MapObject(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                     Map* mapHandle, std::vector<MapTile*> &tilesUnder, bool registerOnTile, bool synchronized)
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

    maxLevel = 1;
    if (texture.getType() == "multi")
        maxLevel = ResourceManager::getMultiSprite(type).getColumns();

    else if (texture.getType() == "animation") {
        if (!synchronized) {
            animation = new Animation(texture);
            animation->loadAnimationsFromLua(type);
        }

        else animation = &ResourceManager::getSyncAnimation(type);

        animation->addSprite(&sprite);
    }

    this->setLevel(1);
}

MapObject::~MapObject() {
    if (animation != nullptr)
        animation->removeSprite(&sprite);

    if (!isDeleted)
        this->onDestroy();

    delete shadow;
}

void MapObject::onDestroy() {
    if (onDestroyFunction) {
        auto result = onDestroyFunction(*this);

        if (!result.valid()) {
            sol::error err = result;
            Logger::error(err.what());
        }
    }
}

void MapObject::registerForLua() {
    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    lua->new_usertype<MapObject>(
            "MapObject", sol::constructors<>(),
            "currentLevel", sol::property(&MapObject::getCurrentLevel, &MapObject::setLevel),
            "maxLevel", sol::readonly_property(&MapObject::getMaxLevel),
            "tilesUnder", &MapObject::tilesUnder,
            "lowestTile", sol::readonly_property(&MapObject::getLowestTile),
            sol::base_classes, sol::bases<MapRenderedObject>()

            //TODO: Register all properties and methods
    );
}

void MapObject::init() {
    if (initFunction) {
        auto result = initFunction(*this);

        if (!result.valid()) {
            sol::error err = result;
            Logger::error(err.what());
        }
    }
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

    if (updateFunction) {
        auto result = updateFunction(*this);

        if (!result.valid()) {
            sol::error err = result;
            Logger::error(err.what());
        }
    }

    if (animation != nullptr)
        animation->play();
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
    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    if ((*lua)[type] == sol::nil) {
        Logger::warning("MapObject's data from lua not found!");

        return;
    }

    sol::table data = (*lua)[type];

    if (data["movingBlock"] != sol::nil)
        movingBlock = data["movingBlock"];

    if (data["buildBlock"] != sol::nil)
        buildBlock = data["buildBlock"];

    if (data["tileWidth"] != sol::nil)
        tiledSize.x = data["tileWidth"];

    if (data["tileHeight"] != sol::nil)
        tiledSize.y = data["tileHeight"];

    if (data["centerPos"] != sol::nil)
        centerPosition = data["centerPos"];

    if (data["init"] != sol::nil)
        initFunction = data["init"];

    if (data["update"] != sol::nil)
        updateFunction = data["update"];

    if (data["drawUi"] != sol::nil)
        drawUiFunction = data["drawUi"];

    if (data["onDestroy"] != sol::nil)
        onDestroyFunction = data["onDestroy"];

    //TODO: Change shadow system
    if (data["useShadow"] != sol::nil && data["useShadow"] == true) {
        if (data["shadowX"] != sol::nil && data["shadowY"] != sol::nil) {
            float shadowScale = 0;

            if (data["shadowScale"] != sol::nil) {
                shadowScale = data["shadowScale"];
            }

            shadow = new Shadow(ResourceManager::getTexture(type + "_shadow"), sf::Vector2f(
                    sprite.getPosition().x + (int)data["shadowX"],
                    sprite.getPosition().y + (int)data["shadowY"]), this->getMapHandle(), shadowScale);
        }
    }

    if (data["colorVariation"] != sol::nil) {
        sol::table colorVariation = data["colorVariation"];

        sf::Color color(200,200,200);
        color.r += randInt(-static_cast<int>(colorVariation[0]), static_cast<int>(colorVariation[0]));
        color.g += randInt(-static_cast<int>(colorVariation[1]), static_cast<int>(colorVariation[1]));
        color.b += randInt(-static_cast<int>(colorVariation[2]), static_cast<int>(colorVariation[2]));
        sprite.setColor(color);
    }
}

void MapObject::setShadowAlpha(sf::Uint8 alpha) {
    if (shadow != nullptr) {
        //TODO: Problem with this method. Sigsegv
        /*sf::Color newColor = shadow->getSprite().getColor();
        newColor.a = alpha;

        shadow->getSprite().setColor(newColor);*/
    }
}

void MapObject::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    if (shadow != nullptr)
        target.draw(*shadow);

    MapRenderedObject::draw(target, states);
}

void MapObject::drawUI(UIWindow *window, UILayout *layout) {
    if (drawUiFunction) {
        auto result = drawUiFunction(*this);

        if (!result.valid()) {
            sol::error err = result;
            Logger::error(err.what());
        }
    }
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
