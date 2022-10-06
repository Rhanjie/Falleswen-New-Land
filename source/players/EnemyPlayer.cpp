#include "EnemyPlayer.h"

EnemyPlayer::EnemyPlayer(sf::Color color, int money, Map* mapHandle, Hud *hudHandle, Type type)
        : PlayerData(color, money, mapHandle, hudHandle, type)
        , interaction(this, mapHandle) {

    this->init();
}

void EnemyPlayer::init() {
    this->createBasicBuildings();

    this->addWarrior("warrior", nullptr);
    this->addWarrior("warrior", nullptr);
}

void EnemyPlayer::createBasicBuildings() {
    int edgeDistance = 30;

    int attemptsNumber = 0;
    while (cityHall == nullptr) {
        sf::Vector2i position = sf::Vector2i(
            randInt(edgeDistance, mapHandle->getMapSize().x - edgeDistance),
            randInt(edgeDistance, mapHandle->getMapSize().y - edgeDistance)
        );

        if (this->createBuilding("cityHall", position)) {
            attemptsNumber += 1;
        }
    }

    sf::Vector2i tiledPosition = mapHandle->getMapCoordsFromIndex(cityHall->getEntranceTile()->getIndex());

    attemptsNumber = 0;
    while (Buildings.size() < 5 && attemptsNumber < 10) {
        sf::Vector2i position = sf::Vector2i(
            tiledPosition.x + randInt(5, 12) * (randInt(100) < 50 ? 1 : -1),
            tiledPosition.y + randInt(5, 12) * (randInt(100) < 50 ? 1 : -1)
        );

        if (this->createBuilding("woodCamp", position)) {
            attemptsNumber += 1;
        }
    }

    attemptsNumber = 0;
    while (Buildings.size() < 6 && attemptsNumber < 10) {
        sf::Vector2i position = sf::Vector2i(
            tiledPosition.x + randInt(1, 4) * (randInt(100) < 50 ? 1 : -1),
            tiledPosition.y + randInt(1, 4) * (randInt(100) < 50 ? 1 : -1)
        );

        if (this->createBuilding("house", position)) {
            attemptsNumber += 1;
        }
    }

    attemptsNumber = 0;
    while (Buildings.size() < 7 && attemptsNumber < 10) {
        sf::Vector2i position = sf::Vector2i(
            tiledPosition.x + randInt(2, 5) * (randInt(100) < 50 ? 1 : -1),
            tiledPosition.y + randInt(2, 5) * (randInt(100) < 50 ? 1 : -1)
        );

        if (this->createBuilding("barracks", position)) {
            attemptsNumber += 1;
        }
    }

    attemptsNumber = 0;
    while (Buildings.size() < 11 && attemptsNumber < 10) {
        sf::Vector2i position = sf::Vector2i(
            tiledPosition.x + randInt(2, 5) * (randInt(100) < 50 ? 1 : -1),
            tiledPosition.y + randInt(2, 5) * (randInt(100) < 50 ? 1 : -1)
        );

        if (this->createBuilding("farm", position)) {
            attemptsNumber += 1;

            //TODO: Add farmlands
            this->createBuilding("farmland", position + sf::Vector2i(1, 1));
            this->createBuilding("farmland", position + sf::Vector2i(1, 0));
            this->createBuilding("farmland", position + sf::Vector2i(0, 1));
            this->createBuilding("farmland", position + sf::Vector2i(-1, -1));
            this->createBuilding("farmland", position + sf::Vector2i(-1, 0));
            this->createBuilding("farmland", position + sf::Vector2i(0, -1));
            this->createBuilding("farmland", position + sf::Vector2i(1, -1));
            this->createBuilding("farmland", position + sf::Vector2i(-1, 1));
        }
    }
}

void EnemyPlayer::updateAI() {
    //...
}

bool EnemyPlayer::createBuilding(const std::string& name, sf::Vector2i position) {
#if 0
    interaction.setChosenObject(name);
    bool isSelected = interaction.selectTileAndObject(position);
    if (!isSelected)
        return false;

    //TODO: Crashes sometimes
    if (chosenTiles.empty())
        return false;

    //TODO: Add list of excluded tiles in lua scripts
    //if (chosenTiles.front())
    {
        {
            //MapTile *tile = mapHandle->GetTile(position);
            //if (name == "woodCamp" && chosenTiles.front()->getType() != "grass")
            //    return false;

            //return interaction.interact();
        }
        //else
        //{
        //    Logger::error("EnemyPlayer::createBuilding chosenTiles.front() == NULL (Invalid position?)");
        //    return false;
        //}
#endif
    bool result = Place(position, name.c_str());
    return result;

}
