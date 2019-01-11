#include "MapWoodCamp.h"
#include "../../Map.h"

MapWoodCamp::MapWoodCamp(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                         std::vector<MapTile*> &tilesUnder, PlayerData* owner)
        : MapBuilding(type, uniqueId, texture, position, tilesUnder, owner)
        , worker(Human("woodcutter", this, owner)) { //std::move
    this->loadLuaValues(texture);

    furtherDesc = "\n\nCollected woods: " + std::to_string(woodAmount) + "/10";
}

MapWoodCamp::~MapWoodCamp() {
    std::cout << "MapWoodCamp::~MapWoodCamp()\n";
    //owner->removeHuman(ownerId);
}

void MapWoodCamp::deleteBuilding() {
    owner->removeHuman(ownerId);
}

void MapWoodCamp::update() {
    MapBuilding::update();

    worker.update();
}


void MapWoodCamp::updatePlayer() {
    ownerId = std::to_string(getPosition().x) + std::to_string(getPosition().y);
    owner->addHuman(ownerId, &worker);
}

void MapWoodCamp::updateWork() {
    furtherDesc = "\n\nCollected woods: " + std::to_string(woodAmount) + "/10";

    //TODO: Lua support
    if (worker.isIdle()) {
        if (woodAmount >= 10) {
            worker.addNewTask(new TaskGoTo(type, &worker, worker.getOwner()->getCityHall()->getCenterPosition()));
            //worker.addNewTask(new TaskGive(id, &worker, "tree"));
            worker.addNewTask(new TaskGoTo(type, &worker, this->getCenterPosition()));

            owner->getCityHall()->addResource("wood", woodAmount);
            woodAmount = 0;
        }

        else if (timer >= 3){
            worker.addNewTask(new TaskGoTo(type, &worker, "tree"));
            worker.addNewTask(new TaskGather(type, &worker, "tree"));
            worker.addNewTask(new TaskGoTo(type, &worker, this->getCenterPosition()));
            //worker.addNewTask(new TaskTake(id, &worker, *woodAmount));

            //TODO: Change that code
            woodAmount += 5;

            timer = 0;
        }

        else timer += 1 * DeltaTime::getDt();
    }
}

void MapWoodCamp::loadLuaValues(const ExTexture &texture) {
    //...
}

void MapWoodCamp::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    MapObject::draw(target, states);
}
