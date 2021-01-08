#include "EnemyPlayer.h"

EnemyPlayer::EnemyPlayer(sf::Color color, int money, Map* mapHandle)
        : PlayerData(color, money, mapHandle)
        , interaction(this, mapHandle) {

    this->init();
}

void EnemyPlayer::init() {
    this->createBasicBuildings();

    this->addWarrior("warrior", nullptr);
    this->addWarrior("warrior", nullptr);
}

void EnemyPlayer::createBasicBuildings() {
    float edgeDistance = 30;

    while (cityHall == nullptr) {
        interaction.setChosenObject("cityHall");
        interaction.selectTileAndObject(sf::Vector2i(
                randInt(edgeDistance, mapHandle->getMapSize().x - edgeDistance),
                randInt(edgeDistance, mapHandle->getMapSize().y - edgeDistance)
        ));

        interaction.interact();
    }

    int attemptsNumber = 0;
    float index = cityHall->getEntranceTile()->getIndex();

    sf::Vector2f centerPosition = cityHall->getCenterPosition();
    sf::Vector2i tiledPosition = mapHandle->getMapCoordsFromIndex(index);

    std::cout << "Tiled position: " << tiledPosition.x << " , " << tiledPosition.y << "\n";

    attemptsNumber = 0;
    while (buildings.size() < 5 && attemptsNumber < 10) {
        interaction.setChosenObject("woodCamp");
        interaction.selectTileAndObject(sf::Vector2i(
                tiledPosition.x + randInt(5, 12) * (randInt(100) < 50 ? 1 : -1),
                tiledPosition.y + randInt(5, 12) * (randInt(100) < 50 ? 1 : -1)
        ));

        if (chosenTiles.front()->getType() != "grass") {
            continue;
        }

        if (!interaction.interact()) {
            attemptsNumber += 1;
        }
    }

    attemptsNumber = 0;
    while (buildings.size() < 10 && attemptsNumber < 10) {
        interaction.setChosenObject("house");
        interaction.selectTileAndObject(sf::Vector2i(
                tiledPosition.x + randInt(1, 4) * (randInt(100) < 50 ? 1 : -1),
                tiledPosition.y + randInt(1, 4) * (randInt(100) < 50 ? 1 : -1)
        ));

        if (!interaction.interact()) {
            attemptsNumber += 1;
        }
    }

    attemptsNumber = 0;
    do {
        interaction.setChosenObject("barracks");
        interaction.selectTileAndObject(sf::Vector2i(
                tiledPosition.x + randInt(2, 5) * (randInt(100) < 50 ? 1 : -1),
                tiledPosition.y + randInt(2, 5) * (randInt(100) < 50 ? 1 : -1)
        ));

        if (!interaction.interact()) {
            attemptsNumber += 1;
        }
    } while(buildings.size() < 11 && attemptsNumber < 10);
}

void EnemyPlayer::updateAI() {
    //...
}