#include "TaskGather.h"
#include "Human.h"
#include "../../players/PlayerData.h"
#include "../../maps/Map.h"

TaskGather::TaskGather(const std::string& id, Human* executor, const std::string& targetType)
        : Task(id, executor) {

    this->targetType = targetType;
}

void TaskGather::start() {
    unsigned int index = executor->getOwner()->getMapHandle()->getTileIndex(executor->getPosition());
    std::string objectId = executor->getOwner()->getMapHandle()->getTile(index)->getObjectIdOnTile();
    target = executor->getOwner()->getMapHandle()->getObject(objectId);

    if (target == nullptr || target->getType() != targetType)
        status = BROKEN;

    executor->setAnimation("gather");
}

void TaskGather::executeTask() {
    timer += 1 * DeltaTime::getDt();

    if (timer >= 3) {
        unsigned int index = executor->getOwner()->getMapHandle()->getTileIndex(executor->getPosition());
        std::string objectId = executor->getOwner()->getMapHandle()->getTile(index)->getObjectIdOnTile();
        target = executor->getOwner()->getMapHandle()->getObject(objectId);

        if (target != nullptr) {
            executor->getOwner()->getMapHandle()->removeObject(target->getUniqueId());
            //TODO: Add items to the worker's inventory

            status = FINISHED;
        }

        else status = BROKEN;
    }
}