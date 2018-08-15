#include "MapInteraction.h"
#include "Map.h"

MapInteraction::MapInteraction(Map* map)
    : map(map){

}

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

            map->object->getSprite().setColor(sf::Color(100, 100, 100, 255));

            map->tile = map->object->getTileUnder();
        }

        normalColor = map->tile->getSprite().getColor();

        auto test = map->tile->getObjectOnTile();
        std::cout << test << std::endl;
        if(test != nullptr)
            std::cout << test->getId() << std::endl;

        if (map->tile->getBuildBlock() || (map->object != nullptr && map->object->getBuildBlock())
            || (test != nullptr && test->getBuildBlock())) {
            map->tile->getSprite().setColor(sf::Color::Red);

            chosenObject.setColor(sf::Color::Red);
        }

        else {
            map->tile->getSprite().setColor(sf::Color::Yellow);

            chosenObject.setColor(sf::Color(255, 255, 255, 120));
        }

        if (!chosenId.empty()) {
            position = sf::Vector2f(map->tile->getPosition());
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
    }
}

void MapInteraction::buildTile() {
    //TODO: Costs&stuff

    map->setTile(chosenId);
}

void MapInteraction::buildObject(sf::Vector2f position) {
    //TODO: Costs&stuff

    map->setObject(chosenId, position);
    map->sortObjects();
}

void MapInteraction::setChosenObject(const std::string& id) {
    chosenId = id;

    if (!chosenId.empty())
        chosenObject.setTexture(ResourceManager::getTexture(chosenId));

    else chosenObject = sf::Sprite();
}

void MapInteraction::setNormalColor(sf::Color newColor) {
    normalColor = newColor;
}

void MapInteraction::setNormalObjectColor(sf::Color newColor) {
    normalObjectColor = newColor;
}

std::string MapInteraction::getChosenID() {
    return chosenId;
}

sf::Sprite &MapInteraction::getChosenObject() {
    return chosenObject;
}

sf::Color MapInteraction::getNormalColor() {
    return normalColor;
}

sf::Color MapInteraction::getNormalObjectColor() {
    return normalObjectColor;
}
