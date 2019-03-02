#include "MapFarm.h"
#include "../../Map.h"

MapFarm::MapFarm(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                   Map* mapHandle, std::vector<MapTile *> &tilesUnder, PlayerData* owner)
        : MapBuilding(type, uniqueId, texture, position, mapHandle, tilesUnder, owner)
        , worker(Human("farmer", uniqueId + "_farmer", mapHandle, this, tilesUnder, owner)) {
    this->loadLuaValues(texture);
}

MapFarm::~MapFarm() {
    owner->removeHuman(ownerId);
}

void MapFarm::update() {
    MapBuilding::update();

    worker.update();
}

void MapFarm::updatePlayer() {
    ownerId = std::to_string(getPosition().x) + std::to_string(getPosition().y);
    owner->addHuman(ownerId, &worker);

    furtherDesc = "\n\nCollected wheat: " + std::to_string(wheatAmount) + "/20";
    furtherDesc += "\nWorker: " + worker.getName();

    this->sowFields();
    this->registerTasks();
}

void MapFarm::updateWork() {
    furtherDesc = "\n\nCollected wheat: " + std::to_string(wheatAmount) + "/20";
    furtherDesc += "\nWorker: " + worker.getName();

    if (worker.isIdle()) {
        worker.changeTask("backToWork");
    }
}

void MapFarm::loadLuaValues(const ExTexture &texture) {
    //MapBuilding::loadLuaValues(texture);
}

void MapFarm::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    MapObject::draw(target, states);
}

void MapFarm::registerTasks() {
    Task* backToWork = new TaskGoTo(type, &worker, this->getEntranceTile()->getCenterPosition());
    backToWork->setBehaviourIfSuccess([this]() -> void {
        //worker.changeTask("findTree");

        worker.wait(2);
        worker.finishCurrentTask();
    });

    backToWork->setBehaviourIfFail([this]() -> void {
        worker.wait(2);

        //worker.resetCurrentTask();
        worker.finishCurrentTask();
    });

    worker.defineTask("backToWork", backToWork);
}

void MapFarm::sowFields() {
    Map* mapHandle = worker.getOwner()->getMapHandle();
    sf::Vector2i tiledPos = Camera::getMapPosition(this->tilesUnder[0]->getPosition());
    //TODO: Fix getMapPos();
    tiledPos.x += 1;

    std::vector<sf::Vector2i>neighboringTiles = {sf::Vector2i(0, 1), sf::Vector2i(1, 0), sf::Vector2i(1, 1),
                                                 sf::Vector2i(0, -1), sf::Vector2i(-1, 0), sf::Vector2i(-1, -1),
                                                 sf::Vector2i(0, 1), sf::Vector2i(1, -1), sf::Vector2i(-1, 1)};

    for (int i = 0 ; i < neighboringTiles.size(); i++) {
        MapTile *tile = mapHandle->getTile(Camera::getIsoPosition(tiledPos + neighboringTiles[i]));

        if (tile != nullptr && !tile->getBuildBlock() &&
            (tile->getObjectOnTile() == nullptr || !tile->getObjectOnTile()->getBuildBlock())) {
            mapHandle->setObjectOnPosition("farmland", *owner, Camera::getIsoPosition(tiledPos + neighboringTiles[i]));
        }
    }
}
