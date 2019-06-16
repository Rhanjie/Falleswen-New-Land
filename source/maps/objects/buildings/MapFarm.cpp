#include "MapFarm.h"
#include "../../Map.h"

MapFarm::MapFarm(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                   Map* mapHandle, std::vector<MapTile *> &tilesUnder, PlayerData* owner)
        : MapBuilding(type, uniqueId, texture, position, mapHandle, tilesUnder, owner) {
    this->loadLuaValues(texture);

    this->worker = new Human("farmer", uniqueId + "_farmer", mapHandle, this, tilesUnder, owner);
}

MapFarm::~MapFarm() {
    owner->removeHuman(ownerId);
}

void MapFarm::update() {
    MapBuilding::update();

    worker->update();
}

void MapFarm::updatePlayer() {
    ownerId = std::to_string(getPosition().x) + std::to_string(getPosition().y);
    owner->addHuman(ownerId, worker);

    furtherDesc = "\n\nCollected wheat: " + std::to_string(wheatAmount) + "/" + std::to_string(maxWheatAmount);
    furtherDesc += "\nWorker: " + worker->getName();

    this->sowFields();
    this->registerTasks();
}

void MapFarm::updateWork() {
    furtherDesc = "\n\nCollected wheat: " + std::to_string(wheatAmount) + "/" + std::to_string(maxWheatAmount);
    furtherDesc += "\nWorker: " + worker->getName();

    if (worker->isIdle()) {
        if (wheatAmount >= maxWheatAmount) {
            worker->changeTask("backToStockpile");
            wheatAmount = 0;
        }
        else worker->changeTask("backToWork");
    }
}

void MapFarm::loadLuaValues(const ExTexture &texture) {
    //MapBuilding::loadLuaValues(texture);
}

void MapFarm::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    MapObject::draw(target, states);
}

void MapFarm::registerTasks() {
    Task* backToWork = new TaskGoTo("Returning to the work", worker, this->getEntranceTile()->getCenterPosition());
    backToWork->setBehaviourIfSuccess([this]() -> void {
        TaskGoTo* nextTask = dynamic_cast<TaskGoTo*>(worker->getTask("goToWheat"));

        for (int i = 0; i < wheatFields.size(); i++) {
            if (wheatFields[i]->isMaxLevel()) {
                nextTask->setPosition(wheatFields[i]->getTilesUnder()[0]->getCenterPosition());
                removedFieldIndex = i;

                worker->changeTask("goToWheat");
                return;
            }
        }

        nextTask->setPosition(this->getEntranceTile()->getCenterPosition());

        worker->wait(2);
        worker->finishCurrentTask();
    });

    backToWork->setBehaviourIfFail([this]() -> void {
        worker->wait(2);
        worker->resetCurrentTask();
    });

    Task* goToWheat = new TaskGoTo("Going to the fields", worker, this->getEntranceTile()->getCenterPosition());
    goToWheat->setBehaviourIfSuccess([this]() -> void {
        worker->changeTask("gatherWheat");
    });

    goToWheat->setBehaviourIfFail([this]() -> void {
        worker->wait(2);
        worker->resetCurrentTask();
    });

    Task* gatherWheat = new TaskGather("Harvesting", worker, "farmland", efficiency, false);
    gatherWheat->setBehaviourIfSuccess([this]() -> void {
        (*(wheatFields.begin() + removedFieldIndex))->setLevel(1);

        worker->changeTask("bringWheat");
    });

    gatherWheat->setBehaviourIfFail([this]() -> void {
        worker->wait(2);

        worker->changeTask("backToWork");
    });

    Task* bringWheat = new TaskGoTo("Carrying the wheat", worker, this->getEntranceTile()->getCenterPosition(), "walkWithStuff");
    bringWheat->setBehaviourIfSuccess([this]() -> void {
        this->wheatAmount += 2;

        worker->finishCurrentTask();
    });

    bringWheat->setBehaviourIfFail([this]() -> void {
        worker->wait(2);

        worker->resetCurrentTask();
    });

    sf::Vector2f stockpilePosition = worker->getOwner()->getCityHall()->getEntranceTile()->getCenterPosition();
    Task* backToStockpile = new TaskGoTo("Taking wheat to the stockpile", worker, stockpilePosition, "walkWithStuff");
    backToStockpile->setBehaviourIfSuccess([this]() -> void {
        worker->getOwner()->getCityHall()->addResource("food", maxWheatAmount);

        worker->finishCurrentTask();
    });

    backToStockpile->setBehaviourIfFail([this]() -> void {
        worker->wait(2);

        worker->resetCurrentTask();
    });

    worker->defineTask("backToWork", backToWork);
    worker->defineTask("goToWheat", goToWheat);
    worker->defineTask("gatherWheat", gatherWheat);
    worker->defineTask("bringWheat", bringWheat);
    worker->defineTask("backToStockpile", backToStockpile);
}

