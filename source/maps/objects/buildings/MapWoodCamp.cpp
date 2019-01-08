#include "MapWoodCamp.h"
#include "../../Map.h"

MapWoodCamp::MapWoodCamp(const std::string &id, const ExTexture &texture, sf::Vector2f position,
                         std::vector<MapTile*> &tilesUnder, PlayerData* owner)
        : MapBuilding(id, texture, position, tilesUnder, owner)
        , worker(Human("woodcutter", this, owner)) {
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

    //TODO: Lua support
    if (worker.isIdle()) {
        if (woodAmount >= 10) {
            worker.addNewTask(new TaskGoTo(id, &worker, worker.getOwner()->getCityHall()->getCenterPosition()));
            //worker.addNewTask(new TaskGive(id, &worker, "tree"));
            worker.addNewTask(new TaskGoTo(id, &worker, this->getCenterPosition()));

            owner->getCityHall()->addResource("wood", woodAmount);
            woodAmount = 0;
        }

        else if (timer >= 3){
            worker.addNewTask(new TaskGoTo(id, &worker, "tree"));
            worker.addNewTask(new TaskGather(id, &worker, "tree"));
            worker.addNewTask(new TaskGoTo(id, &worker, this->getCenterPosition()));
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
    MapPlant::draw(target, states);
}

