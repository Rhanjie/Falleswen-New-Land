#include "MapWoodCamp.h"
#include "../../Map.h"

MapWoodCamp::MapWoodCamp(const std::string &type, const std::string &uniqueId, const ExTexture &texture, sf::Vector2f position,
                         Map* mapHandle, std::vector<MapTile*> &tilesUnder, PlayerData* owner)
        : MapBuilding(type, uniqueId, texture, position, mapHandle, tilesUnder, owner) {
    this->loadLuaValues(texture);

    this->worker = new Human("woodcutter", uniqueId + "_woodcutter", mapHandle, this, tilesUnder, owner);
}

MapWoodCamp::~MapWoodCamp() {
    owner->removeHuman(ownerId);
}

void MapWoodCamp::update() {
    MapBuilding::update();

    worker->update();
}

void MapWoodCamp::updatePlayer() {
    ownerId = std::to_string(getPosition().x) + std::to_string(getPosition().y);
    owner->addHuman(ownerId, worker);

    furtherDesc = "\n\nCollected woods: " + std::to_string(woodAmount) + "/10";
    furtherDesc += "\nWorker: " + worker->getName();

    this->registerTasks();
}

void MapWoodCamp::updateWork() {
    furtherDesc = "\n\nCollected woods: " + std::to_string(woodAmount) + "/10";
    furtherDesc += "\nWorker: " + worker->getName();

    if (worker->isIdle()) {
        worker->changeTask("backToWork");
    }

    /*if (worker->getCurrentTask()->getStatus() != Task::UNFINISHED) {
        worker->
    }*/

    /*if (worker->isIdle()) {
        std::string targetId = "tree" + std::to_string(randInt(1,4)); // We can resolve it later

        worker->addNewTask(new TaskGoTo(type, &worker, targetId));
        worker->addNewTask(new TaskGather(type, &worker, targetId));
        worker->addNewTask(new TaskGoTo(type, &worker, this->getEntranceTile()->getCenterPosition()));
    }

    //TODO: Lua support
    if (worker->isIdle()) {
        if (woodAmount >= 10) {
            worker->addNewTask(new TaskGoTo(type, &worker, worker->getOwner()->getCityHall()->getEntranceTile()->getCenterPosition()));
            //worker->addNewTask(new TaskGive(id, &worker, "tree"));
            worker->addNewTask(new TaskGoTo(type, &worker, this->getEntranceTile()->getCenterPosition()));

            //TODO: Change that code
            owner->getCityHall()->addResource("wood", woodAmount);
            woodAmount = 0;
        }

        else if (timer >= 3){
            std::string targetId = "tree" + std::to_string(randInt(1,4)); // We can resolve it later
            worker->addNewTask(new TaskGoTo(type, &worker, targetId));
            worker->addNewTask(new TaskGather(type, &worker, targetId));
            worker->addNewTask(new TaskGoTo(type, &worker, this->getEntranceTile()->getCenterPosition()));
            //worker->addNewTask(new TaskTake(id, &worker, *woodAmount));

            //TODO: Change that code
            woodAmount += 5;
            timer = 0;
        }

        //else timer += 1 * DeltaTime::getDt();
    }*/
}

void MapWoodCamp::loadLuaValues(const ExTexture &texture) {
    //...
}

void MapWoodCamp::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    MapObject::draw(target, states);
}

void MapWoodCamp::registerTasks() {
    Task* backToWork = new TaskGoTo("Returning to the work", worker, this->getEntranceTile()->getCenterPosition());
    backToWork->setBehaviourIfSuccess([this]() -> void {
        worker->changeTask("findTree");
    });

    backToWork->setBehaviourIfFail([this]() -> void {
        worker->wait(2);

        worker->resetCurrentTask();
    });

    //TODO: Find all trees
    Task* findTree = new TaskGoTo("Finding the trees", worker, "tree", 5);
    findTree->setBehaviourIfSuccess([this]() -> void {
        worker->changeTask("cutTree");
    });

    findTree->setBehaviourIfFail([this]() -> void {
        worker->wait(2);

        worker->resetCurrentTask();
    });

    Task* cutTree = new TaskGather("Cutting", worker, "tree", 3.0f, true);
    cutTree->setBehaviourIfSuccess([this]() -> void {
        worker->changeTask("bringWood");
    });

    cutTree->setBehaviourIfFail([this]() -> void {
        worker->wait(2);

        worker->changeTask("backToWork");
    });

    Task* bringWood = new TaskGoTo("Carrying the wood logs", worker, this->getEntranceTile()->getCenterPosition(), "walkWithStuff");
    bringWood->setBehaviourIfSuccess([this]() -> void {
        worker->changeTask("bringPlanks");
    });

    bringWood->setBehaviourIfFail([this]() -> void {
        worker->wait(2);

        worker->resetCurrentTask();
    });

    Task* bringPlanks = new TaskGoTo("Taking wood planks to the stockpile", worker, worker->getOwner()->getCityHall()->getEntranceTile()->getCenterPosition(), "walkWithStuff");
    bringPlanks->setBehaviourIfSuccess([this]() -> void {
        int woodCount = 10, stoneCount = 5;

        worker->getOwner()->getCityHall()->addResource("wood", woodCount);
        worker->getOwner()->getCityHall()->addResource("stone", stoneCount); //TODO: Debug
        worker->finishCurrentTask();

        //TODO: Debug
        PlayerData *playerData = worker->getOwner();
        if (playerData) {
            MessageLog &messageLog = playerData->GetMessageLog();
            messageLog.PushMessage("%s gathered %i wood and %i stone!", worker->getName().c_str(), woodCount, stoneCount);
        }
    });

    bringPlanks->setBehaviourIfFail([this]() -> void {
        worker->wait(2);

        worker->resetCurrentTask();
    });

    worker->defineTask("backToWork", backToWork);
    worker->defineTask("findTree", findTree);
    worker->defineTask("cutTree", cutTree);
    worker->defineTask("bringWood", bringWood);
    worker->defineTask("bringPlanks", bringPlanks);
}

void MapWoodCamp::DrawUI(UIWindow *window, UILayout *layout) {
    sf::Vector2f button_size = vec2(150.0f, 25.0f);
    layout->at.x = UIWindowGetCenter(window, button_size, layout->at.y).left;

    UILayout newLayout = UIInitLayout(vec2(layout->at.x, layout->at.y + 5), UILayout_Horizontal);
    UIImage(window, &newLayout, vec2(20.0f, 20.0f), ResourceManager::getTexture("woodcutter"));
    UILabel(window, &newLayout, worker->getName());

    layout->at.y = newLayout.at.y + 20;

    std::string taskInfo = "Current task: ";
    if (worker->isWaiting())
        taskInfo += "Idle (No trees nearby)";

    else if (worker->getCurrentTask() != nullptr)
        taskInfo += worker->getCurrentTask()->getId();

    UILabel(window, layout, taskInfo);
    UILabel(window, layout, "");

    if (UIButton(window, button_size, layout, "Dismiss Worker") == ButtonState::CLICKED) {
        owner->removeHuman(ownerId);
    }

    if (UIButton(window, button_size, layout, "Assign Worker") == ButtonState::CLICKED) {
        this->updatePlayer();
    }
}