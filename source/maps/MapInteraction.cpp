#include "MapInteraction.h"
#include "Map.h"
#include "../players/PlayerData.h"

MapInteraction::MapInteraction(Map* map)
    : map(map){
}

void MapInteraction::selectTileAndObject(Map* map, sf::Vector2f position) {
    for(auto &tile : map->chosenTiles) {
        if (tile != nullptr) {
            if (map->chosenObject != nullptr)
                map->chosenObject->resetColor();

            tile->resetColor();
        }
    }

    this->setNeighboringTiles(position);
    map->chosenObject = map->getObject(position);

    if (map->chosenObject != nullptr) {
        map->chosenObject->setDefaultColor();
        map->chosenObject->getSprite().setColor(sf::Color(100, 100, 100, 100));
    }

    chosenObject.setColor(sf::Color(255, 255, 255, 120));
    canBuild = true;

    for(auto &tile : map->chosenTiles) {
        if (tile != nullptr) {
            tile->setDefaultColor();

            if (tile->getBuildBlock()|| (tile->getObjectOnTile() != nullptr && tile->getObjectOnTile()->getBuildBlock())) {
                chosenObject.setColor(sf::Color(255, 255, 255, 0));
                tile->getSprite().setColor(sf::Color::Red);

                canBuild = false;
            }

            else tile->getSprite().setColor(sf::Color::Yellow);
        }
    }

    auto lowestTile = map->getLowestTile();
    if (!chosenId.empty() && lowestTile != nullptr) {
        position = sf::Vector2f(lowestTile->getPosition());
        position.x += Map::TILE_WIDTH / 2.0f;
        position.y += Map::TILE_HEIGHT / 2.0f;
        position.x -= ResourceManager::getTexture(chosenId).getWFrame() / 2.0f;
        position.y -= ResourceManager::getTexture(chosenId).getHFrame();

        std::string posDiff;
        posDiff = ResourceManager::getAttribute(chosenId, "position_diff_x");
        if (!posDiff.empty()) {
            position.x += std::stoi(posDiff);
        }

        posDiff = ResourceManager::getAttribute(chosenId, "position_diff_y");
        if (!posDiff.empty()) {
            position.y += std::stoi(posDiff);
        }

        chosenObject.setPosition(sf::Vector2f(position));
    }
}

void MapInteraction::buildTile() {
    //TODO: Costs&stuff

    if (canBuild) {
        map->setTile(chosenId);
    }
}

MapPlant* MapInteraction::buildObject(PlayerData& owner) {
    //TODO: Costs&stuff

    if (canBuild) {
        auto object = map->setObject(chosenId, owner);
        map->sortObjects();

        return object;
    }

    return nullptr;
}

void MapInteraction::setChosenObject(const std::string& id) {
    chosenId = id;

    if (!chosenId.empty()) {
        chosenObject = sf::Sprite();

        chosenObject.setTexture(ResourceManager::getTexture(chosenId));
    }

    else chosenObject = sf::Sprite();
}

std::string MapInteraction::getChosenID() {
    return chosenId;
}

sf::Sprite &MapInteraction::getChosenObject() {
    return chosenObject;
}

void MapInteraction::setNeighboringTiles(sf::Vector2f position) {
    map->chosenTiles.clear();

    int tiledWidth = 1;
    if (!ResourceManager::getAttribute(chosenId, "tile_width").empty())
        tiledWidth = std::stoi(ResourceManager::getAttribute(chosenId, "tile_width"));

    int tiledHeight = 1;
    if (!ResourceManager::getAttribute(chosenId, "tile_height").empty())
        tiledHeight = std::stoi(ResourceManager::getAttribute(chosenId, "tile_height"));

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
            map->chosenTiles.emplace_back(map->getTile(isoPosition));
        }
    }
}
