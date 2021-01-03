#include "EnemyPlayer.h"

EnemyPlayer::EnemyPlayer(sf::Color color, int money, Map* mapHandle, Hud* hudHandle)
        : PlayerData(color, money, mapHandle, hudHandle) {

    this->init();
}

void EnemyPlayer::init() {
    //...

    this->addWarrior("warrior", nullptr);
    this->addWarrior("warrior", nullptr);
}



void EnemyPlayer::updateAI() {
    //...
}

void EnemyPlayer::createBuilding(const std::string &id) {
    //TODO: Add it
    /*auto& mapInteraction = mapHandle->getInteraction();

    MapObject* object = mapInteraction.buildObject(*this, id);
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
            if (mapInteraction.getChosenID() == "cityHall" && this->getCityHall() == nullptr) {
                mapInteraction.setChosenObject("");
            }

            this->registerBuilding(building);
        }
    }*/
}
