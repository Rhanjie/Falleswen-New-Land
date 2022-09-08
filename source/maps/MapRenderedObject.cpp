#include "MapRenderedObject.h"
#include "Map.h"
#include "../systems/SeasonsManager.h"

MapRenderedObject::MapRenderedObject(RenderObjectProperties* properties, sf::Vector2f position, Map* map)
{
    type = properties->TypeName;
    if (properties->MultiSprite)
    {
        auto pair = properties->MultiSprite->getRandomSprite();

        textureVariant = pair.first;
        sprite = *pair.second;
    }
    else
    {
        sprite.setTexture(*properties->Texture);
    }

    sprite.setPosition(position);

    positionDiff = properties->PositionDiff;
    sprite.move(positionDiff);

    this->mapHandle = map;
}

MapRenderedObject::MapRenderedObject(const std::string &type, const ExTexture &texture, sf::Vector2f position, Map* mapHandle)
    : type(type) {

    textureName = type;
    textureType = texture.getType();
    if (textureType == "multi") {
        auto pair = ResourceManager::getMultiSprite(type).getRandomSprite();

        textureVariant = pair.first;
        sprite = *pair.second;
    }

    else sprite.setTexture(texture);

    sprite.setPosition(position);

    this->loadLuaValues(texture);

    this->mapHandle = mapHandle;
}

MapRenderedObject::~MapRenderedObject() = default;

void MapRenderedObject::registerForLua() {
    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    lua->new_usertype<MapRenderedObject>(
            "MapRenderedObject", sol::constructors<>(),
            "type", sol::readonly_property(&MapRenderedObject::getType),
            "setColor", &MapRenderedObject::setColorLua,
            "red", sol::readonly_property(&MapRenderedObject::getRedColor),
            "green", sol::readonly_property(&MapRenderedObject::getGreenColor),
            "blue", sol::readonly_property(&MapRenderedObject::getBlueColor),

            "currentSeason", sol::readonly_property(&MapRenderedObject::getCurrentSeason)

            //TODO: Register all properties and methods
    );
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

sf::Vector2i MapRenderedObject::getMapCoordsMin() const {
    return mapCoordsMin;
}

sf::Vector2i MapRenderedObject::getMapCoordsMax() const {
    return mapCoordsMax;
}

void MapRenderedObject::setPosition(sf::Vector2f newPosition) {
    sprite.setPosition(newPosition);
}

void MapRenderedObject::saveCurrentColor() {
    normalColor = sprite.getColor();
}

void MapRenderedObject::resetColor() {
    sprite.setColor(normalColor);
}

void MapRenderedObject::changeSeason(SeasonType newSeason) {
    if (currentSeason == newSeason) {
        return;
    }

    currentSeason = newSeason;

    SeasonState seasonState = seasonStates[currentSeason];
    ExColor* color = seasonState.color;
    std::string newTextureName = (seasonState.customTextureName.empty())
        ? type : seasonState.customTextureName;

    if (textureName != newTextureName) {
        textureName = newTextureName;

        this->updateSprite();
    }

    this->setColor(color->getColor());
    defaultColor = color->getColor();
}

SeasonType MapRenderedObject::getCurrentSeason() {
    return currentSeason;
}

void MapRenderedObject::updateSprite() {
    if (textureType == "multi") {
        auto position = getPosition();
        auto origin = sprite.getOrigin();
        auto scale = sprite.getScale();
        auto rotation = sprite.getRotation();

        sprite = *ResourceManager::getMultiSprite(textureName).getSprite(textureVariant, 0);

        sprite.setOrigin(origin);
        sprite.setScale(scale);
        sprite.setPosition(position + sprite.getOrigin());
        sprite.setRotation(rotation);
    }

    else sprite.setTexture(ResourceManager::getTexture(textureName));
}

void MapRenderedObject::updateSeasonsState(sol::table& data) {
    seasonStates[SeasonType::SPRING] = SeasonState();
    seasonStates[SeasonType::SUMMER] = SeasonState();
    seasonStates[SeasonType::AUTUMN] = SeasonState();
    seasonStates[SeasonType::WINTER] = SeasonState();

    sol::table seasonVariants = data.get_or<sol::table>("seasonVariants", sol::nil);

    if (seasonVariants != sol::nil) {
        SeasonState* state = loadSeasonState(seasonVariants, "ANY");

        if (state != nullptr) {
            seasonStates[SeasonType::SPRING] = *state;
            seasonStates[SeasonType::SUMMER] = *state;
            seasonStates[SeasonType::AUTUMN] = *state;
            seasonStates[SeasonType::WINTER] = *state;
        }

        state = loadSeasonState(seasonVariants, "SPRING");
        if (state != nullptr) {
            seasonStates[SeasonType::SPRING] = *state;
        }

        state = loadSeasonState(seasonVariants, "SUMMER");
        if (state != nullptr) {
            seasonStates[SeasonType::SUMMER] = *state;
        }

        state = loadSeasonState(seasonVariants, "AUTUMN");
        if (state != nullptr) {
            seasonStates[SeasonType::AUTUMN] = *state;
        }

        state = loadSeasonState(seasonVariants, "WINTER");
        if (state != nullptr) {
            seasonStates[SeasonType::WINTER] = *state;
        }
    }
}

SeasonState* MapRenderedObject::loadSeasonState(sol::table& data, const std::string& type) {
    return new SeasonState();
}

void MapRenderedObject::loadLuaValues(const ExTexture &texture) {
    sol::state& lua = *ResourceManager::getInstance().getLuaHandle();

    if (type == "shadow" || lua[type] == sol::nil)
        return;

    sol::table data = lua[type];

    positionDiff.x = data.get_or("positionDiffX", 0);
    positionDiff.y = data.get_or("positionDiffY", 0);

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

void MapRenderedObject::setColorLua(int r, int g, int b, int a) {
    sprite.setColor(sf::Color(r, g, b, a));

    this->saveCurrentColor();
}

void MapRenderedObject::setColor(sf::Color color) {
    sprite.setColor(color);
    defaultColor = color;

    this->saveCurrentColor();
}

int MapRenderedObject::getRedColor() {
    return normalColor.r;
}

int MapRenderedObject::getGreenColor() {
    return normalColor.g;
}

int MapRenderedObject::getBlueColor() {
    return normalColor.b;
}

sf::Color MapRenderedObject::getMinimapColor() {
    //Summer is default season
    return seasonStates[SeasonType::SUMMER].color->getColor();
}

