#include "MapObject.h"
#include "../Map.h"

#include "../../gui/hud/Hud.h"

MapObject::MapObject(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                     Map* mapHandle, std::vector<MapTile*> &tilesUnder, bool registerOnTile, bool synchronized)
    : MapRenderedObject(type, texture, position, mapHandle) {
    this->loadLuaValues(texture);

    this->uniqueId = uniqueId;
    this->textureSize = sf::Vector2i(texture.getWFrame(), texture.getHFrame());
    this->tilesUnder = tilesUnder;

    if (registerOnTile) {
        for (auto tile : this->tilesUnder) {
            tile->setObjectOnTile(this);
        }
    }

    mapCoords = mapHandle->getMapCoordsFromIndex(tilesUnder[0]->getIndex());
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

void MapObject::init(Hud* hud) {
    if (initFunction) {
        auto result = initFunction(*this, *hud);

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

void MapObject::update(bool exactUpdate) {
    if (updateFunction) {
        auto result = updateFunction(*this);

        if (!result.valid()) {
            sol::error err = result;
            Logger::error(err.what());
        }
    }

    if (exactUpdate && animation != nullptr)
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
    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();
    if (lua[type] == sol::nil)
        return;

    sol::table data = lua[type];

    movingBlock     = data.get_or("movingBlock", false);
    buildBlock      = data.get_or("buildBlock", false);
    tiledSize.x     = data.get_or("tileWidth", 1);
    tiledSize.y     = data.get_or("tileHeight", 1);
    centerPosition  = data.get_or("centerPos", false);

    initFunction            = data["init"];
    onSeasonChangeFunction  = data["onSeasonChange"];
    updateFunction          = data["update"];
    drawUiFunction          = data["drawUi"];
    onDestroyFunction       = data["onDestroy"];

    useShadow = data.get_or("useShadow", false);

    if (useShadow) {
        sf::Vector2f shadowOffset;
        shadowOffset.x = data.get_or("shadowX", 0.0f);
        shadowOffset.y = data.get_or("shadowY", 0.0f);
        float shadowScale = data.get_or("shadowScale", 0.0f);

        shadow = new Shadow(sprite.getPosition(), shadowOffset, this->getMapHandle(), shadowScale);
    }

    updateSeasonsState(data);
}

void MapObject::updateSprite() {
    if (textureType == "multi") {
        auto position = getPosition();
        auto origin = sprite.getOrigin();
        auto scale = sprite.getScale();

        sprite = *ResourceManager::getMultiSprite(textureName).getSprite(currentLevel - 1, textureVariant);

        sprite.setOrigin(origin);
        sprite.setScale(scale);
        sprite.setPosition(position + sprite.getOrigin());
    }

    else sprite.setTexture(ResourceManager::getTexture(textureName));
}

void MapObject::changeSeason(SeasonType newSeason) {
    if (currentSeason == newSeason) {
        return;
    }

    if (onSeasonChangeFunction) {
        auto result = onSeasonChangeFunction(*this, newSeason);

        if (!result.valid()) {
            sol::error err = result;
            Logger::error(err.what());
        }
    }

    MapRenderedObject::changeSeason(newSeason);
}

SeasonState* MapObject::loadSeasonState(sol::table& data, const std::string& type) {
    SeasonState* state = new SeasonState();

    sol::table anySeasonTable = data.get_or<sol::table>(type, sol::nil);

    if (anySeasonTable == sol::nil) {
        return nullptr;
    }

    state->customTextureName = anySeasonTable.get_or<std::string>("customTextureName", "");

    state->colorBase = getColorFromLua(anySeasonTable, "colorBase");
    sf::Color colorScatter = getColorFromLua(anySeasonTable, "colorVariation", sf::Color::Black);
    sf::Color colorMinLimit = getColorFromLua(anySeasonTable, "colorMin", sf::Color::Black);
    sf::Color colorMaxLimit = getColorFromLua(anySeasonTable, "colorMax");

    int colorReversedInt = colorReversed ? -1 : 1;

    ExColor* color = new ExColor(state->colorBase, colorMinLimit, colorMaxLimit);
    color->r += (randInt(-colorScatter.r / 2, colorScatter.r / 2) * colorReversedInt);
    color->g += (randInt(-colorScatter.g / 2, colorScatter.g / 2) * colorReversedInt);
    color->b += (randInt(-colorScatter.b / 2, colorScatter.b / 2) * colorReversedInt);

    state->color = color;

    return state;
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

//void MapObject::drawUI(UIWindow *window, UILayout *layout) {
//    if (drawUiFunction) {
//        auto result = drawUiFunction(*this, window, layout);
//
//        if (!result.valid()) {
//            sol::error err = result;
//            Logger::error(err.what());
//        }
//    }
//}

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
    SeasonState seasonState = seasonStates[currentSeason];
    ExColor* color = seasonState.color;

    if (maxLevel > 1) {
        updateSprite();
    }

    else sprite.setTexture(ResourceManager::getTexture(textureName));

    this->setColor(color->getColor());
    defaultColor = color->getColor();
}

int MapObject::getMaxLevel() {
    return maxLevel;
}

bool MapObject::isMaxLevel() {
    return currentLevel >= maxLevel;
}

void MapObject::Write(ByteStream* stream) const
{
    stream->WriteU8(0); // Type
}

int32_t MapObject::GetLoIndex(void) const
{
    int32_t result = tilesUnder.back()->getIndex();
    return result;
}

int32_t MapObject::GetHiIndex(void) const
{
    int32_t result = tilesUnder[0]->getIndex();
    return result;
}

sf::Vector2i MapObject::GetLoZ(void) const
{
    sf::Vector2i result = mapHandle->getMapCoordsFromIndex(GetLoIndex());
    return result;
}

sf::Vector2i MapObject::GetHiZ(void) const
{
    sf::Vector2i result = mapHandle->getMapCoordsFromIndex(GetHiIndex());
    return result;
}