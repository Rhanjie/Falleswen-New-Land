#include "MapInteraction.h"
#include "Map.h"

void MapInteraction::selectTileAndObject(Map* map, sf::Vector2f position) {
    if (map->tile != nullptr) {
        if (map->object != nullptr)
            map->object->getSprite().setColor(normalObjectColor);

        map->tile->getSprite().setColor(normalColor);
    }

    map->tile = map->getTile(position);

    if (map->tile != nullptr) {
        map->object = map->getObject(position);

        if (map->object != nullptr) {
            normalObjectColor = map->object->getSprite().getColor();

            map->object->getSprite().setColor(sf::Color(150, 150, 150, 255));

            map->tile = map->object->getTileUnder();
        }

        normalColor = map->tile->getSprite().getColor();

        if (map->tile->getBuildBlock() || (map->object != nullptr && map->object->getBuildBlock())
            || (map->tile->getObjectOnTile() != nullptr && map->tile->getObjectOnTile()->getBuildBlock())) {
            map->tile->getSprite().setColor(sf::Color::Red);

            chosenObject.setColor(sf::Color::Red);
        }

        else {
            map->tile->getSprite().setColor(sf::Color::Yellow);

            chosenObject.setColor(sf::Color(255, 255, 255, 120));
        }

        if (!chosenID.empty()) {
            position = sf::Vector2f(map->tile->getPosition());
            position.x += Map::TILE_WIDTH / 2;
            position.y += Map::TILE_HEIGHT / 2;
            position.x -= ResourceManager::getTexture(chosenID).getWFrame() / 2;
            position.y -= ResourceManager::getTexture(chosenID).getHFrame();

            std::string posDiff = ResourceManager::getAttribute(chosenID, "position_diff_y");
            if (!posDiff.empty()) {
                position.y += std::stoi(posDiff);
            }

            chosenObject.setPosition(sf::Vector2f(position));
        }
    }
}

void MapInteraction::setChosenObject(const std::string& id) {
    chosenID = id;

    if (!chosenID.empty())
        chosenObject.setTexture(ResourceManager::getTexture(chosenID));

    else chosenObject = sf::Sprite();
}