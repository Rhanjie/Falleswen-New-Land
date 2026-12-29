#include "TaskGather.h"
#include "../Human.h"
#include "../../../../players/PlayerData.h"
#include "../../../Map.h"
#include "../../../../utilities/DeltaTime.h"
#include "../../../../utilities/graphics/ResourceManager.h"

TaskGather::TaskGather(const std::string& id, Human* executor, std::vector<std::string>& targetTypes, float seconds, bool remove, const std::string& animationId)
        : Task(id, executor, animationId) {

    this->targetTypes = targetTypes;
    this->howLong = seconds;
    this->remove = remove;
}

void TaskGather::registerForLua() {
    sol::state* lua = ResourceManager::getInstance().getLuaHandle();
    lua->new_usertype<TaskGather>(
            "TaskGather", sol::constructors<TaskGather(const std::string&, Human*, std::vector<std::string>&, float, bool, const std::string&)>(),
            "target", sol::readonly_property(&TaskGather::getTarget),
            sol::base_classes, sol::bases<Task>()
            //TODO: Register all properties and methods
    );
}

void TaskGather::start() {
    Task::start();

    auto map = executor->getMapHandle();

    unsigned int index = executor->getTileIndex();
    target = map->getTile(index)->getObjectOnTile();

    bool isFound = false;
    for (auto targetType : targetTypes) {
        if (target == nullptr || target->getType() == targetType) {
            isFound = true;

            return;
        }
    }

    if (!isFound) {
        status = BROKEN;
    }

    //else executor->setAnimation(animationId);
}

void TaskGather::executeTask() {
    Task::executeTask();

    if (status != UNFINISHED)
        return;

    timer += 1 * DeltaTime::getDt();

    if (timer >= howLong * multiplier) {
        auto map = executor->getMapHandle();

        unsigned int index = executor->getTileIndex();
        target = map->getTile(index)->getObjectOnTile();

        if (target != nullptr) {
            if (remove)
                executor->getOwner()->getMapHandle()->removeObject(target->getUniqueId());

            status = FINISHED;
        }

        else status = BROKEN;

        timer = 0;
    }
}

void TaskGather::forceFinish() {
    timer = 0;
    target = nullptr;

    Task::forceFinish();
}

MapObject *TaskGather::getTarget() {
    //TODO: Target nullptr if code below is deleted
    auto map = executor->getMapHandle();

    unsigned int index = executor->getTileIndex();
    target = map->getTile(index)->getObjectOnTile();

    return target;
}
