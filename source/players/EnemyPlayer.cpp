#include "EnemyPlayer.h"

EnemyPlayer::EnemyPlayer(sf::Color color, int money, Map* mapHandle, Hud* hudHandle)
        : PlayerData(color, money, mapHandle, hudHandle) {

    this->init();
}

void EnemyPlayer::init() {
    //...

    auto& mapInteraction = mapHandle->getInteraction();

    MapObject* object = mapInteraction.buildObject(*this);
    if (object != nullptr){
        auto building = dynamic_cast<MapBuilding*>(object);

        /*for (auto tileUnder : chosenTiles) {
            if (tileUnder != nullptr) {
                auto tilePosition = getMapCoordsFromIndex(tileUnder->getIndex());

                if (building != nullptr)
                    hud->getMinimap().setPixel(tilePosition.x, tilePosition.y, owner.getColor());
                else hud->getMinimap().setPixel(tilePosition.x, tilePosition.y, sf::Color::Green);
            }
        }*/

        if (building != nullptr) {
            if (mapInteraction.getChosenID() == "cityHall" && this->getCityHall() == nullptr) {
                mapInteraction.setChosenObject("");
            }

            this->registerBuilding(building);
        }
    }

    this->addWarrior("warrior", nullptr);
    this->addWarrior("warrior", nullptr);
}

void EnemyPlayer::updateAI() {
    //...
}
