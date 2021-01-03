#include "EnemyPlayer.h"

EnemyPlayer::EnemyPlayer(sf::Color color, int money, Map* mapHandle, Hud* hudHandle)
        : PlayerData(color, money, mapHandle, hudHandle)
        , interaction(this, mapHandle) {

    this->init();
}

void EnemyPlayer::init() {
    //...

    interaction.setChosenObject("cityHall");
    interaction.selectTileAndObject(sf::Vector2f(1000, 1000));

    interaction.interact();

    this->addWarrior("warrior", nullptr);
    this->addWarrior("warrior", nullptr);
}



void EnemyPlayer::updateAI() {
    //...
}

void EnemyPlayer::createBuilding(const std::string &id) {
    //TODO: Add it

    auto object = mapHandle->setObject(id, *this);
    if  (object == nullptr)
        return;

    auto building = dynamic_cast<MapBuilding*>(object);
    if  (building == nullptr)
        return;

    this->registerBuilding(building);

    /*auto& interaction = mapHandle->getInteraction();

    MapObject* object = interaction.buildObject(*this, id);
    if (object != nullptr){
        auto building = dynamic_cast<MapBuilding*>(object);

        for (auto tileUnder : chosenTiles) {
            if (tileUnder != nullptr) {
                auto tilePosition = mapHandle->getMapCoordsFromIndex(tileUnder->getIndex());

                if (building != nullptr)
                    hudHandle->getMinimap().setPixel(tilePosition.x, tilePosition.y, this->getColor());
                else hudHandle->getMinimap().setPixel(tilePosition.x, tilePosition.y, sf::Color::Green);
            }
        }

        if (building != nullptr) {
            if (interaction.getChosenID() == "cityHall" && this->getCityHall() == nullptr) {
                interaction.setChosenObject("");
            }

            this->registerBuilding(building);
        }
    }*/
}
