#include "MapWoodCamp.h"

MapWoodCamp::MapWoodCamp(const std::string &id, const ExTexture &texture, sf::Vector2f position,
                         std::vector<MapTile*> &tilesUnder, PlayerData* owner)
        : MapBuilding(id, texture, position, tilesUnder, owner)
        , worker(Human("woodcutter", position)) {
    this->loadLuaValues(texture);

    furtherDesc = "\n\nCollected woods: " + std::to_string(woodAmount) + "/10";
}

void MapWoodCamp::update() {
    MapBuilding::update();

    worker.update();
}


void MapWoodCamp::updatePlayer() {
    owner->addHuman(&worker);
}

void MapWoodCamp::updateWork() {
    furtherDesc = "\n\nCollected woods: " + std::to_string(woodAmount) + "/10";

    if (timeToReceive.getElapsedTime().asSeconds() >= randInt(1, 3)) {
        woodAmount += 1;

        timeToReceive.restart();
    }

    if (woodAmount >= 10) {
        owner->getCityHall()->addResource("wood", woodAmount);

        woodAmount = 0;
    }
}

void MapWoodCamp::loadLuaValues(const ExTexture &texture) {
    //MapBuilding::loadLuaValues(texture);
}

void MapWoodCamp::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    MapPlant::draw(target, states);

    //target.draw(worker);
}

