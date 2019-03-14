#include "MapInteraction.h"
#include "Map.h"
#include "../players/PlayerData.h"
#include "../gui/hud/Hud.h"

MapInteraction::MapInteraction(Map* map)
    : map(map){
}

void MapInteraction::selectTileAndObject(Map* map, sf::Vector2f position) {
    for(auto &tile : *map->getChosenTiles()) {
        if (tile != nullptr) {
            if (map->getChosenObject() != nullptr) {
                map->getChosenObject()->resetColor();
                map->getChosenObject()->setShadowAlpha(255);
            }
            map->getChunk()->setOriginalColor(tile->getIndex());
        }
    }

    this->setNeighboringTiles(position);
    map->setChosenObject(map->getVisibleObject(position));

    if (map->getChosenObject() != nullptr) {
        map->getChosenObject()->setDefaultColor();
        map->getChosenObject()->getSprite().setColor(sf::Color(100, 100, 100, 100));
        map->getChosenObject()->setShadowAlpha(80);
    }

    chosenObject.setColor(sf::Color(255, 255, 255, 120));
    canBuild = true;

    for(auto &tile : *map->getChosenTiles()) {
        if (tile != nullptr) {
            map->getChunk()->setOriginalColor(tile->getIndex());

            if (!this->checkNeededResources(*map->getPlayer())) {
                chosenObject.setColor(sf::Color(255, 0, 0, 120));

                map->getHud()->setStatement("Not enough resources to building this object!");
            }

            MapObject* object = tile->getObjectOnTile();

            if (tile->getBuildBlock() || (object != nullptr && object->getBuildBlock())) {
                chosenObject.setColor(sf::Color(255, 255, 255, 0));
                map->getChunk()->setColor(tile->getIndex(), sf::Color::Red);

                canBuild = false;
            }
            else map->getChunk()->setColor(tile->getIndex(), sf::Color::Yellow);
        }
    }

    auto lowestTile = map->getLowestTile();
    if (!chosenId.empty() && lowestTile != nullptr) {
        position = sf::Vector2f(lowestTile->getPosition());
        position.x += Map::TILE_WIDTH / 2.0f;
        position.y += Map::TILE_HEIGHT / 2.0f;
        position.x -= ResourceManager::getTexture(chosenId).getWFrame() / 2.0f;
        position.y -= ResourceManager::getTexture(chosenId).getHFrame();

        int posDiff;
        if (ResourceManager::getRawAttribute(chosenId, "positionDiffX") != sol::nil) {
            posDiff = ResourceManager::getRawAttribute(chosenId, "positionDiffX").as<int>();
            if (posDiff != 0) {
                position.x += posDiff;
            }
        }

        if (ResourceManager::getRawAttribute(chosenId, "positionDiffY")) {
            posDiff = ResourceManager::getRawAttribute(chosenId, "positionDiffY").as<int>();
            if (posDiff != 0) {
                position.y += posDiff;
            }
        }

        chosenObject.setPosition(sf::Vector2f(position));
    }
}

MapObject* MapInteraction::buildObject(PlayerData& owner) {
    //TODO: Costs&stuff

    if (canBuild && this->checkNeededResources(owner, true)) {
        auto object = map->setObject(chosenId, owner);
        map->sortObjects();

        return object;
    }

    return nullptr;
}

void MapInteraction::setChosenObject(const std::string& id) {
    chosenId = id;
    chosenObject = sf::Sprite();

    this->loadNeededResources();

    if (!chosenId.empty()) {
        std::string type = "single";
        if (ResourceManager::getRawAttribute(chosenId, "textureType") != sol::nil)
            type = ResourceManager::getRawAttribute(chosenId, "textureType").as<std::string>();

        if (type == "multi" || type == "animation")
            chosenObject = *ResourceManager::getMultiSprite(chosenId).getSprite(0, 0);

        else chosenObject.setTexture(ResourceManager::getTexture(chosenId));
    }
}

std::string MapInteraction::getChosenID() {
    return chosenId;
}

sf::Sprite &MapInteraction::getChosenObject() {
    return chosenObject;
}

void MapInteraction::setNeighboringTiles(sf::Vector2f position) {
    map->getChosenTiles()->clear();

    int tiledWidth = 1;
    if (ResourceManager::getRawAttribute(chosenId, "tileWidth") != sol::nil)
        tiledWidth = ResourceManager::getRawAttribute(chosenId, "tileWidth").as<int>();

    int tiledHeight = 1;
    if (ResourceManager::getRawAttribute(chosenId, "tileHeight") != sol::nil)
        tiledHeight = ResourceManager::getRawAttribute(chosenId, "tileHeight").as<int>();

    //Or (ceil(WH / 2.0f) - 1)
    double centeringX = floor(tiledWidth  / 2.0f);
    double centeringY = floor(tiledHeight / 2.0f);
    for(int y = 0; y < tiledHeight; y++) {
        for(int x = 0; x < tiledWidth; x++) {
            auto tilePosition = Camera::getMapPosition(position);

            if (!chosenId.empty()) {
                tilePosition.x += (int)(x + (1 - tiledWidth ) + centeringX);
                tilePosition.y += (int)(y + (1 - tiledHeight) + centeringY);
            }

            auto isoPosition = sf::Vector2f(Camera::getIsoPosition(tilePosition));
            map->getChosenTiles()->emplace_back(map->getTile(isoPosition));
        }
    }
}

void MapInteraction::loadNeededResources() {
    moneyCost = 0;
    if (ResourceManager::getRawAttribute(chosenId, "moneyCost") != sol::nil)
        moneyCost = ResourceManager::getRawAttribute(chosenId, "moneyCost").as<int>();

    woodCost = 0;
    if (ResourceManager::getRawAttribute(chosenId, "woodCost") != sol::nil)
        woodCost = ResourceManager::getRawAttribute(chosenId, "woodCost").as<int>();

    stoneCost = 0;
    if (ResourceManager::getRawAttribute(chosenId, "stoneCost") != sol::nil)
        stoneCost = ResourceManager::getRawAttribute(chosenId, "stoneCost").as<int>();
}

bool MapInteraction::checkNeededResources(PlayerData& owner, bool takeIt) {
    if(owner.getCityHall() == nullptr)
        return true;

    if (owner.getMoney() < moneyCost)
        return false;

    if (owner.getCityHall()->getResource("wood") < woodCost ||
        owner.getCityHall()->getResource("stone") < stoneCost)
        return false;

    if (takeIt) {
        owner.addMoney(-moneyCost);
        owner.getCityHall()->addResource("wood", -woodCost);
        owner.getCityHall()->addResource("stone", -stoneCost);
    }

    return true;
}

