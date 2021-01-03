#include "EnemyPlayer.h"

EnemyPlayer::EnemyPlayer(sf::Color color, int money, Map* mapHandle)
        : PlayerData(color, money, mapHandle)
        , interaction(this, mapHandle) {

    this->init();
}

void EnemyPlayer::init() {
    interaction.setChosenObject("cityHall");

    //interaction.selectTileAndObject(sf::Vector2f(1000, 1000));
    //interaction.interact();

    this->addWarrior("warrior", nullptr);
    this->addWarrior("warrior", nullptr);

    //...
}

void EnemyPlayer::updateAI() {
    //TODO: Change later
    if (cityHall == nullptr) {
        interaction.selectTileAndObject(sf::Vector2f(randInt(-500, 2000), randInt(-500, 2000)));
        interaction.interact();
    }

    else if (cityHall != nullptr && buildings.size() < 5) {
        interaction.setChosenObject("woodCamp");

        sf::Vector2f centerPosition = cityHall->getCenterPosition();

        interaction.selectTileAndObject(sf::Vector2f(
                centerPosition.x + randInt(-200, 200),
                centerPosition.y + randInt(-200, 200)
        ));

        interaction.interact();
    }

    //...
}