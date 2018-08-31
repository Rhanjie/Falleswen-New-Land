#include "MapInteraction.h"
#include "Map.h"

MapInteraction::MapInteraction(Map* map)
    : map(map){

}

void MapInteraction::selectTileAndObject(Map* map, sf::Vector2f position) {
    for(auto &tile : map->chosenTiles) {
        if (tile != nullptr) {
            if (map->object != nullptr)
                map->object->resetColor();

            tile->resetColor();
        }
    }

    map->chosenTiles.clear();

    int tiledWidth = 1;
    if (!ResourceManager::getAttribute(chosenId, "tile_width").empty())
        tiledWidth = std::stoi(ResourceManager::getAttribute(chosenId, "tile_width"));

    int tiledHeight = 1;
    if (!ResourceManager::getAttribute(chosenId, "tile_height").empty())
        tiledHeight = std::stoi(ResourceManager::getAttribute(chosenId, "tile_height"));

    //TODO: Chosen object size
    for(int y = 0; y < tiledHeight; y++) {
        for(int x = 0; x < tiledWidth; x++) {
            auto tilePosition = Camera::getMapPosition(position);
            //if (x % 2 != 0)
                tilePosition.x += x;
            //else tilePosition.x -= x;

            //if (y % 2 != 0)
                tilePosition.y += y;
            //else tilePosition.y -= y;

            auto isoPosition = sf::Vector2f(Camera::getIsoPosition(tilePosition));

            map->chosenTiles.emplace_back(map->getTile(isoPosition));
        }
    }

    map->object = map->getObject(position);

    if (map->object != nullptr) {
        map->object->setDefaultColor();
        map->object->getSprite().setColor(sf::Color(100, 100, 100, 255));

        //TODO
        /*map->chosenTiles.clear();
        for(auto tileUnder : map->object->getTilesUnder())
            map->chosenTiles.emplace_back(tileUnder);*/

        position = sf::Vector2f((*(map->object->getTilesUnder().begin()))->getPosition());
        position.x += Map::TILE_WIDTH / 2.0f;
        position.y += Map::TILE_HEIGHT / 2.0f;

        map->chosenTiles.clear();
        for(int y = 0; y < tiledHeight; y++) {
            for(int x = 0; x < tiledWidth; x++) {
                auto tilePosition = Camera::getMapPosition(position);
                //if (x % 2 != 0)
                tilePosition.x += x;
                //else tilePosition.x -= x;

                //if (y % 2 != 0)
                tilePosition.y += y;
                //else tilePosition.y -= y;

                auto isoPosition = sf::Vector2f(Camera::getIsoPosition(tilePosition));

                map->chosenTiles.emplace_back(map->getTile(isoPosition));
            }
        }
    }

    chosenObject.setColor(sf::Color(255, 255, 255, 120));
    canBuild = true;

    for(auto &tile : map->chosenTiles) {
        if (tile != nullptr) {
            tile->setDefaultColor();

            if (tile->getBuildBlock() || (map->object != nullptr && map->object->getBuildBlock())
                || (tile->getObjectOnTile() != nullptr && tile->getObjectOnTile()->getBuildBlock())) {
                chosenObject.setColor(sf::Color(255, 255, 255, 0));

                canBuild = false;
            } else if (chosenObject.getColor().a == 120) {
                tile->getSprite().setColor(sf::Color::Yellow);
            }
        }
    }

    auto tileUnderMouse = (*(map->chosenTiles.end() - 1));
    if (!chosenId.empty() && tileUnderMouse != nullptr) {
        position = sf::Vector2f(tileUnderMouse->getPosition());
        position.x += Map::TILE_WIDTH / 2.0f;
        position.y += Map::TILE_HEIGHT / 2.0f;
        position.x -= ResourceManager::getTexture(chosenId).getWFrame() / 2.0f;
        position.y -= ResourceManager::getTexture(chosenId).getHFrame();

        std::string posDiff = ResourceManager::getAttribute(chosenId, "position_diff_y");
        if (!posDiff.empty()) {
            position.y += std::stoi(posDiff);
        }

        chosenObject.setPosition(sf::Vector2f(position));
    }

    for(auto &tile : map->chosenTiles) {
        if (tile != nullptr && !canBuild) {
            tile->getSprite().setColor(sf::Color::Red);
        }
    }
}

void MapInteraction::buildTile() {
    //TODO: Costs&stuff

    if (canBuild) {
        map->setTile(chosenId);
    }
}

void MapInteraction::buildObject(sf::Vector2f position) {
    //TODO: Costs&stuff

    if (canBuild) {
        map->setObject(chosenId, position);
        map->sortObjects();
    }
}

void MapInteraction::setChosenObject(const std::string& id) {
    chosenId = id;

    if (!chosenId.empty())
        chosenObject.setTexture(ResourceManager::getTexture(chosenId));

    else chosenObject = sf::Sprite();
}

std::string MapInteraction::getChosenID() {
    return chosenId;
}

sf::Sprite &MapInteraction::getChosenObject() {
    return chosenObject;
}
