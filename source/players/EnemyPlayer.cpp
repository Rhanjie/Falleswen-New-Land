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
    while (cityHall == nullptr) {
        interaction.setChosenObject("cityHall");
        interaction.selectTileAndObject(sf::Vector2f(randInt(-500, 2000), randInt(-500, 2000)));
        interaction.interact();
    }

    sf::Vector2f centerPosition = cityHall->getCenterPosition();

    while (buildings.size() < 5) {
        interaction.setChosenObject("woodCamp");
        interaction.selectTileAndObject(sf::Vector2f(
                centerPosition.x + randInt(200, 500) * (randInt(100) < 50 ? 1 : -1),
                centerPosition.y + randInt(200, 500) * (randInt(100) < 50 ? 1 : -1)
        ));

        interaction.interact();
    }

    while (buildings.size() < 10) {
        interaction.setChosenObject("house");
        interaction.selectTileAndObject(sf::Vector2f(
                centerPosition.x + randInt(-250, 250),
                centerPosition.y + randInt(-250, 250)
        ));

        interaction.interact();
    }

    do {
        interaction.setChosenObject("barracks");
        interaction.selectTileAndObject(sf::Vector2f(
                centerPosition.x + randInt(-400, 400),
                centerPosition.y + randInt(-400, 400)
        ));
    } while(buildings.size() < 11 && !interaction.interact());
}

void EnemyPlayer::updateAI() {
    //...
}