void MapFarm::sowFields() {
    Map* mapHandle = worker->getOwner()->getMapHandle();
    sf::Vector2i tiledPos = Camera::getMapPosition(this->tilesUnder[0]->getPosition());
    tiledPos.x += 1; //TODO: Fix that

    std::vector<sf::Vector2i>neighboringTilePositions;
    neighboringTilePositions = {sf::Vector2i(-1, 1), sf::Vector2i(0, 1), sf::Vector2i(1, 1),
                                sf::Vector2i(-1, 0), sf::Vector2i(1, 0),
                                sf::Vector2i(-1, -1), sf::Vector2i(0, -1), sf::Vector2i(1, -1)};

    for (auto &tilePositionOffset : neighboringTilePositions) {
        MapTile *tile = mapHandle->getTile(Camera::getIsoPosition(tiledPos + tilePositionOffset));

        if (tile != nullptr && !tile->getBuildBlock() &&
           (tile->getObjectOnTile() == nullptr || !tile->getObjectOnTile()->getBuildBlock())) {
            if (tile->getObjectOnTile() != nullptr && tile->getObjectOnTile()->getType() == "farmland")
                wheatFields.emplace_back(tile->getObjectOnTile());

            else wheatFields.emplace_back(mapHandle->setObjectOnPosition("farmland", *owner,
                    Camera::getIsoPosition(tiledPos + tilePositionOffset)));

            //TODO: Register old tile color
            tile->getSprite().setColor(sf::Color(114+randInt(-5,5),61+randInt(-3,7),30+randInt(-10,7)));
        }
    }
}

void MapFarm::DrawUI(UIWindow *window, UILayout *layout) {
    sf::Vector2f button_size = vec2(150.0f, 25.0f);
    layout->at.x = UIWindowGetCenter(window, button_size, layout->at.y).left;

    //TODO: Formatting UILabel's text
    //UILabel(window, &newLayout, "Collected wheat: %d/%d", UIAlign_Center, wheatAmount, maxWheatAmount);

    std::string text = "Collected wheat: " + std::to_string(wheatAmount) + "/" + std::to_string(maxWheatAmount);
    UILabel(window, layout, text);

    UILayout newLayout = UIInitLayout(vec2(layout->at.x, layout->at.y + 5), UILayout_Horizontal);
    UIImage(window, &newLayout, vec2(20.0f, 20.0f), ResourceManager::getTexture("farmer"));
    UILabel(window, &newLayout, worker->getName());

    layout->at.y = newLayout.at.y + 20;

    std::string taskInfo;
    if (worker->isWaiting())
        taskInfo = "Idle (Lack of ripe wheat)";

    else if (worker->getCurrentTask() != nullptr)
        taskInfo = worker->getCurrentTask()->getId();

    UILabel(window, layout, "Current task: ");
    UILabel(window, layout, taskInfo);
}
